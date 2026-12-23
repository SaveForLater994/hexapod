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

defineExpose({ prevSlide, nextSlide })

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
        <!-- SLIDE 1: Gamepad Schematic (matches current flat GamepadPage layout) -->
        <svg v-if="currentSlide === 0" viewBox="0 0 820 440" class="manual-svg">
          <defs>
            <path
              id="manual-stick-mark"
              d="M -9 4 L -3.5 4 L 1 -3 L 4.5 4 L 10 4 C 10 4 5.5 -5 4.5 -6 L -2.5 -6 L -9 4 Z"
            />
          </defs>

          <!-- Title -->
          <text x="410" y="30" text-anchor="middle" fill="#FFFFFF" font-size="16" font-weight="700" letter-spacing="2">
            СХЕМА УПРАВЛЕНИЯ
          </text>

          <!-- LT / RT (flat shoulder triggers) -->
          <path d="M165 104 L265 104 L265 128 L155 128 Q155 104 165 104 Z" fill="#161c24" stroke="#222a33" stroke-width="1.8" />
          <text x="210" y="121" text-anchor="middle" fill="#9099a3" font-size="12" font-weight="700" class="mono">LT</text>

          <path d="M555 104 L655 104 Q665 104 665 128 L555 128 Z" fill="#161c24" stroke="#222a33" stroke-width="1.8" />
          <text x="610" y="121" text-anchor="middle" fill="#9099a3" font-size="12" font-weight="700" class="mono">RT</text>

          <!-- Flat Gamepad Chassis -->
          <rect x="120" y="128" width="580" height="252" rx="40" fill="#11161c" stroke="#222a33" stroke-width="2" />

          <!-- Row 1, Col 2: Center Display -->
          <rect x="305" y="150" width="210" height="118" rx="12" fill="#090d12" stroke="#222a33" stroke-width="1.8" />
          <polygon points="410,174 446,192 446,226 410,244 374,226 374,192" fill="none" stroke="#00d2ff" stroke-width="1.6" />

          <!-- Row 1, Col 3: Right Diamond Face Buttons (flat: active I cyan, STOP red) -->
          <circle cx="600" cy="174" r="17" fill="#00d2ff" stroke="#00d2ff" stroke-width="2" />
          <text x="600" y="179" text-anchor="middle" fill="#090c10" font-size="13" font-weight="700">I</text>

          <circle cx="560" cy="212" r="17" fill="#d93000" stroke="#ff5722" stroke-width="2" />
          <text x="560" y="216" text-anchor="middle" fill="#ffffff" font-size="8.5" font-weight="800" class="mono">STOP</text>

          <circle cx="640" cy="212" r="17" fill="#161c24" stroke="#222a33" stroke-width="2" />
          <text x="640" y="217" text-anchor="middle" fill="#9099a3" font-size="13" font-weight="700">II</text>

          <circle cx="600" cy="250" r="17" fill="#161c24" stroke="#222a33" stroke-width="2" />
          <text x="600" y="255" text-anchor="middle" fill="#9099a3" font-size="13" font-weight="700">III</text>

          <!-- Row 2, Col 1: Left Joystick (dark panel base + knob + 4 black SVG marks) -->
          <circle cx="220" cy="316" r="46" fill="#222a33" stroke="#000000" stroke-width="2" />
          <circle cx="220" cy="316" r="36" fill="#222a33" stroke="#000000" stroke-width="1.2" />
          <use href="#manual-stick-mark" x="220" y="290" fill="#000000" />
          <use href="#manual-stick-mark" transform="translate(220 342) rotate(180)" fill="#000000" />
          <use href="#manual-stick-mark" transform="translate(194 316) rotate(-90)" fill="#000000" />
          <use href="#manual-stick-mark" transform="translate(246 316) rotate(90)" fill="#000000" />

          <!-- Row 2, Col 2: Bottom Center Power Button (green ring + white disc + dark icon) -->
          <circle cx="410" cy="322" r="25" fill="#11161c" stroke="#00e676" stroke-width="3" />
          <circle cx="410" cy="322" r="19" fill="#ffffff" />
          <path d="M402 315 A10 10 0 1 0 418 315" fill="none" stroke="#082556" stroke-width="2.2" stroke-linecap="round" />
          <line x1="410" y1="310" x2="410" y2="321" stroke="#082556" stroke-width="2.2" stroke-linecap="round" />

          <!-- Row 2, Col 3: Right Stick (same level, dark panel base + knob + 2 black SVG marks) -->
          <circle cx="600" cy="316" r="46" fill="#222a33" stroke="#000000" stroke-width="2" />
          <circle cx="600" cy="316" r="36" fill="#222a33" stroke="#000000" stroke-width="1.2" />
          <use href="#manual-stick-mark" x="600" y="290" fill="#000000" />
          <use href="#manual-stick-mark" transform="translate(600 342) rotate(180)" fill="#000000" />

          <!-- Callouts -->
          <line x1="210" y1="104" x2="210" y2="70" stroke="#00d2ff" stroke-width="1.2" stroke-dasharray="3 3" />
          <text x="210" y="62" text-anchor="middle" fill="#ffffff" font-size="12">Поворот влево</text>

          <line x1="610" y1="104" x2="610" y2="70" stroke="#00d2ff" stroke-width="1.2" stroke-dasharray="3 3" />
          <text x="610" y="62" text-anchor="middle" fill="#ffffff" font-size="12">Поворот вправо</text>

          <line x1="410" y1="150" x2="410" y2="70" stroke="#00d2ff" stroke-width="1.2" stroke-dasharray="3 3" />
          <text x="410" y="62" text-anchor="middle" fill="#ffffff" font-size="12">Цифровой двойник</text>

          <line x1="174" y1="316" x2="92" y2="316" stroke="#00d2ff" stroke-width="1.2" stroke-dasharray="3 3" />
          <text x="86" y="313" text-anchor="end" fill="#ffffff" font-size="12">Движение</text>
          <text x="86" y="328" text-anchor="end" fill="#9099a3" font-size="11">X / Y</text>

          <line x1="410" y1="347" x2="410" y2="404" stroke="#00e676" stroke-width="1.2" stroke-dasharray="3 3" />
          <text x="410" y="422" text-anchor="middle" fill="#00e676" font-size="12">Питание (удержание 0.8с)</text>

          <line x1="657" y1="212" x2="726" y2="212" stroke="#00d2ff" stroke-width="1.2" stroke-dasharray="3 3" />
          <text x="732" y="208" text-anchor="start" fill="#ffffff" font-size="12">I / II / III</text>
          <text x="732" y="224" text-anchor="start" fill="#ff5722" font-size="11">слева — STOP</text>

          <line x1="646" y1="316" x2="726" y2="316" stroke="#00d2ff" stroke-width="1.2" stroke-dasharray="3 3" />
          <text x="732" y="313" text-anchor="start" fill="#ffffff" font-size="12">Высота / Поза</text>
          <text x="732" y="328" text-anchor="start" fill="#9099a3" font-size="11">Вверх / Вниз</text>
        </svg>

        <!-- SLIDE 2: Gait Modes (I / II / III) -->
        <svg v-else-if="currentSlide === 1" viewBox="0 0 820 440" class="manual-svg">
          <text x="410" y="34" text-anchor="middle" fill="#FFFFFF" font-size="16" font-weight="700" letter-spacing="2">
            РЕЖИМЫ ХОДЬБЫ
          </text>

          <!-- Mode I: Tripod -->
          <g transform="translate(65, 86)">
            <rect width="210" height="296" rx="14" fill="#11161c" stroke="#222a33" stroke-width="1.8" />
            <circle cx="105" cy="44" r="22" fill="#00d2ff" stroke="#00d2ff" stroke-width="2" />
            <text x="105" y="51" text-anchor="middle" fill="#090c10" font-size="18" font-weight="700">I</text>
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
            <rect width="210" height="296" rx="14" fill="#11161c" stroke="#222a33" stroke-width="1.8" />
            <circle cx="105" cy="44" r="22" fill="#161c24" stroke="#00d2ff" stroke-width="2" />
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
            <rect width="210" height="296" rx="14" fill="#11161c" stroke="#222a33" stroke-width="1.8" />
            <circle cx="105" cy="44" r="22" fill="#161c24" stroke="#00d2ff" stroke-width="2" />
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

            <rect x="52" y="218" width="196" height="34" rx="8" fill="#d93000" stroke="#ff5722" />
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
