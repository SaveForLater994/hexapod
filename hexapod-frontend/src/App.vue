<script setup lang="ts">
import { ref, onUnmounted } from 'vue'
import TopBar from './components/TopBar.vue'
import OrientationGuard from './components/OrientationGuard.vue'
import Navigation, { type TabId } from './components/Navigation.vue'
import GamepadPage, { type GaitMode, type PoseMode } from './pages/GamepadPage.vue'
import TelemetryConsolePage, { type LogItem } from './pages/TelemetryConsolePage.vue'
import ManualPage from './pages/ManualPage.vue'
import type { LegStatus } from './components/LegStatusDrawer.vue'
import { apiClient, type GaitModeParam } from './services/api.client'
import { wsClient } from './services/websocket.client'

const activeTab = ref<TabId>('gamepad')

// Top bar telemetry
const ping = ref(12)
const batteryVoltage = ref(7.8)
const batteryPercent = ref(85)
const noBattery = ref(false)
const roll = ref(2)
const pitch = ref(-1)
const groundDistance = ref(12)

// Power hold state
const powerOn = ref(true)
const isHoldingPower = ref(false)
const holdProgress = ref(0)
let holdTimer: ReturnType<typeof setInterval> | null = null

const togglePowerStart = () => {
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

wsClient.connect({
  onOpen: () => addLog('WebSocket connected', 'INFO'),
  onClose: () => addLog('WebSocket disconnected', 'WARN'),
  onError: () => addLog('WebSocket connection error', 'ERROR')
})

onUnmounted(() => {
  wsClient.disconnect()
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
  { id: 'FL', label: 'Передняя левая', working: true, temp: 38 },
  { id: 'ML', label: 'Средняя левая', working: false, temp: 58 },
  { id: 'RL', label: 'Задняя левая', working: true, temp: 40 },
  { id: 'FR', label: 'Передняя правая', working: true, temp: 39 },
  { id: 'MR', label: 'Средняя правая', working: true, temp: 41 },
  { id: 'RR', label: 'Задняя правая', working: true, temp: 37 }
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
</script>

<template>
  <div class="gcs-container">
    <OrientationGuard />

    <TopBar
      :ping="ping"
      :battery-voltage="batteryVoltage"
      :battery-percent="batteryPercent"
      :no-battery="noBattery"
      :roll="roll"
      :pitch="pitch"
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
          :logs="logs"
          :legs="legs"
        />

        <ManualPage v-else-if="activeTab === 'manual'" />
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
  padding: 16px;
  overflow: hidden;
  display: flex;
}
</style>
