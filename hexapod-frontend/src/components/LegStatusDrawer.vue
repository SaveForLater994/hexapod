<script setup lang="ts">
import { ref } from 'vue'

export interface LegStatus {
  id: 'FL' | 'ML' | 'RL' | 'FR' | 'MR' | 'RR'
  label: string
  working: boolean
  temp: number
}

const props = defineProps<{
  legs: LegStatus[]
}>()

const isExpanded = ref(false)

const getLeg = (id: LegStatus['id']) => props.legs.find((l) => l.id === id)
const legColor = (id: LegStatus['id']) => (getLeg(id)?.working ? '#00E676' : '#FF3D00')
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

    <!-- Expanded state: Hexapod leg map + 6 leg details -->
    <div v-else class="drawer-content">
      <div class="hex-map">
        <svg viewBox="0 0 220 170" class="hex-svg">
          <!-- Body -->
          <polygon
            points="85,45 135,45 150,85 135,125 85,125 70,85"
            fill="#0d1116"
            stroke="#222a33"
            stroke-width="2"
          />
          <polygon points="110,56 103,68 117,68" fill="#00d2ff" opacity="0.7" />

          <!-- FL -->
          <line x1="85" y1="50" x2="36" y2="26" :stroke="legColor('FL')" stroke-width="3" stroke-linecap="round" />
          <circle cx="36" cy="26" r="5" :fill="legColor('FL')" />
          <text x="20" y="20" fill="#9099a3" font-size="10" class="mono">FL</text>

          <!-- ML -->
          <line x1="70" y1="85" x2="22" y2="85" :stroke="legColor('ML')" stroke-width="3" stroke-linecap="round" />
          <circle cx="22" cy="85" r="5" :fill="legColor('ML')" />
          <text x="6" y="75" fill="#9099a3" font-size="10" class="mono">ML</text>

          <!-- RL -->
          <line x1="85" y1="120" x2="36" y2="144" :stroke="legColor('RL')" stroke-width="3" stroke-linecap="round" />
          <circle cx="36" cy="144" r="5" :fill="legColor('RL')" />
          <text x="20" y="160" fill="#9099a3" font-size="10" class="mono">RL</text>

          <!-- FR -->
          <line x1="135" y1="50" x2="184" y2="26" :stroke="legColor('FR')" stroke-width="3" stroke-linecap="round" />
          <circle cx="184" cy="26" r="5" :fill="legColor('FR')" />
          <text x="188" y="20" fill="#9099a3" font-size="10" class="mono">FR</text>

          <!-- MR -->
          <line x1="150" y1="85" x2="198" y2="85" :stroke="legColor('MR')" stroke-width="3" stroke-linecap="round" />
          <circle cx="198" cy="85" r="5" :fill="legColor('MR')" />
          <text x="196" y="75" fill="#9099a3" font-size="10" class="mono">MR</text>

          <!-- RR -->
          <line x1="135" y1="120" x2="184" y2="144" :stroke="legColor('RR')" stroke-width="3" stroke-linecap="round" />
          <circle cx="184" cy="144" r="5" :fill="legColor('RR')" />
          <text x="188" y="160" fill="#9099a3" font-size="10" class="mono">RR</text>
        </svg>
      </div>

      <div class="leg-list">
        <div
          v-for="leg in legs"
          :key="leg.id"
          class="leg-row"
          :class="{ faulty: !leg.working }"
        >
          <span class="led-dot small" :class="leg.working ? 'led-ok' : 'led-err'" />
          <span class="mono leg-id">{{ leg.id }}</span>
          <span class="leg-name">{{ leg.label }}</span>
          <span class="mono leg-temp" :class="leg.working ? 'text-primary' : 'text-red'">
            {{ leg.temp }}°C
          </span>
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
  width: 310px;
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
  width: 10px;
  height: 10px;
  cursor: default;
}

.led-ok {
  background-color: var(--accent-green);
  box-shadow: 0 0 10px rgba(0, 230, 118, 0.75);
}

.led-err {
  background-color: var(--accent-red);
  box-shadow: 0 0 12px rgba(255, 61, 0, 0.9);
  animation: pulse-opacity 1s ease-in-out infinite;
}

/* Expanded details */
.drawer-content {
  flex: 1;
  display: flex;
  flex-direction: column;
  padding: 14px;
  gap: 14px;
  overflow-y: auto;
}

.hex-map {
  background: rgba(8, 10, 12, 0.55);
  border: 1px solid var(--border-panel);
  border-radius: 6px;
  padding: 10px;
  display: flex;
  align-items: center;
  justify-content: center;
}

.hex-svg {
  width: 100%;
  max-width: 220px;
  height: auto;
}

.leg-list {
  display: flex;
  flex-direction: column;
  gap: 8px;
}

.leg-row {
  display: flex;
  align-items: center;
  gap: 10px;
  padding: 9px 12px;
  background: rgba(8, 10, 12, 0.45);
  border: 1px solid var(--border-panel);
  border-radius: 4px;
  font-size: 12px;
}

.leg-row.faulty {
  border-color: rgba(255, 61, 0, 0.55);
  background: rgba(255, 61, 0, 0.08);
}

.leg-id {
  font-weight: 700;
  color: var(--text-highlight);
  width: 24px;
}

.leg-name {
  flex: 1;
  color: var(--text-primary);
  white-space: nowrap;
  overflow: hidden;
  text-overflow: ellipsis;
}

.leg-temp {
  font-size: 11px;
  font-weight: 600;
}
</style>
