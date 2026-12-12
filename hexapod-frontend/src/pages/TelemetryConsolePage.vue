<script setup lang="ts">
import LegStatusDrawer, { type LegStatus } from '../components/LegStatusDrawer.vue'

export interface LogItem {
  id: number
  time: string
  level: 'INFO' | 'WARN' | 'ALERT' | 'ERROR'
  text: string
}

defineProps<{
  logs: LogItem[]
  legs: LegStatus[]
}>()
</script>

<template>
  <section class="telemetry-console-page">
    <!-- Large Central Console -->
    <div class="console-panel">
      <div class="console-output mono">
        <div v-for="log in logs" :key="log.id" class="log-line">
          <span class="log-time">[{{ log.time }}]</span>
          <span
            class="log-level"
            :class="{
              'text-cyan': log.level === 'INFO',
              'text-amber': log.level === 'WARN',
              'text-red': log.level === 'ALERT' || log.level === 'ERROR'
            }"
          >[{{ log.level }}]</span>
          <span class="log-msg">{{ log.text }}</span>
        </div>
      </div>
    </div>

    <!-- Collapsible Right Side Drawer with 6 Leg Status LEDs -->
    <LegStatusDrawer :legs="legs" />
  </section>
</template>

<style scoped>
.telemetry-console-page {
  display: flex;
  gap: 14px;
  width: 100%;
  height: 100%;
  min-width: 0;
  min-height: 0;
}

.console-panel {
  flex: 1;
  min-width: 0;
  background-color: var(--bg-panel);
  border: 1px solid var(--border-panel);
  border-radius: 6px;
  display: flex;
  flex-direction: column;
  overflow: hidden;
}

.console-output {
  flex: 1;
  padding: 16px;
  overflow-y: auto;
  font-size: 13px;
  line-height: 1.65;
  background: rgba(0, 0, 0, 0.42);
  display: flex;
  flex-direction: column;
  gap: 6px;
}

.log-line {
  display: flex;
  gap: 10px;
}

.log-time {
  color: var(--text-primary);
  flex-shrink: 0;
}

.log-level {
  font-weight: 700;
  flex-shrink: 0;
}

.log-msg {
  color: var(--text-highlight);
  word-break: break-word;
}
</style>
