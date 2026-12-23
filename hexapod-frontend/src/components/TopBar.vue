<script setup lang="ts">
import BatteryIndicator from './BatteryIndicator.vue'

defineProps<{
  ping: number | null
  batteryVoltage: number
  batteryPercent: number
  noBattery?: boolean
  groundDistance: number | null
}>()
</script>

<template>
  <header class="top-bar">
    <!-- WiFi Ping -->
    <div class="telemetry-item" :title="ping !== null ? `${ping}ms` : 'Нет соединения'">
      <svg
        class="icon-svg"
        :class="ping === null ? 'text-red' : ping < 50 ? 'text-green' : ping < 150 ? 'text-amber' : 'text-red'"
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
      <span
        class="mono value"
        :class="ping === null ? 'text-red' : ping < 50 ? 'text-green' : ping < 150 ? 'text-amber' : 'text-red'"
      >
        {{ ping !== null ? `${ping}ms` : '-- ms' }}
      </span>
    </div>

    <div class="divider-v" />

    <!-- Ground Distance -->
    <div
      class="telemetry-item"
      :title="groundDistance !== null ? `Расстояние до пола: ${groundDistance} см` : 'Датчики отключены'"
    >
      <svg
        class="icon-svg"
        :class="groundDistance === null ? 'text-red' : 'text-cyan'"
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
      <span
        class="mono value"
        :class="groundDistance === null ? 'text-red' : 'text-highlight'"
      >
        {{ groundDistance !== null ? `${groundDistance} см` : '-- см' }}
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
  height: var(--topbar-height);
  background-color: var(--bg-panel);
  border-bottom: 1px solid var(--border-panel);
  display: flex;
  align-items: center;
  padding: 0 var(--topbar-padding-x);
  gap: var(--topbar-gap);
  flex-shrink: 0;
}

.telemetry-item {
  display: flex;
  align-items: center;
  gap: 8px;
}

.icon-svg {
  width: var(--topbar-icon);
  height: var(--topbar-icon);
  flex-shrink: 0;
  display: block;
}

.value {
  font-size: var(--topbar-font);
  font-weight: 600;
  white-space: nowrap;
}

.divider-v {
  width: 1px;
  height: 26px;
  background-color: var(--border-panel);
}

@media (max-width: 800px), (max-height: 500px) {
  .telemetry-item {
    gap: 6px;
  }

  .divider-v {
    height: 20px;
  }
}

@media (max-width: 600px) {
  .telemetry-item {
    gap: 4px;
  }

  .divider-v {
    height: 16px;
  }
}
</style>
