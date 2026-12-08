<script setup lang="ts">
import { ref, onMounted, onUnmounted } from 'vue'
import nipplejs from 'nipplejs'

export type PoseMode = 'STAND' | 'SIT'

defineProps<{
  currentPose: PoseMode
}>()

const emit = defineEmits<{
  (e: 'select', pose: PoseMode): void
  (e: 'move', y: number): void
}>()

const stickZone = ref<HTMLDivElement | null>(null)
const stickY = ref(0)
let manager: any = null
let initTimer: ReturnType<typeof setTimeout> | null = null

onMounted(() => {
  initTimer = setTimeout(() => {
    if (stickZone.value) {
      manager = nipplejs.create({
        zone: stickZone.value,
        mode: 'static',
        position: { left: '50%', top: '50%' },
        color: '#00D2FF',
        size: 140,
        lockY: true
      })
      manager.on('move', (_evt: any, data: any) => {
        if (data && data.vector) {
          stickY.value = Math.round(data.vector.y * 100)
          emit('move', stickY.value)
        }
      })
      manager.on('end', () => {
        stickY.value = 0
        emit('move', 0)
      })
    }
  }, 100)
})

onUnmounted(() => {
  if (initTimer) clearTimeout(initTimer)
  if (manager) {
    manager.destroy()
    manager = null
  }
})
</script>

<template>
  <div class="right-stick-section">
    <div class="stick-shell">
      <button
        type="button"
        class="dir-btn dir-up"
        :class="{ active: currentPose === 'STAND' }"
        title="Встать"
        @click="$emit('select', 'STAND')"
      >
        <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.4" stroke-linecap="round" stroke-linejoin="round">
          <polyline points="18 15 12 9 6 15" />
        </svg>
      </button>

      <div ref="stickZone" class="nipple-zone" />

      <button
        type="button"
        class="dir-btn dir-down"
        :class="{ active: currentPose === 'SIT' }"
        title="Сесть"
        @click="$emit('select', 'SIT')"
      >
        <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.4" stroke-linecap="round" stroke-linejoin="round">
          <polyline points="6 9 12 15 18 9" />
        </svg>
      </button>
    </div>

    <div class="mono vector-readout">
      Y: {{ stickY }}
    </div>
  </div>
</template>

<style scoped>
.right-stick-section {
  display: flex;
  flex-direction: column;
  align-items: center;
  justify-content: center;
  position: relative;
}

.stick-shell {
  position: relative;
  width: 160px;
  height: 160px;
  margin: 10px 0;
  display: flex;
  align-items: center;
  justify-content: center;
}

.nipple-zone {
  width: 160px;
  height: 160px;
  position: relative;
  background: rgba(0, 0, 0, 0.3);
  border: 1px dashed var(--border-panel);
  border-radius: 50%;
}

.dir-btn {
  position: absolute;
  left: 50%;
  transform: translateX(-50%);
  z-index: 5;
  width: 44px;
  height: 24px;
  border-radius: 999px;
  background: rgba(17, 21, 26, 0.92);
  border: 1px solid var(--border-panel);
  color: var(--text-primary);
  display: flex;
  align-items: center;
  justify-content: center;
  cursor: pointer;
  transition: border-color 0.15s ease, color 0.15s ease, background-color 0.15s ease;
}

.dir-btn svg {
  width: 16px;
  height: 16px;
}

.dir-up {
  top: -12px;
}

.dir-down {
  bottom: -12px;
}

.dir-btn:hover {
  border-color: var(--accent-cyan);
  color: var(--text-highlight);
}

.dir-btn.active {
  border-color: var(--accent-cyan);
  background: rgba(0, 210, 255, 0.18);
  color: var(--accent-cyan);
}

.vector-readout {
  font-size: 11px;
  color: var(--text-highlight);
  margin-top: 4px;
}
</style>
