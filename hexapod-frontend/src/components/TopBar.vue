<script setup lang="ts">
import BatteryIndicator from './BatteryIndicator.vue'

defineProps<{
  ping: number
  batteryVoltage: number
  batteryPercent: number
  noBattery?: boolean
  roll: number
  pitch: number
  groundDistance: number
}>()
</script>

<template>
  <header class="top-bar">
    <!-- WiFi Ping -->
    <div class="telemetry-item" :title="`${ping}ms`">
      <svg
        class="icon-svg"
        :class="ping < 50 ? 'text-green' : ping < 150 ? 'text-amber' : 'text-red'"
        viewBox="0 0 24 24"
        fill="none"
        stroke="currentColor"
        stroke-width="2"
        stroke-linecap="round"
        stroke-linejoin="round"
      >
        <path d="M5 12.55a11 11 0 0 1 14.08 0" />
        <path d="M2 8.82a15 15 0 0 1 20 0" />
        <path d="M8.53 16.11a6 6 0 0 1 6.95 0" />
        <circle cx="12" cy="20" r="1" fill="currentColor" stroke="none" />
      </svg>
      <span class="mono value" :class="ping < 50 ? 'text-green' : ping < 150 ? 'text-amber' : 'text-red'">
        {{ ping }}ms
      </span>
    </div>

    <div class="divider-v" />

    <!-- Orientation -->
    <div class="telemetry-item" :title="`${roll}° / ${pitch}°`">
      <svg
        class="icon-svg text-cyan"
        viewBox="0 0 24 24"
        fill="none"
        stroke="currentColor"
        stroke-width="2"
        stroke-linecap="round"
        stroke-linejoin="round"
      >
        <circle cx="12" cy="12" r="9" />
        <line x1="12" y1="3" x2="12" y2="21" />
        <line x1="3" y1="12" x2="21" y2="12" />
      </svg>
      <span class="mono value text-highlight">
        {{ roll >= 0 ? `+${roll}` : roll }}° / {{ pitch >= 0 ? `+${pitch}` : pitch }}°
      </span>
      <div class="horizon-mini">
        <div class="horizon-line" :style="{ transform: `rotate(${roll}deg)` }" />
      </div>
    </div>

    <div class="divider-v" />

    <!-- Ground Distance -->
    <div class="telemetry-item" :title="`Расстояние до пола: ${groundDistance} см`">
      <svg
        class="icon-svg text-cyan"
        viewBox="0 0 24 24"
        fill="none"
        stroke="currentColor"
        stroke-width="2"
        stroke-linecap="round"
        stroke-linejoin="round"
      >
        <path d="M12 4v13" />
        <path d="M7 12l5 5 5-5" />
        <line x1="5" y1="20" x2="19" y2="20" />
      </svg>
      <span class="mono value text-highlight">
        {{ groundDistance }} см
      </span>
    </div>

    <!-- Battery on the right edge -->
    <BatteryIndicator
      :voltage="batteryVoltage"
      :percent="batteryPercent"
      :no-battery="noBattery"
    />
  </header>
</template>

<style scoped>
.top-bar {
  height: 58px;
  background-color: var(--bg-panel);
  border-bottom: 1px solid var(--border-panel);
  display: flex;
  align-items: center;
  padding: 0 20px;
  gap: 20px;
  flex-shrink: 0;
}

.telemetry-item {
  display: flex;
  align-items: center;
  gap: 10px;
}

.icon-svg {
  width: 24px;
  height: 24px;
  flex-shrink: 0;
  display: block;
}

.value {
  font-size: 13px;
  font-weight: 600;
  white-space: nowrap;
}

.divider-v {
  width: 1px;
  height: 26px;
  background-color: var(--border-panel);
}

.horizon-mini {
  width: 30px;
  height: 18px;
  border: 1px solid var(--border-panel);
  border-radius: 3px;
  position: relative;
  overflow: hidden;
  background: rgba(0, 0, 0, 0.35);
}

.horizon-line {
  width: 100%;
  height: 2px;
  background-color: var(--accent-cyan);
  position: absolute;
  top: 7px;
  transition: transform 0.15s ease;
}
</style>
