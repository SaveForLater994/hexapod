<script setup lang="ts">
defineProps<{
  ping: number
  batteryVoltage: number
  batteryPercent: number
  currentLoad: number
  roll: number
  pitch: number
}>()
</script>

<template>
  <header class="top-bar">
    <!-- WiFi Module -->
    <div class="telemetry-item">
      <svg class="icon-svg text-green" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
        <path d="M5 12.55a11 11 0 0 1 14.08 0"></path>
        <path d="M1.42 9a16 16 0 0 1 21.16 0"></path>
        <path d="M8.53 16.11a6 6 0 0 1 6.95 0"></path>
        <line x1="12" y1="20" x2="12.01" y2="20"></line>
      </svg>
      <span class="label">WiFi AP</span>
      <span class="mono" :class="ping < 50 ? 'text-green' : ping < 150 ? 'text-amber' : 'text-red'">({{ ping }}ms)</span>
    </div>

    <div class="divider-v"></div>

    <!-- Power Module (2S LiPo) -->
    <div class="telemetry-item">
      <svg class="icon-svg" :class="batteryVoltage >= 7.2 ? 'text-green' : batteryVoltage >= 6.6 ? 'text-amber' : 'text-red animate-pulse'" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
        <rect x="1" y="6" width="18" height="12" rx="2" ry="2"></rect>
        <line x1="23" y1="10" x2="23" y2="14"></line>
      </svg>
      <span class="label">2S LiPo:</span>
      <span class="mono" :class="batteryVoltage >= 7.2 ? 'text-green' : batteryVoltage >= 6.6 ? 'text-amber' : 'text-red'">
        {{ batteryVoltage }}V ({{ batteryPercent }}%)
      </span>
    </div>

    <div class="divider-v"></div>

    <!-- Current Load -->
    <div class="telemetry-item">
      <svg class="icon-svg text-amber" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
        <polygon points="13 2 3 14 12 14 11 22 21 10 12 10 13 2"></polygon>
      </svg>
      <span class="label">Load:</span>
      <span class="mono text-amber">{{ currentLoad }}A</span>
    </div>

    <div class="divider-v"></div>

    <!-- MPU6050 Orientation -->
    <div class="telemetry-item">
      <svg class="icon-svg text-cyan" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
        <circle cx="12" cy="12" r="10"></circle>
        <line x1="12" y1="2" x2="12" y2="22"></line>
        <line x1="2" y1="12" x2="22" y2="12"></line>
      </svg>
      <span class="label">Roll/Pitch:</span>
      <span class="mono text-highlight">(+{{ roll }}° / {{ pitch }}°)</span>
      <div class="horizon-mini">
        <div class="horizon-line" :style="{ transform: `rotate(${roll}deg)` }"></div>
      </div>
    </div>
  </header>
</template>

<style scoped>
.top-bar {
  height: 44px;
  background-color: var(--bg-panel);
  border-bottom: 1px solid var(--border-panel);
  display: flex;
  align-items: center;
  padding: 0 16px;
  gap: 20px;
  flex-shrink: 0;
  font-size: 13px;
}

.telemetry-item {
  display: flex;
  align-items: center;
  gap: 8px;
}

.icon-svg {
  width: 18px;
  height: 18px;
}

.divider-v {
  width: 1px;
  height: 20px;
  background-color: var(--border-panel);
}

.horizon-mini {
  width: 24px;
  height: 14px;
  border: 1px solid var(--border-panel);
  position: relative;
  overflow: hidden;
  background: rgba(0,0,0,0.3);
}

.horizon-line {
  width: 100%;
  height: 2px;
  background-color: var(--accent-cyan);
  position: absolute;
  top: 6px;
}
</style>
