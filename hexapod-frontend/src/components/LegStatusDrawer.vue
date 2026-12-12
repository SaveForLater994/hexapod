<script setup lang="ts">
import { ref, computed } from 'vue'
import HexapodLegMap, { type LegStatus } from './HexapodLegMap.vue'

export type { LegStatus }

const props = defineProps<{
  legs: LegStatus[]
}>()

const isExpanded = ref(false)

const faultyLegs = computed(() => props.legs.filter((leg) => !leg.working))
</script>

<template>
  <aside class="leg-drawer" :class="{ expanded: isExpanded }">
    <!-- Toggle button -->
    <button
      type="button"
      class="drawer-toggle"
      :title="isExpanded ? 'Свернуть' : 'Статус ног'"
      @click="isExpanded = !isExpanded"
    >
      <svg
        class="toggle-icon"
        :class="{ rotated: isExpanded }"
        viewBox="0 0 24 24"
        fill="none"
        stroke="currentColor"
        stroke-width="2"
        stroke-linecap="round"
        stroke-linejoin="round"
      >
        <polyline points="15 18 9 12 15 6" />
      </svg>
    </button>

    <!-- Collapsed state: 6 LEDs only -->
    <div v-if="!isExpanded" class="leds-strip">
      <button
        v-for="leg in legs"
        :key="leg.id"
        type="button"
        class="led-dot"
        :class="leg.working ? 'led-ok' : 'led-err'"
        :title="`${leg.id}: ${leg.working ? 'OK' : 'ERR'}`"
        @click="isExpanded = true"
      />
    </div>

    <!-- Expanded state: hexapod picture + error LED(s) only -->
    <div v-else class="drawer-content">
      <HexapodLegMap :legs="legs" />

      <div v-if="faultyLegs.length" class="error-list">
        <div v-for="leg in faultyLegs" :key="leg.id" class="error-item">
          <span class="led-dot small led-err" />
          <span class="mono leg-id">{{ leg.id }}</span>
          <span class="leg-name">{{ leg.label }}</span>
        </div>
      </div>
    </div>
  </aside>
</template>

<style scoped>
.leg-drawer {
  width: 54px;
  background-color: var(--bg-panel);
  border: 1px solid var(--border-panel);
  border-radius: 6px;
  display: flex;
  flex-direction: column;
  flex-shrink: 0;
  transition: width 0.22s ease;
  overflow: hidden;
}

.leg-drawer.expanded {
  width: 280px;
}

.drawer-toggle {
  height: 44px;
  width: 100%;
  background: rgba(8, 10, 12, 0.45);
  border: none;
  border-bottom: 1px solid var(--border-panel);
  color: var(--text-primary);
  display: flex;
  align-items: center;
  justify-content: center;
  cursor: pointer;
  flex-shrink: 0;
  transition: color 0.15s, background-color 0.15s;
}

.drawer-toggle:hover {
  color: var(--accent-cyan);
  background: rgba(0, 210, 255, 0.08);
}

.toggle-icon {
  width: 20px;
  height: 20px;
  transition: transform 0.22s ease;
}

.toggle-icon.rotated {
  transform: rotate(180deg);
}

/* Collapsed LED strip */
.leds-strip {
  flex: 1;
  display: flex;
  flex-direction: column;
  align-items: center;
  justify-content: center;
  gap: 20px;
  padding: 16px 0;
}

.led-dot {
  width: 16px;
  height: 16px;
  border-radius: 50%;
  border: none;
  cursor: pointer;
  flex-shrink: 0;
  transition: transform 0.15s ease;
}

.led-dot:hover {
  transform: scale(1.15);
}

.led-dot.small {
  width: 12px;
  height: 12px;
  cursor: default;
}

.led-ok {
  background-color: var(--accent-green);
  box-shadow: 0 0 10px rgba(0, 230, 118, 0.75);
}

.led-err {
  background-color: var(--accent-red);
  box-shadow: 0 0 10px rgba(255, 61, 0, 0.85);
}

/* Expanded details */
.drawer-content {
  flex: 1;
  display: flex;
  flex-direction: column;
  align-items: center;
  justify-content: center;
  padding: 20px 16px;
  gap: 24px;
}

.error-list {
  width: 100%;
  display: flex;
  flex-direction: column;
  gap: 10px;
}

.error-item {
  display: flex;
  align-items: center;
  gap: 10px;
  padding: 10px 12px;
  border-radius: 6px;
  background: rgba(255, 61, 0, 0.08);
  border: 1px solid rgba(255, 61, 0, 0.45);
  font-size: 13px;
}

.leg-id {
  font-weight: 700;
  color: var(--text-highlight);
}

.leg-name {
  color: var(--text-primary);
}
</style>
