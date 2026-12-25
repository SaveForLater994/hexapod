<script setup lang="ts">
import { ref, onUnmounted } from 'vue'
import TopBar from './components/TopBar.vue'
import OrientationGuard from './components/OrientationGuard.vue'
import Navigation, { type TabId } from './components/Navigation.vue'
import GamepadPage, { type GaitMode, type PoseMode } from './pages/GamepadPage.vue'
import TelemetryConsolePage, { type LogItem } from './pages/TelemetryConsolePage.vue'
import ManualPage from './pages/ManualPage.vue'
import type { LegStatus } from './components/LegStatusDrawer.vue'
import type { robot } from './proto/data'
import { apiClient, type GaitModeParam } from './services/api.client'
import { wsClient } from './services/websocket.client'
import { gamepadService } from './services/gamepad'

const activeTab = ref<TabId>('gamepad')
const telemetryPageRef = ref<InstanceType<typeof TelemetryConsolePage> | null>(null)
const manualPageRef = ref<InstanceType<typeof ManualPage> | null>(null)

// Top bar telemetry
const ping = ref<number | null>(null)
const batteryVoltage = ref(7.8)
const batteryPercent = ref(85)
const noBattery = ref(false)
const groundDistance = ref<number | null>(null)

// Power hold state
const powerOn = ref(true)
const isHoldingPower = ref(false)
const holdProgress = ref(0)
let holdTimer: ReturnType<typeof setInterval> | null = null

const togglePowerStart = () => {
  if (wsClient.reconnectIfNeeded()) {
    addLog('Reconnecting WebSocket...', 'INFO')
  }

  isHoldingPower.value = true
  holdProgress.value = 0
  const interval = 50
  const totalTime = 800
  const step = (interval / totalTime) * 100

  holdTimer = setInterval(() => {
    holdProgress.value += step
    if (holdProgress.value >= 100) {
      if (holdTimer) clearInterval(holdTimer)
      holdTimer = null
      powerOn.value = !powerOn.value
      isHoldingPower.value = false
      holdProgress.value = 0
      const value = powerOn.value ? 'on' : 'off'
      addLog(`Power -> ${powerOn.value ? 'ON' : 'OFF'}`, 'INFO')
      if (powerOn.value) {
        if (wsClient.reconnectIfNeeded()) {
          addLog('Reconnecting WebSocket...', 'INFO')
        }
      } else {
        wsClient.disconnect()
        ping.value = null
      }
      apiClient.setPower(value).catch((err: unknown) => {
        const message = err instanceof Error ? err.message : String(err)
        addLog(`API /api/power?value=${value} failed: ${message}`, 'ERROR')
      })
    }
  }, interval)
}

const togglePowerEnd = () => {
  if (isHoldingPower.value) {
    if (holdTimer) clearInterval(holdTimer)
    holdTimer = null
    isHoldingPower.value = false
    holdProgress.value = 0
  }
}

// Gamepad control state
const activeGait = ref<GaitMode>('TRIPOD')
const currentPose = ref<PoseMode>('STAND')
const eStopTriggered = ref(false)

const joystickState = ref({ x: 0, y: 0, z: 0, yaw: 0 })

const sendCurrentJoystick = () => {
  wsClient.sendJoystick({
    x: joystickState.value.x,
    y: joystickState.value.y,
    z: joystickState.value.z,
    yaw: joystickState.value.yaw
  })
}

const handleJoystickMove = (pos: { x: number; y: number }) => {
  joystickState.value.x = pos.x
  joystickState.value.y = pos.y
  sendCurrentJoystick()
}

const handleRightStickMove = (z: number) => {
  joystickState.value.z = z
  sendCurrentJoystick()
}

const handleYawChange = (yaw: number) => {
  if (joystickState.value.yaw === yaw) return
  joystickState.value.yaw = yaw
  sendCurrentJoystick()
}

const WALK_MODE_MAP: Record<number, GaitMode> = {
  0: 'TRIPOD',
  1: 'WAVE',
  2: 'RIPPLE'
}

const applyTelemetry = (telemetry: robot.data.Telemetry) => {
  if (telemetry.floorHeight < 0) {
    groundDistance.value = null
  } else {
    groundDistance.value = Number(telemetry.floorHeight.toFixed(1))
  }
  powerOn.value = Boolean(telemetry.isPowered)
  if (telemetry.batteryPercentage < 0) {
    noBattery.value = true
  } else {
    noBattery.value = false
    batteryPercent.value = Math.max(0, Math.min(100, Math.round(telemetry.batteryPercentage)))
  }

  const mappedGait = WALK_MODE_MAP[telemetry.currentWalkMode]
  if (mappedGait) {
    activeGait.value = mappedGait
  }

  const legMapping: Array<{ id: LegStatus['id']; data: robot.data.LegData.$Properties | null | undefined }> = [
    { id: 'FL', data: telemetry.leftFront },
    { id: 'ML', data: telemetry.leftMiddle },
    { id: 'RL', data: telemetry.leftBack },
    { id: 'FR', data: telemetry.rightFront },
    { id: 'MR', data: telemetry.rightMiddle },
    { id: 'RR', data: telemetry.rightBack }
  ]

  let hasNewFault = false

  for (const item of legMapping) {
    if (!item.data) continue
    const leg = legs.value.find((l) => l.id === item.id)
    if (!leg) continue

    const wasWorking = leg.working
    const isWorking = Boolean(item.data.isWorking)

    leg.working = isWorking
    leg.coxaAngle = item.data.coxaAngle ?? 0
    leg.femurAngle = item.data.femurAngle ?? 0
    leg.tibiaAngle = item.data.tibiaAngle ?? 0

    if (wasWorking && !isWorking) {
      hasNewFault = true
      addLog(`Leg not working: ${leg.id} (${leg.label})`, 'ALERT')
    }
  }

  if (hasNewFault) {
    activeTab.value = 'telemetry'
  }
}

wsClient.connect({
  onOpen: () => addLog('WebSocket connected', 'INFO'),
  onClose: () => {
    ping.value = null
    addLog('WebSocket disconnected', 'WARN')
  },
  onError: () => addLog('WebSocket connection error', 'ERROR'),
  onPing: (rttMs) => {
    ping.value = rttMs
  },
  onTelemetry: (telemetry) => {
    applyTelemetry(telemetry)
  },
  onAlert: (alert) => {
    const alertJson = alert.toJSON()
    console.warn('[Alert]', JSON.stringify(alertJson))
    const codePrefix = alert.code ? `[${alert.code}] ` : ''
    addLog(`${codePrefix}${alert.message}`, 'ALERT')
  }
})

const handleGaitChange = (gait: GaitMode) => {
  activeGait.value = gait
  const mode = gait.toLowerCase() as GaitModeParam
  apiClient.setMode(mode).catch((err: unknown) => {
    const message = err instanceof Error ? err.message : String(err)
    addLog(`API /api/mode?value=${mode} failed: ${message}`, 'ERROR')
  })
}

const triggerEStop = () => {
  eStopTriggered.value = true
  addLog('E-STOP: PWM outputs cut off', 'ALERT')
  apiClient.stop().catch((err: unknown) => {
    const message = err instanceof Error ? err.message : String(err)
    addLog(`API /api/stop failed: ${message}`, 'ERROR')
  })
  setTimeout(() => {
    eStopTriggered.value = false
  }, 3000)
}



// 6 legs status
const legs = ref<LegStatus[]>([
  { id: 'FL', label: 'Передняя левая', working: true, temp: 38, coxaAngle: 0, femurAngle: 0, tibiaAngle: 0 },
  { id: 'ML', label: 'Средняя левая', working: true, temp: 40, coxaAngle: 0, femurAngle: 0, tibiaAngle: 0 },
  { id: 'RL', label: 'Задняя левая', working: true, temp: 40, coxaAngle: 0, femurAngle: 0, tibiaAngle: 0 },
  { id: 'FR', label: 'Передняя правая', working: true, temp: 39, coxaAngle: 0, femurAngle: 0, tibiaAngle: 0 },
  { id: 'MR', label: 'Средняя правая', working: true, temp: 41, coxaAngle: 0, femurAngle: 0, tibiaAngle: 0 },
  { id: 'RR', label: 'Задняя правая', working: true, temp: 37, coxaAngle: 0, femurAngle: 0, tibiaAngle: 0 }
])

// Console logs
const logs = ref<LogItem[]>([
  { id: 1, time: '12:40:01', level: 'INFO', text: 'System boot OK' },
  { id: 2, time: '12:40:02', level: 'INFO', text: 'MPU6050 calibrated' },
  { id: 3, time: '12:40:03', level: 'INFO', text: 'PCA9685 18-DOF PWM active (100Hz)' },
  { id: 4, time: '12:41:15', level: 'WARN', text: 'WiFi ping spike: 75ms' },
  { id: 5, time: '12:42:00', level: 'ALERT', text: 'Leg ML fault: servo overheat (58°C)' },
  { id: 6, time: '12:43:10', level: 'INFO', text: 'Gait -> TRIPOD' }
])

const addLog = (text: string, level: LogItem['level'] = 'INFO') => {
  const now = new Date()
  const time = now.toTimeString().split(' ')[0] ?? '00:00:00'
  logs.value.push({ id: Date.now() + Math.random(), time, level, text })
  if (logs.value.length > 500) logs.value.shift()
}

const NAV_TABS: TabId[] = ['gamepad', 'telemetry', 'manual']

const switchTabByOffset = (delta: number) => {
  const currentIdx = NAV_TABS.indexOf(activeTab.value)
  const nextIdx = (currentIdx + delta + NAV_TABS.length) % NAV_TABS.length
  const nextTab = NAV_TABS[nextIdx] ?? 'gamepad'
  if (activeTab.value === 'gamepad' && nextTab !== 'gamepad') {
    if (joystickState.value.x !== 0 || joystickState.value.y !== 0 || joystickState.value.z !== 0 || joystickState.value.yaw !== 0) {
      joystickState.value = { x: 0, y: 0, z: 0, yaw: 0 }
      sendCurrentJoystick()
    }
  }
  activeTab.value = nextTab
}

gamepadService.start({
  onConnect: (pad) => addLog(`Gamepad connected: ${pad.id}`, 'INFO'),
  onDisconnect: (pad) => addLog(`Gamepad disconnected: ${pad.id}`, 'WARN'),
  onLeftStickMove: (pos) => {
    if (activeTab.value === 'gamepad') {
      handleJoystickMove(pos)
    }
  },
  onLeftStickFrame: ({ y }) => {
    if (activeTab.value === 'telemetry' && y !== 0) {
      telemetryPageRef.value?.scrollBy((-y / 100) * 14)
    }
  },
  onLeftStickFlickX: (dir) => {
    if (activeTab.value === 'manual') {
      if (dir > 0) {
        manualPageRef.value?.nextSlide()
      } else {
        manualPageRef.value?.prevSlide()
      }
    }
  },
  onRightStickMove: (z) => {
    if (activeTab.value === 'gamepad') {
      handleRightStickMove(z)
    }
  },
  onYawChange: (yaw) => {
    if (activeTab.value === 'gamepad') {
      handleYawChange(yaw)
    }
  },
  onRtPress: () => {
    if (activeTab.value === 'telemetry') {
      telemetryPageRef.value?.toggleDrawer()
    }
  },
  onGaitChange: (gait) => {
    handleGaitChange(gait)
    addLog(`Gait -> ${gait}`, 'INFO')
  },
  onEStop: triggerEStop,
  onPowerStart: togglePowerStart,
  onPowerEnd: togglePowerEnd,
  onPrevTab: () => switchTabByOffset(-1),
  onNextTab: () => switchTabByOffset(1)
})

onUnmounted(() => {
  gamepadService.stop()
  wsClient.disconnect()
})
</script>

<template>
  <div class="gcs-container">
    <OrientationGuard />

    <TopBar
      :ping="ping"
      :battery-voltage="batteryVoltage"
      :battery-percent="batteryPercent"
      :no-battery="noBattery"
      :ground-distance="groundDistance"
    />

    <div class="main-body">
      <Navigation v-model:active-tab="activeTab" />

      <main class="content-area">
        <GamepadPage
          v-if="activeTab === 'gamepad'"
          :active-gait="activeGait"
          v-model:current-pose="currentPose"
          :power-on="powerOn"
          :is-holding-power="isHoldingPower"
          :hold-progress="holdProgress"
          :e-stop-triggered="eStopTriggered"
          :joystick-pos="{ x: joystickState.x, y: joystickState.y }"
          :right-stick-z="joystickState.z"
          :yaw="joystickState.yaw"
          @update:active-gait="handleGaitChange"
          @power-start="togglePowerStart"
          @power-end="togglePowerEnd"
          @estop="triggerEStop"
          @joystick-move="handleJoystickMove"
          @right-stick-move="handleRightStickMove"
          @yaw-change="handleYawChange"
          @log="addLog"
        />

        <TelemetryConsolePage
          v-else-if="activeTab === 'telemetry'"
          ref="telemetryPageRef"
          :logs="logs"
          :legs="legs"
        />

        <ManualPage v-else-if="activeTab === 'manual'" ref="manualPageRef" />
      </main>
    </div>
  </div>
</template>

<style scoped>
.gcs-container {
  display: flex;
  flex-direction: column;
  width: 100vw;
  height: 100vh;
  height: 100dvh;
  background-color: var(--bg-html);
  color: var(--text-primary);
  user-select: none;
  overflow: hidden;
}

.main-body {
  display: flex;
  flex: 1;
  min-height: 0;
  overflow: hidden;
}

.content-area {
  flex: 1;
  min-width: 0;
  min-height: 0;
  background-image:
    linear-gradient(rgba(34, 42, 51, 0.15) 1px, transparent 1px),
    linear-gradient(90deg, rgba(34, 42, 51, 0.15) 1px, transparent 1px);
  background-size: 30px 30px;
  background-color: var(--bg-html);
  padding: var(--content-padding);
  overflow: hidden;
  display: flex;
}
</style>
