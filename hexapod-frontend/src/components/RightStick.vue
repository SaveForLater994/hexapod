<script setup lang="ts">
import { ref, watch, onMounted, onUnmounted } from 'vue'
import nipplejs from 'nipplejs'

export type PoseMode = 'STAND' | 'SIT'

const props = defineProps<{
  currentPose: PoseMode
  externalZ?: number
}>()

const emit = defineEmits<{
  (e: 'select', pose: PoseMode): void
  (e: 'move', z: number): void
}>()

const stickZone = ref<HTMLDivElement | null>(null)
const frontEl = ref<HTMLElement | null>(null)
const stickZ = ref(0)
let isPointerActive = false
let manager: any = null
let initTimer: ReturnType<typeof setTimeout> | null = null

const applyVisualZ = (z: number) => {
  if (!frontEl.value || !stickZone.value) return
  const zoneSize = stickZone.value.clientHeight
  const knobSize = frontEl.value.offsetHeight
  const maxDist = Math.max(16, (zoneSize - knobSize) / 2 + 12)
  frontEl.value.style.left = '0px'
  frontEl.value.style.top = `${(-z / 100) * maxDist}px`
}

watch(
  () => props.externalZ,
  (z) => {
    if (z === undefined || isPointerActive) return
    stickZ.value = z
    applyVisualZ(z)
  }
)

onMounted(() => {
  initTimer = setTimeout(() => {
    if (stickZone.value) {
      manager = nipplejs.create({
        zone: stickZone.value,
        mode: 'static',
        position: { left: '50%', top: '50%' },
        color: '#00D2FF',
        size: 160,
        restOpacity: 1,
        lockY: true
      })
      frontEl.value = stickZone.value.querySelector('.front')
      manager.on('start', () => {
        isPointerActive = true
      })
      manager.on('move', (evt: any, legacyData?: any) => {
        const data = evt?.data ?? legacyData
        if (data && data.vector) {
          stickZ.value = Math.round(data.vector.y * 100)
          emit('move', stickZ.value)
        }
      })
      manager.on('end', () => {
        isPointerActive = false
        stickZ.value = 0
        emit('move', 0)
      })
    }
  }, 100)
})

onUnmounted(() => {
  if (initTimer) clearTimeout(initTimer)
  frontEl.value = null
  if (manager) {
    manager.destroy()
    manager = null
  }
})
</script>

<template>
  <div class="right-stick-section">
    <div class="stick-shell">
      <div ref="stickZone" class="nipple-zone" />

      <Teleport v-if="frontEl" :to="frontEl">
        <div class="dir-indicator dir-up" title="Встать">
          <svg viewBox="209 198 69 32" aria-hidden="true">
            <path d="M 209 230 L 229 230 L 246 208 L 258 230 L 278 230 C 278 230 261.858 201.456 258 198 L 234 198 L 209 230 Z" />
          </svg>
        </div>

        <div class="dir-indicator dir-down" title="Сесть">
          <svg viewBox="209 198 69 32" aria-hidden="true">
            <path d="M 209 230 L 229 230 L 246 208 L 258 230 L 278 230 C 278 230 261.858 201.456 258 198 L 234 198 L 209 230 Z" />
          </svg>
        </div>
      </Teleport>
    </div>

    <div class="mono vector-readout">
      Z: {{ stickZ }}
    </div>
  </div>
</template>

<style scoped>
.right-stick-section {
  --stick-size: 250px;
  --knob-size: 200px;
  --mark-w: 34px;
  --mark-h: 16px;
  --mark-inset: 10px;
  display: flex;
  flex-direction: column;
  align-items: center;
  justify-content: center;
  position: relative;
}

.stick-shell {
  position: relative;
  width: var(--stick-size);
  height: var(--stick-size);
  margin: 10px 0;
  display: flex;
  align-items: center;
  justify-content: center;
}

.nipple-zone {
  width: var(--stick-size);
  height: var(--stick-size);
  position: relative;
  background: var(--border-panel);
  border: 2px solid black;
  border-radius: 50%;
}

.nipple-zone :deep(.nipple) {
  opacity: 1 !important;
  z-index: 6 !important;
}

.nipple-zone :deep(.back) {
  background: transparent !important;
  opacity: 1 !important;
}

.nipple-zone :deep(.front) {
  width: var(--knob-size) !important;
  height: var(--knob-size) !important;
  margin-left: calc(var(--knob-size) / -2) !important;
  margin-top: calc(var(--knob-size) / -2) !important;
  opacity: 1 !important;
  background: var(--border-panel) !important;
  border: 1px solid #000000;
}

.dir-indicator {
  position: absolute;
  left: 50%;
  z-index: 3;
  display: flex;
  align-items: center;
  justify-content: center;
  pointer-events: none;
  color: #000000;
}

.dir-indicator svg {
  width: var(--mark-w);
  height: var(--mark-h);
  fill: currentColor;
  display: block;
}

.dir-up {
  top: var(--mark-inset);
  transform: translateX(-50%);
}

.dir-down {
  bottom: var(--mark-inset);
  transform: translateX(-50%) rotate(180deg);
}

.vector-readout {
  font-size: 11px;
  color: var(--text-highlight);
  margin-top: 4px;
}

@media (min-width: 1920px) {
  .right-stick-section {
    --stick-size: 290px;
    --knob-size: 232px;
    --mark-w: 38px;
    --mark-h: 18px;
    --mark-inset: 12px;
  }
}

@media (max-width: 1440px) {
  .right-stick-section {
    --stick-size: 220px;
    --knob-size: 176px;
    --mark-w: 30px;
    --mark-h: 14px;
    --mark-inset: 9px;
  }
}

@media (max-width: 1180px) {
  .right-stick-section {
    --stick-size: 185px;
    --knob-size: 148px;
    --mark-w: 26px;
    --mark-h: 12px;
    --mark-inset: 8px;
  }
}

@media (max-height: 720px) {
  .right-stick-section {
    --stick-size: 176px;
    --knob-size: 140px;
    --mark-w: 24px;
    --mark-h: 11px;
    --mark-inset: 7px;
  }
}

@media (max-width: 920px) {
  .right-stick-section {
    --stick-size: 156px;
    --knob-size: 124px;
    --mark-w: 22px;
    --mark-h: 10px;
    --mark-inset: 6px;
  }
}

@media (max-width: 800px), (max-height: 500px) {
  .right-stick-section {
    --stick-size: 120px;
    --knob-size: 94px;
    --mark-w: 18px;
    --mark-h: 8px;
    --mark-inset: 5px;
  }

  .stick-shell {
    margin: 4px 0;
  }

  .vector-readout {
    font-size: 10px;
    margin-top: 2px;
  }
}

@media (max-width: 600px) {
  .right-stick-section {
    --stick-size: 92px;
    --knob-size: 70px;
    --mark-w: 14px;
    --mark-h: 7px;
    --mark-inset: 4px;
  }

  .stick-shell {
    margin: 2px 0;
  }

  .vector-readout {
    font-size: 9px;
    margin-top: 1px;
  }
}
</style>
