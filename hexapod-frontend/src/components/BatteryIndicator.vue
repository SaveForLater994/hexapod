<script setup lang="ts">
import { computed } from 'vue'

const props = defineProps<{
  voltage: number
  percent: number
}>()

const statusClass = computed(() => {
  if (props.voltage >= 7.2) return 'text-green'
  if (props.voltage >= 6.6) return 'text-amber'
  return 'text-red animate-pulse'
})

const fillWidth = computed(() => {
  const clamped = Math.max(0, Math.min(100, props.percent))
  return (clamped / 100) * 12
})
</script>

<template>
  <div class="battery-indicator" :title="`${voltage}V / ${percent}%`">
    <svg
      class="battery-icon"
      :class="statusClass"
      viewBox="0 0 24 24"
      fill="none"
      stroke="currentColor"
      stroke-width="2"
      stroke-linecap="round"
      stroke-linejoin="round"
    >
      <rect x="2" y="6" width="16" height="12" rx="2" ry="2" />
      <rect
        x="4"
        y="8"
        :width="fillWidth"
        height="8"
        rx="1"
        fill="currentColor"
        stroke="none"
      />
      <line x1="21" y1="10" x2="21" y2="14" stroke-width="2.5" />
    </svg>
    <span class="mono value" :class="statusClass">
      {{ voltage.toFixed(1) }}V · {{ percent }}%
    </span>
  </div>
</template>

<style scoped>
.battery-indicator {
  margin-left: auto;
  display: flex;
  align-items: center;
  gap: 10px;
  padding: 6px 12px;
  background: rgba(8, 10, 12, 0.55);
  border: 1px solid var(--border-panel);
  border-radius: 6px;
}

.battery-icon {
  width: 26px;
  height: 26px;
  flex-shrink: 0;
}

.value {
  font-size: 13px;
  font-weight: 600;
  white-space: nowrap;
}
</style>
