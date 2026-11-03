<script setup lang="ts">
import { ref } from 'vue'
import TopBar from './components/TopBar.vue'
import Navigation from './components/Navigation.vue'
import DashboardView from './components/DashboardView.vue'
import TelemetryView from './components/TelemetryView.vue'
import ControlView from './components/ControlView.vue'
import ConsoleView from './components/ConsoleView.vue'
import ProfileView from './components/ProfileView.vue'
import InfoView from './components/InfoView.vue'

// Navigation state
const activeTab = ref<'dashboard' | 'telemetry' | 'control' | 'console' | 'profile' | 'info'>('dashboard')

// Top bar telemetry data
const ping = ref(12)
const batteryVoltage = ref(7.8)
const batteryPercent = ref(85)
const currentLoad = ref(1.4)
const roll = ref(2)
const pitch = ref(-1)

// Dashboard Power state
const powerOn = ref(true)
const isHoldingPower = ref(false)
const holdProgress = ref(0)
let holdTimer: any = null

const togglePowerStart = () => {
  isHoldingPower.value = true
  holdProgress.value = 0
  const interval = 50 // ms
  const totalTime = 800 // 0.8s
  const step = (interval / totalTime) * 100
  
  holdTimer = setInterval(() => {
    holdProgress.value += step
    if (holdProgress.value >= 100) {
      clearInterval(holdTimer)
      powerOn.value = !powerOn.value
      isHoldingPower.value = false
      holdProgress.value = 0
      addLog(`[INFO] Master Power toggled to: ${powerOn.value ? 'ON' : 'OFF'}`, 'INFO')
    }
  }, interval)
}

const togglePowerEnd = () => {
  if (isHoldingPower.value) {
    clearInterval(holdTimer)
    isHoldingPower.value = false
    holdProgress.value = 0
  }
}

// Control state
const activeGait = ref<'TRIPOD' | 'WAVE' | 'RIPPLE'>('TRIPOD')
const currentPose = ref<'STAND' | 'SIT'>('STAND')
const eStopTriggered = ref(false)

const triggerEStop = () => {
  eStopTriggered.value = true
  addLog('[ALERT] E-STOP TRIGGERED! All PWM outputs cut off immediately.', 'ALERT')
  setTimeout(() => {
    eStopTriggered.value = false
  }, 3000)
}

// Console logs
interface LogItem {
  id: number
  time: string
  level: 'INFO' | 'WARN' | 'ALERT' | 'ERROR'
  text: string
}

const logs = ref<LogItem[]>([
  { id: 1, time: '12:40:01', level: 'INFO', text: 'System boot sequence initiated. Flash bundle OK (312 KB).' },
  { id: 2, time: '12:40:02', level: 'INFO', text: 'MPU6050 gyro initialized successfully. Roll/Pitch calibrated.' },
  { id: 3, time: '12:40:03', level: 'INFO', text: 'PCA9685 18-DOF PWM servo drivers active (100Hz).' },
  { id: 4, time: '12:41:15', level: 'WARN', text: 'Low ping detected on WiFi AP (75ms).' },
  { id: 5, time: '12:42:00', level: 'ALERT', text: 'Servo ML (Middle-Left Femur): Temperature reached 48°C.' },
  { id: 6, time: '12:43:10', level: 'INFO', text: 'Gait profile switched to [TRIPOD].' }
])

const addLog = (text: string, level: 'INFO' | 'WARN' | 'ALERT' | 'ERROR' = 'INFO') => {
  const now = new Date()
  const time = now.toTimeString().split(' ')[0]
  logs.value.push({ id: Date.now(), time, level, text })
  if (logs.value.length > 500) logs.value.shift()
}

const clearLogs = () => {
  logs.value = []
  addLog('Console buffer cleared by administrator.', 'INFO')
}

// Alerts list for dashboard
const alerts = ref([
  { id: 1, type: 'ALERT', text: 'Серво ML: Перегрев (48°C)' },
  { id: 2, type: 'WARNING', text: 'Низкий пинг (75ms)' },
  { id: 3, type: 'INFO', text: 'Сессия активна. ID: GCS-0419' }
])
</script>

<template>
  <div class="gcs-container">
    <!-- TOP BAR -->
    <TopBar 
      :ping="ping"
      :battery-voltage="batteryVoltage"
      :battery-percent="batteryPercent"
      :current-load="currentLoad"
      :roll="roll"
      :pitch="pitch"
    />

    <!-- MAIN BODY AREA -->
    <div class="main-body">
      <!-- LEFT NAVIGATION SIDEBAR -->
      <Navigation v-model:active-tab="activeTab" />

      <!-- CENTRAL DIAGNOSTIC / ACTION AREA -->
      <main class="content-area">
        <DashboardView 
          v-if="activeTab === 'dashboard'"
          :power-on="powerOn"
          :is-holding-power="isHoldingPower"
          :hold-progress="holdProgress"
          :battery-percent="batteryPercent"
          :alerts="alerts"
          @power-start="togglePowerStart"
          @power-end="togglePowerEnd"
        />

        <TelemetryView v-if="activeTab === 'telemetry'" />

        <ControlView 
          v-if="activeTab === 'control'"
          v-model:active-gait="activeGait"
          v-model:current-pose="currentPose"
          :e-stop-triggered="eStopTriggered"
          @estop="triggerEStop"
          @log="addLog"
        />

        <ConsoleView 
          v-if="activeTab === 'console'"
          :logs="logs"
          @clear="clearLogs"
        />

        <ProfileView v-if="activeTab === 'profile'" />

        <InfoView 
          v-if="activeTab === 'info'"
          @reboot="addLog('[WARN] MCU Reboot command issued by administrator.', 'WARN')"
        />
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
  font-family: 'Inter', system-ui, sans-serif;
  user-select: none;
  overflow: hidden;
}

.main-body {
  display: flex;
  flex: 1;
  overflow: hidden;
}

.content-area {
  flex: 1;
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
