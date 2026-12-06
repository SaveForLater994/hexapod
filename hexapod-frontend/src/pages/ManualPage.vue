<script setup lang="ts">
import { ref, onMounted, onUnmounted } from 'vue'

const currentSlide = ref(0)
const totalSlides = 3

const prevSlide = () => {
  currentSlide.value = (currentSlide.value - 1 + totalSlides) % totalSlides
}

const nextSlide = () => {
  currentSlide.value = (currentSlide.value + 1) % totalSlides
}

const onKeyDown = (e: KeyboardEvent) => {
  if (e.key === 'ArrowLeft') prevSlide()
  if (e.key === 'ArrowRight') nextSlide()
}

onMounted(() => {
  window.addEventListener('keydown', onKeyDown)
})

onUnmounted(() => {
  window.removeEventListener('keydown', onKeyDown)
})
</script>

<template>
  <section class="manual-page">
    <div class="slide-stage">
      <!-- Prev Arrow -->
      <button type="button" class="slide-arrow" aria-label="Предыдущий слайд" @click="prevSlide">
        <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round">
          <polyline points="15 18 9 12 15 6" />
        </svg>
      </button>

      <!-- Slide Canvas -->
      <div class="slide-frame">
        <!-- SLIDE 1: Gamepad Schematic -->
        <svg v-if="currentSlide === 0" viewBox="0 0 820 440" class="manual-svg">
          <!-- Title -->
          <text x="410" y="34" text-anchor="middle" fill="#FFFFFF" font-size="16" font-weight="700" letter-spacing="2">
            СХЕМА УПРАВЛЕНИЯ
          </text>

          <!-- LT / RT -->
          <path d="M165 110 L255 110 L255 134 L155 134 Q155 110 165 110 Z" fill="#171d24" stroke="#00d2ff" stroke-width="1.8" />
          <text x="205" y="126" text-anchor="middle" fill="#00d2ff" font-size="12" font-weight="700" class="mono">LT</text>

          <path d="M565 110 L655 110 Q665 110 665 134 L565 134 Z" fill="#171d24" stroke="#00d2ff" stroke-width="1.8" />
          <text x="615" y="126" text-anchor="middle" fill="#00d2ff" font-size="12" font-weight="700" class="mono">RT</text>

          <!-- Chassis -->
          <rect x="120" y="134" width="580" height="236" rx="38" fill="#11151a" stroke="#222a33" stroke-width="2.5" />

          <!-- Left Joystick -->
          <circle cx="215" cy="252" r="54" fill="#080a0c" stroke="#222a33" stroke-width="2" stroke-dasharray="5 4" />
          <circle cx="215" cy="252" r="24" fill="rgba(0,210,255,0.2)" stroke="#00d2ff" stroke-width="2" />

          <!-- Center Display -->
          <rect x="305" y="162" width="210" height="122" rx="10" fill="#080a0c" stroke="#00d2ff" stroke-width="1.5" />
          <polygon points="410,188 450,208 450,248 410,266 370,248 370,208" fill="none" stroke="#00d2ff" stroke-width="1.5" />

          <!-- Bottom Center Power Button -->
          <circle cx="410" cy="326" r="24" fill="#171d24" stroke="#00e676" stroke-width="3" />
          <path d="M401 318 A12 12 0 1 0 419 318" fill="none" stroke="#00e676" stroke-width="2.2" stroke-linecap="round" />
          <line x1="410" y1="312" x2="410" y2="324" stroke="#00e676" stroke-width="2.2" stroke-linecap="round" />

          <!-- Right Gait Buttons (I, II, III) -->
          <circle cx="566" cy="204" r="18" fill="#171d24" stroke="#00d2ff" stroke-width="2" />
          <text x="566" y="209" text-anchor="middle" fill="#00d2ff" font-size="13" font-weight="700">I</text>

          <circle cx="610" cy="204" r="18" fill="#171d24" stroke="#222a33" stroke-width="2" />
          <text x="610" y="209" text-anchor="middle" fill="#9099a3" font-size="13" font-weight="700">II</text>

          <circle cx="654" cy="204" r="18" fill="#171d24" stroke="#222a33" stroke-width="2" />
          <text x="654" y="209" text-anchor="middle" fill="#9099a3" font-size="13" font-weight="700">III</text>

          <!-- Right Pose & STOP -->
          <rect x="556" y="242" width="48" height="32" rx="8" fill="#080a0c" stroke="#222a33" stroke-width="1.5" />
          <text x="580" y="263" text-anchor="middle" fill="#9099a3" font-size="13">▲</text>
          <rect x="616" y="242" width="48" height="32" rx="8" fill="#080a0c" stroke="#222a33" stroke-width="1.5" />
          <text x="640" y="263" text-anchor="middle" fill="#9099a3" font-size="13">▼</text>

          <rect x="556" y="288" width="108" height="32" rx="8" fill="#b32a00" stroke="#ff3d00" stroke-width="1.5" />
          <text x="610" y="309" text-anchor="middle" fill="#ffffff" font-size="12" font-weight="700" class="mono">STOP</text>

          <!-- Callouts -->
          <line x1="205" y1="110" x2="205" y2="74" stroke="#00d2ff" stroke-width="1.2" stroke-dasharray="3 3" />
          <text x="205" y="66" text-anchor="middle" fill="#ffffff" font-size="12">Поворот влево</text>

          <line x1="615" y1="110" x2="615" y2="74" stroke="#00d2ff" stroke-width="1.2" stroke-dasharray="3 3" />
          <text x="615" y="66" text-anchor="middle" fill="#ffffff" font-size="12">Поворот вправо</text>

          <line x1="410" y1="162" x2="410" y2="74" stroke="#00d2ff" stroke-width="1.2" stroke-dasharray="3 3" />
          <text x="410" y="66" text-anchor="middle" fill="#ffffff" font-size="12">Цифровой двойник</text>

          <line x1="161" y1="252" x2="88" y2="252" stroke="#00d2ff" stroke-width="1.2" stroke-dasharray="3 3" />
          <text x="82" y="256" text-anchor="end" fill="#ffffff" font-size="12">Движение</text>

          <line x1="410" y1="350" x2="410" y2="404" stroke="#00e676" stroke-width="1.2" stroke-dasharray="3 3" />
          <text x="410" y="422" text-anchor="middle" fill="#00e676" font-size="12">Питание (удержание 0.8с)</text>

          <line x1="672" y1="204" x2="730" y2="204" stroke="#00d2ff" stroke-width="1.2" stroke-dasharray="3 3" />
          <text x="736" y="208" text-anchor="start" fill="#ffffff" font-size="12">Режимы</text>

          <line x1="664" y1="258" x2="730" y2="258" stroke="#9099a3" stroke-width="1.2" stroke-dasharray="3 3" />
          <text x="736" y="262" text-anchor="start" fill="#9099a3" font-size="12">Поза</text>

          <line x1="664" y1="304" x2="730" y2="304" stroke="#ff3d00" stroke-width="1.2" stroke-dasharray="3 3" />
          <text x="736" y="308" text-anchor="start" fill="#ff3d00" font-size="12">Стоп</text>
        </svg>

        <!-- SLIDE 2: Gait Modes (I / II / III) -->
        <svg v-else-if="currentSlide === 1" viewBox="0 0 820 440" class="manual-svg">
          <text x="410" y="34" text-anchor="middle" fill="#FFFFFF" font-size="16" font-weight="700" letter-spacing="2">
            РЕЖИМЫ ХОДЬБЫ
          </text>

          <!-- Mode I: Tripod -->
          <g transform="translate(65, 86)">
            <rect width="210" height="296" rx="14" fill="#0d1116" stroke="#222a33" stroke-width="1.8" />
            <circle cx="105" cy="44" r="22" fill="rgba(0,210,255,0.14)" stroke="#00d2ff" stroke-width="2" />
            <text x="105" y="51" text-anchor="middle" fill="#00d2ff" font-size="18" font-weight="700">I</text>
            <text x="105" y="92" text-anchor="middle" fill="#ffffff" font-size="14" font-weight="600">TRIPOD</text>
            <!-- Hexapod -->
            <polygon points="85,130 125,130 137,165 125,200 85,200 73,165" fill="#11151a" stroke="#222a33" stroke-width="2" />
            <line x1="85" y1="136" x2="45" y2="118" stroke="#00e676" stroke-width="3.5" stroke-linecap="round" />
            <line x1="73" y1="165" x2="36" y2="165" stroke="#00d2ff" stroke-width="3.5" stroke-linecap="round" />
            <line x1="85" y1="194" x2="45" y2="212" stroke="#00e676" stroke-width="3.5" stroke-linecap="round" />
            <line x1="125" y1="136" x2="165" y2="118" stroke="#00d2ff" stroke-width="3.5" stroke-linecap="round" />
            <line x1="137" y1="165" x2="174" y2="165" stroke="#00e676" stroke-width="3.5" stroke-linecap="round" />
            <line x1="125" y1="194" x2="165" y2="212" stroke="#00d2ff" stroke-width="3.5" stroke-linecap="round" />
            <text x="105" y="264" text-anchor="middle" fill="#9099a3" font-size="12">3 + 3 · Быстрый</text>
          </g>

          <!-- Mode II: Wave -->
          <g transform="translate(305, 86)">
            <rect width="210" height="296" rx="14" fill="#0d1116" stroke="#222a33" stroke-width="1.8" />
            <circle cx="105" cy="44" r="22" fill="rgba(0,210,255,0.14)" stroke="#00d2ff" stroke-width="2" />
            <text x="105" y="51" text-anchor="middle" fill="#00d2ff" font-size="18" font-weight="700">II</text>
            <text x="105" y="92" text-anchor="middle" fill="#ffffff" font-size="14" font-weight="600">WAVE</text>
            <polygon points="85,130 125,130 137,165 125,200 85,200 73,165" fill="#11151a" stroke="#222a33" stroke-width="2" />
            <line x1="85" y1="136" x2="45" y2="118" stroke="#00e676" stroke-width="3.5" stroke-linecap="round" />
            <line x1="73" y1="165" x2="36" y2="165" stroke="#222a33" stroke-width="3.5" stroke-linecap="round" />
            <line x1="85" y1="194" x2="45" y2="212" stroke="#222a33" stroke-width="3.5" stroke-linecap="round" />
            <line x1="125" y1="136" x2="165" y2="118" stroke="#222a33" stroke-width="3.5" stroke-linecap="round" />
            <line x1="137" y1="165" x2="174" y2="165" stroke="#222a33" stroke-width="3.5" stroke-linecap="round" />
            <line x1="125" y1="194" x2="165" y2="212" stroke="#222a33" stroke-width="3.5" stroke-linecap="round" />
            <text x="105" y="264" text-anchor="middle" fill="#9099a3" font-size="12">1 + 5 · Устойчивый</text>
          </g>

          <!-- Mode III: Ripple -->
          <g transform="translate(545, 86)">
            <rect width="210" height="296" rx="14" fill="#0d1116" stroke="#222a33" stroke-width="1.8" />
            <circle cx="105" cy="44" r="22" fill="rgba(0,210,255,0.14)" stroke="#00d2ff" stroke-width="2" />
            <text x="105" y="51" text-anchor="middle" fill="#00d2ff" font-size="18" font-weight="700">III</text>
            <text x="105" y="92" text-anchor="middle" fill="#ffffff" font-size="14" font-weight="600">RIPPLE</text>
            <polygon points="85,130 125,130 137,165 125,200 85,200 73,165" fill="#11151a" stroke="#222a33" stroke-width="2" />
            <line x1="85" y1="136" x2="45" y2="118" stroke="#00e676" stroke-width="3.5" stroke-linecap="round" />
            <line x1="73" y1="165" x2="36" y2="165" stroke="#222a33" stroke-width="3.5" stroke-linecap="round" />
            <line x1="85" y1="194" x2="45" y2="212" stroke="#00d2ff" stroke-width="3.5" stroke-linecap="round" />
            <line x1="125" y1="136" x2="165" y2="118" stroke="#222a33" stroke-width="3.5" stroke-linecap="round" />
            <line x1="137" y1="165" x2="174" y2="165" stroke="#00e676" stroke-width="3.5" stroke-linecap="round" />
            <line x1="125" y1="194" x2="165" y2="212" stroke="#00d2ff" stroke-width="3.5" stroke-linecap="round" />
            <text x="105" y="264" text-anchor="middle" fill="#9099a3" font-size="12">2 + 4 · Плавный</text>
          </g>
        </svg>

        <!-- SLIDE 3: Diagnostics & Safety -->
        <svg v-else viewBox="0 0 820 440" class="manual-svg">
          <text x="410" y="34" text-anchor="middle" fill="#FFFFFF" font-size="16" font-weight="700" letter-spacing="2">
            ИНДИКАЦИЯ И БЕЗОПАСНОСТЬ
          </text>

          <!-- Left block: 6 Leg LEDs -->
          <g transform="translate(80, 96)">
            <rect width="300" height="276" rx="14" fill="#0d1116" stroke="#222a33" stroke-width="1.8" />
            <text x="150" y="38" text-anchor="middle" fill="#ffffff" font-size="14" font-weight="600">СТАТУС 6 НОГ</text>

            <circle cx="80" cy="108" r="11" fill="#00e676" />
            <text x="110" y="113" fill="#ffffff" font-size="13">Нога исправна</text>

            <circle cx="80" cy="162" r="11" fill="#ff3d00" />
            <text x="110" y="167" fill="#ffffff" font-size="13">Отказ / перегрев</text>

            <rect x="44" y="206" width="212" height="40" rx="8" fill="#11151a" stroke="#222a33" />
            <text x="150" y="231" text-anchor="middle" fill="#00d2ff" font-size="12">
              Боковая панель → детали по ногам
            </text>
          </g>

          <!-- Right block: Battery & E-STOP -->
          <g transform="translate(440, 96)">
            <rect width="300" height="276" rx="14" fill="#0d1116" stroke="#222a33" stroke-width="1.8" />
            <text x="150" y="38" text-anchor="middle" fill="#ffffff" font-size="14" font-weight="600">ПИТАНИЕ (2S LiPo)</text>

            <rect x="52" y="88" width="24" height="14" rx="3" fill="#00e676" />
            <text x="92" y="100" fill="#ffffff" font-size="13" class="mono">≥ 7.2V · Норма</text>

            <rect x="52" y="132" width="24" height="14" rx="3" fill="#ffb300" />
            <text x="92" y="144" fill="#ffffff" font-size="13" class="mono">6.6–7.1V · Низкий</text>

            <rect x="52" y="176" width="24" height="14" rx="3" fill="#ff3d00" />
            <text x="92" y="188" fill="#ffffff" font-size="13" class="mono">&lt; 6.6V · Критично</text>

            <rect x="52" y="218" width="196" height="34" rx="8" fill="#b32a00" stroke="#ff3d00" />
            <text x="150" y="240" text-anchor="middle" fill="#ffffff" font-size="12" font-weight="700" class="mono">
              STOP — отключение PWM
            </text>
          </g>
        </svg>
      </div>

      <!-- Next Arrow -->
      <button type="button" class="slide-arrow" aria-label="Следующий слайд" @click="nextSlide">
        <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round">
          <polyline points="9 18 15 12 9 6" />
        </svg>
      </button>
    </div>

    <!-- Dots Navigation -->
    <div class="slide-dots">
      <button
        v-for="idx in totalSlides"
        :key="idx"
        type="button"
        class="dot-btn"
        :class="{ active: currentSlide === idx - 1 }"
        :aria-label="`Слайд ${idx}`"
        @click="currentSlide = idx - 1"
      />
    </div>
  </section>
</template>

<style scoped>
.manual-page {
  width: 100%;
  height: 100%;
  display: flex;
  flex-direction: column;
  align-items: center;
  justify-content: center;
  gap: 18px;
  padding: 12px;
}

.slide-stage {
  width: 100%;
  max-width: 1020px;
  flex: 1;
  min-height: 0;
  display: flex;
  align-items: center;
  justify-content: center;
  gap: 16px;
}

.slide-frame {
  flex: 1;
  height: 100%;
  max-height: 540px;
  background-color: var(--bg-panel);
  border: 1px solid var(--border-panel);
  border-radius: 14px;
  display: flex;
  align-items: center;
  justify-content: center;
  padding: 20px;
  overflow: hidden;
}

.manual-svg {
  width: 100%;
  height: 100%;
  max-width: 820px;
  max-height: 460px;
}

.slide-arrow {
  width: 44px;
  height: 44px;
  border-radius: 50%;
  background: var(--bg-panel);
  border: 1px solid var(--border-panel);
  color: var(--text-primary);
  display: flex;
  align-items: center;
  justify-content: center;
  cursor: pointer;
  flex-shrink: 0;
  transition: border-color 0.18s, color 0.18s, background-color 0.18s;
}

.slide-arrow svg {
  width: 22px;
  height: 22px;
}

.slide-arrow:hover {
  border-color: var(--accent-cyan);
  color: var(--accent-cyan);
  background: rgba(0, 210, 255, 0.08);
}

.slide-dots {
  display: flex;
  align-items: center;
  gap: 10px;
}

.dot-btn {
  width: 10px;
  height: 10px;
  border-radius: 50%;
  border: none;
  background: var(--border-panel);
  cursor: pointer;
  transition: all 0.2s ease;
}

.dot-btn.active {
  width: 28px;
  border-radius: 999px;
  background: var(--accent-cyan);
}
</style>
