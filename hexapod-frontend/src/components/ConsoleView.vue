<script setup lang="ts">
defineProps<{
  logs: Array<{ id: number; time: string; level: string; text: string }>
}>()

defineEmits<{
  (e: 'clear'): void
}>()
</script>

<template>
  <section class="screen-view console-view">
    <div class="panel console-panel">
      <div class="panel-header">
        <div>
          <span class="title">СИСТЕМНАЯ КОНСОЛЬ</span>
          <span class="subtitle">СИСТЕМНЫЕ ЛОГИ И СОБЫТИЯ</span>
        </div>
        <span class="mono text-primary">ADMINISTRATOR: SYSTEM CONSOLE</span>
      </div>

      <div class="console-output mono">
        <div v-for="log in logs" :key="log.id" class="log-line">
          <span class="log-time">[{{ log.time }}]</span>
          <span :class="{
            'text-cyan': log.level === 'INFO',
            'text-amber': log.level === 'WARN',
            'text-red': log.level === 'ALERT' || log.level === 'ERROR'
          }">[{{ log.level }}]</span>
          <span class="log-msg">{{ log.text }}</span>
        </div>
      </div>

      <div class="console-bottom-bar">
        <button class="orange-btn" @click="$emit('clear')">ОЧИСТИТЬ КОНСОЛЬ</button>
        <span class="mono text-primary">BUFFER: {{ logs.length }} / 1000</span>
      </div>
    </div>
  </section>
</template>

<style scoped>
.console-view {
  display: flex;
  width: 100%;
  height: 100%;
}

.panel {
  background-color: var(--bg-panel);
  border: 1px solid var(--border-panel);
  border-radius: 4px;
  display: flex;
  flex-direction: column;
  position: relative;
  clip-path: polygon(
    0 0, 
    calc(100% - 10px) 0, 
    100% 10px, 
    100% 100%, 
    10px 100%, 
    0 calc(100% - 10px)
  );
}

.panel-header {
  height: 38px;
  padding: 0 16px;
  display: flex;
  align-items: center;
  justify-content: space-between;
  border-bottom: 1px solid var(--border-panel);
  background: rgba(17, 21, 26, 0.95);
}

.title {
  font-size: 12px;
  font-weight: 700;
  color: var(--text-highlight);
  letter-spacing: 1px;
}

.subtitle {
  font-size: 10px;
  color: var(--text-primary);
  display: block;
}

.console-panel {
  flex: 1;
  display: flex;
  flex-direction: column;
}

.console-output {
  flex: 1;
  padding: 12px;
  overflow-y: auto;
  font-size: 11px;
  line-height: 1.5;
  background: rgba(0,0,0,0.4);
  display: flex;
  flex-direction: column;
  gap: 4px;
}

.log-line {
  display: flex;
  gap: 8px;
}

.log-time {
  color: var(--text-primary);
}

.console-bottom-bar {
  padding: 12px;
  border-top: 1px solid var(--border-panel);
  display: flex;
  align-items: center;
  justify-content: space-between;
  background: rgba(17, 21, 26, 0.9);
}

.orange-btn {
  background: var(--accent-orange);
  border: none;
  color: var(--text-highlight);
  font-weight: 700;
  padding: 8px 16px;
  font-size: 11px;
  cursor: pointer;
  border-radius: 2px;
  transition: all 0.2s;
}

.orange-btn:hover {
  filter: brightness(1.2);
}
</style>
