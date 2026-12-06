<script setup lang="ts">
import { ref, onMounted, onUnmounted } from 'vue'
import nipplejs from 'nipplejs'

const emit = defineEmits<{
  (e: 'move', pos: { x: number; y: number }): void
}>()

const joystickZone = ref<HTMLDivElement | null>(null)
const joystickPos = ref({ x: 0, y: 0 })
let manager: any = null
let initTimer: ReturnType<typeof setTimeout> | null = null

onMounted(() => {
  initTimer = setTimeout(() => {
    if (joystickZone.value) {
      manager = nipplejs.create({
        zone: joystickZone.value,
        mode: 'static',
        position: { left: '50%', top: '50%' },
        color: '#00D2FF',
        size: 140
      })
      manager.on('move', (_evt: any, data: any) => {
        if (data && data.vector) {
          joystickPos.value = {
            x: Math.round(data.vector.x * 100),
            y: Math.round(data.vector.y * 100)
          }
          emit('move', joystickPos.value)
        }
      })
      manager.on('end', () => {
        joystickPos.value = { x: 0, y: 0 }
        emit('move', joystickPos.value)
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
  <div class="joystick-section">
    <div ref="joystickZone" class="nipple-zone" />
    <div class="mono vector-readout">
      X: {{ joystickPos.x }} | Y: {{ joystickPos.y }}
    </div>
  </div>
</template>

<style scoped>
.joystick-section {
  display: flex;
  flex-direction: column;
  align-items: center;
  justify-content: center;
  position: relative;
}

.nipple-zone {
  width: 160px;
  height: 160px;
  position: relative;
  background: rgba(0, 0, 0, 0.3);
  border: 1px dashed var(--border-panel);
  border-radius: 50%;
  margin: 10px 0;
}

.vector-readout {
  font-size: 11px;
  color: var(--text-highlight);
  margin-top: 4px;
}
</style>
