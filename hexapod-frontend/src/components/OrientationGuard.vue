<script setup lang="ts">
import { ref, computed, onMounted, onUnmounted } from 'vue'

const width = ref(0)
const height = ref(0)

const updateDimensions = () => {
  width.value = window.innerWidth
  height.value = window.innerHeight
}

const isPortrait = computed(() => width.value > 0 && height.value > 0 && width.value < height.value)

onMounted(() => {
  updateDimensions()
  window.addEventListener('resize', updateDimensions)
  window.addEventListener('orientationchange', updateDimensions)
})

onUnmounted(() => {
  window.removeEventListener('resize', updateDimensions)
  window.removeEventListener('orientationchange', updateDimensions)
})
</script>

<template>
  <div v-if="isPortrait" class="orientation-overlay" role="alert" aria-live="polite">
    <div class="orientation-card">
      <svg
        class="rotate-icon"
        viewBox="0 0 48 48"
        fill="none"
        stroke="currentColor"
        stroke-width="2.2"
        stroke-linecap="round"
        stroke-linejoin="round"
        aria-hidden="true"
      >
        <rect x="14" y="6" width="20" height="34" rx="3" />
        <line x1="21" y1="35" x2="27" y2="35" />
        <path d="M6 22a18 18 0 0 1 6-13" />
        <polyline points="6 16 6 22 12 22" />
        <path d="M42 26a18 18 0 0 1-6 13" />
        <polyline points="42 32 42 26 36 26" />
      </svg>

      <h2 class="orientation-title">Поверните устройство</h2>
      <p class="orientation-text">
        Для работы с пультом управления требуется альбомная ориентация экрана.
      </p>
      <div class="mono orientation-size">
        {{ width }} × {{ height }} px
      </div>
    </div>
  </div>
</template>

<style scoped>
.orientation-overlay {
  position: fixed;
  inset: 0;
  z-index: 9999;
  background-color: var(--bg-html);
  display: flex;
  align-items: center;
  justify-content: center;
  padding: 24px;
}

.orientation-card {
  max-width: 340px;
  width: 100%;
  background-color: var(--bg-panel);
  border: 1px solid var(--border-panel);
  border-radius: 12px;
  padding: 32px 24px;
  display: flex;
  flex-direction: column;
  align-items: center;
  text-align: center;
  gap: 14px;
}

.rotate-icon {
  width: 56px;
  height: 56px;
  color: var(--accent-cyan);
  animation: tilt-hint 2.2s ease-in-out infinite;
}

.orientation-title {
  margin: 0;
  font-size: 18px;
  font-weight: 700;
  color: var(--text-highlight);
}

.orientation-text {
  margin: 0;
  font-size: 14px;
  line-height: 1.5;
  color: var(--text-primary);
}

.orientation-size {
  margin-top: 4px;
  padding: 6px 12px;
  border-radius: 6px;
  background-color: var(--bg-html);
  border: 1px solid var(--border-panel);
  font-size: 12px;
  color: var(--accent-cyan);
}

@keyframes tilt-hint {
  0%,
  100% {
    transform: rotate(0deg);
  }
  45%,
  65% {
    transform: rotate(-90deg);
  }
}
</style>
