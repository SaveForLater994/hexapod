<script setup lang="ts">
import Joystick from '../components/Joystick.vue'
import DigitalTwin from '../components/DigitalTwin.vue'
import RightStick, { type PoseMode } from '../components/RightStick.vue'

export type GaitMode = 'TRIPOD' | 'WAVE' | 'RIPPLE'
export type { PoseMode }

defineProps<{
  powerOn: boolean
  isHoldingPower: boolean
  holdProgress: number
  activeGait: GaitMode
  currentPose: PoseMode
  eStopTriggered: boolean
  joystickPos?: { x: number; y: number }
  rightStickZ?: number
  yaw?: number
}>()

const emit = defineEmits<{
  (e: 'power-start'): void
  (e: 'power-end'): void
  (e: 'update:activeGait', gait: GaitMode): void
  (e: 'update:currentPose', pose: PoseMode): void
  (e: 'estop'): void
  (e: 'joystick-move', pos: { x: number; y: number }): void
  (e: 'right-stick-move', z: number): void
  (e: 'yaw-change', yaw: number): void
  (e: 'log', text: string, level?: 'INFO' | 'WARN' | 'ALERT' | 'ERROR'): void
}>()

const selectGait = (gait: GaitMode) => {
  emit('update:activeGait', gait)
  emit('log', `Gait -> ${gait}`, 'INFO')
}

const selectPose = (pose: PoseMode) => {
  emit('update:currentPose', pose)
  emit('log', `Pose -> ${pose}`, 'INFO')
}
</script>

<template>
  <section class="gamepad-page">
    <div class="gamepad-wrapper">
      <!-- Shoulder Triggers (LT / RT) -->
      <div class="triggers-row">
        <button
          type="button"
          class="trigger-btn trigger-lt"
          :class="{ pressed: yaw === -1 }"
          title="Поворот влево (LT)"
          @mousedown="$emit('yaw-change', -1)"
          @mouseup="$emit('yaw-change', 0)"
          @mouseleave="$emit('yaw-change', 0)"
          @touchstart.prevent="$emit('yaw-change', -1)"
          @touchend.prevent="$emit('yaw-change', 0)"
          @click="$emit('log', 'Yaw Left (LT)', 'INFO')"
        >
          <svg class="trigger-icon" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round">
            <path d="M9 14L4 9l5-5" />
            <path d="M20 20v-7a4 4 0 0 0-4-4H4" />
          </svg>
          <span class="mono trigger-label">LT</span>
        </button>

        <button
          type="button"
          class="trigger-btn trigger-rt"
          :class="{ pressed: yaw === 1 }"
          title="Поворот вправо (RT)"
          @mousedown="$emit('yaw-change', 1)"
          @mouseup="$emit('yaw-change', 0)"
          @mouseleave="$emit('yaw-change', 0)"
          @touchstart.prevent="$emit('yaw-change', 1)"
          @touchend.prevent="$emit('yaw-change', 0)"
          @click="$emit('log', 'Yaw Right (RT)', 'INFO')"
        >
          <span class="mono trigger-label">RT</span>
          <svg class="trigger-icon" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round">
            <path d="M15 14l5-5-5-5" />
            <path d="M4 20v-7a4 4 0 0 1 4-4h12" />
          </svg>
        </button>
      </div>

      <!-- Main Gamepad Chassis (2 rows x 3 cols: left & right sticks share bottom row) -->
      <div class="gamepad-chassis">
        <!-- Row 1, Col 2: Digital Twin Display -->
        <div class="display-bezel">
          <DigitalTwin :power-on="powerOn" />
        </div>

        <!-- Row 1, Col 3: Diamond Face Buttons (Top I, Right II, Bottom III, Left STOP) -->
        <div class="diamond-zone">
          <div class="diamond-pad">
            <button
              type="button"
              class="face-btn pos-top"
              :class="{ active: activeGait === 'TRIPOD' }"
              title="Tripod (I)"
              @click="selectGait('TRIPOD')"
            >
              I
            </button>

            <button
              type="button"
              class="face-btn face-stop pos-left mono"
              :class="{ 'estop-active': eStopTriggered }"
              title="Аварийная остановка"
              @click="$emit('estop')"
            >
              STOP
            </button>

            <button
              type="button"
              class="face-btn pos-right"
              :class="{ active: activeGait === 'WAVE' }"
              title="Wave (II)"
              @click="selectGait('WAVE')"
            >
              II
            </button>

            <button
              type="button"
              class="face-btn pos-bottom"
              :class="{ active: activeGait === 'RIPPLE' }"
              title="Ripple (III)"
              @click="selectGait('RIPPLE')"
            >
              III
            </button>
          </div>
        </div>

        <!-- Row 2, Col 1: Left Joystick (aligned horizontally with Right Stick) -->
        <div class="left-stick-slot">
          <Joystick :external-pos="joystickPos" @move="(pos) => $emit('joystick-move', pos)" />
        </div>

        <!-- Row 2, Col 2: Bottom-Center Power Button -->
        <div class="power-dock">
          <button
            type="button"
            class="power-btn-wrapper"
            :title="powerOn ? 'Питание ВКЛ (удерживайте)' : 'Питание ВЫКЛ (удерживайте)'"
            @mousedown="$emit('power-start')"
            @mouseup="$emit('power-end')"
            @mouseleave="$emit('power-end')"
            @touchstart.prevent="$emit('power-start')"
            @touchend.prevent="$emit('power-end')"
          >
            <div
              class="power-ring"
              :class="{ 'power-on': powerOn, holding: isHoldingPower }"
              :style="isHoldingPower ? { '--progress': holdProgress + '%' } : {}"
            >
              <div class="power-disc" :class="{ 'disc-on': powerOn }">
                <svg
                  class="power-icon"
                  :class="{ 'icon-on': powerOn }"
                  viewBox="0 0 24 24"
                  fill="none"
                  stroke="currentColor"
                  stroke-width="2.5"
                >
                  <path stroke-linecap="round" d="M18.36 6.64a9 9 0 1 1-12.73 0" />
                  <line stroke-linecap="round" x1="12" y1="2" x2="12" y2="12" />
                </svg>
              </div>
            </div>
          </button>
        </div>

        <!-- Row 2, Col 3: Right Stick (aligned horizontally with Left Joystick) -->
        <div class="right-stick-slot">
          <RightStick
            :current-pose="currentPose"
            :external-z="rightStickZ"
            @select="selectPose"
            @move="(z) => $emit('right-stick-move', z)"
          />
        </div>
      </div>
    </div>
  </section>
</template>

<style scoped>
.gamepad-page {
  --face-btn: 66px;
  --power-ring: 96px;
  --power-disc: 76px;
  --power-icon: 34px;
  --grip-col: 300px;
  --trigger-w: 250px;
  --trigger-h: 62px;

  width: 100%;
  height: 100%;
  display: flex;
  align-items: center;
  justify-content: center;
  padding: 16px 24px;
}

.gamepad-wrapper {
  width: 100%;
  max-width: 1640px;
  height: 100%;
  max-height: 860px;
  display: flex;
  flex-direction: column;
}

/* Top Shoulder Triggers (LT / RT) */
.triggers-row {
  display: flex;
  justify-content: space-between;
  padding: 0 72px;
  margin-bottom: -2px;
  z-index: 2;
}

.trigger-btn {
  width: var(--trigger-w);
  height: var(--trigger-h);
  background: #161c24;
  border: 1px solid var(--border-panel);
  border-bottom: none;
  color: var(--text-primary);
  display: flex;
  align-items: center;
  justify-content: center;
  gap: 10px;
  cursor: pointer;
  transition: all 0.15s ease;
}

.trigger-lt {
  border-radius: 22px 10px 0 0;
}

.trigger-rt {
  border-radius: 10px 22px 0 0;
}

.trigger-btn:hover {
  border-color: var(--accent-cyan);
  color: var(--accent-cyan);
}

.trigger-btn:active,
.trigger-btn.pressed {
  transform: translateY(2px);
  background: var(--accent-cyan);
  border-color: var(--accent-cyan);
  color: #090c10;
}

.trigger-icon {
  width: 20px;
  height: 20px;
}

.trigger-label {
  font-size: 15px;
  font-weight: 700;
  letter-spacing: 1.5px;
}

/* Main Gamepad Body: 2 rows x 3 cols so left & right sticks are always on the exact same level */
.gamepad-chassis {
  flex: 1;
  min-height: 0;
  background: #11161c;
  border: 1px solid var(--border-panel);
  border-radius: 54px 54px 76px 76px;
  box-shadow:
    0 24px 60px rgba(0, 0, 0, 0.7),
    inset 0 1px 0 rgba(255, 255, 255, 0.05);
  display: grid;
  grid-template-columns: var(--grip-col) 1fr var(--grip-col);
  grid-template-rows: 1fr auto;
  column-gap: 24px;
  row-gap: 18px;
  padding: 28px 40px 24px;
  position: relative;
  overflow: hidden;
}

/* Row 1, Col 2: Digital Twin Display */
.display-bezel {
  grid-column: 2;
  grid-row: 1;
  width: 100%;
  height: 100%;
  min-width: 0;
  min-height: 0;
  padding: 10px;
  background: #090c10;
  border: 1px solid var(--border-panel);
  border-radius: 18px;
  box-shadow: inset 0 2px 10px rgba(0, 0, 0, 0.8);
}

/* Row 1, Col 3: Diamond Face Buttons */
.diamond-zone {
  grid-column: 3;
  grid-row: 1;
  display: flex;
  align-items: center;
  justify-content: center;
}

.diamond-pad {
  display: grid;
  grid-template-columns: repeat(3, var(--face-btn));
  grid-template-rows: repeat(3, var(--face-btn));
  gap: 6px;
  place-items: center;
}

.pos-top {
  grid-column: 2;
  grid-row: 1;
}

.pos-left {
  grid-column: 1;
  grid-row: 2;
}

.pos-right {
  grid-column: 3;
  grid-row: 2;
}

.pos-bottom {
  grid-column: 2;
  grid-row: 3;
}

.face-btn {
  width: var(--face-btn);
  height: var(--face-btn);
  border-radius: 50%;
  background: #161c24;
  border: 2px solid var(--border-panel);
  color: var(--text-primary);
  font-family: Georgia, 'Times New Roman', serif;
  font-size: 20px;
  font-weight: 700;
  letter-spacing: 1px;
  cursor: pointer;
  display: flex;
  align-items: center;
  justify-content: center;
  transition: all 0.16s ease;
}

.face-btn:hover {
  border-color: var(--accent-cyan);
  color: var(--text-highlight);
}

.face-btn:active {
  transform: scale(0.94);
}

.face-btn.active {
  border-color: var(--accent-cyan);
  background: var(--accent-cyan);
  color: #090c10;
}

.face-stop {
  font-family: 'JetBrains Mono', 'Roboto Mono', monospace;
  font-size: 13px;
  font-weight: 800;
  letter-spacing: 1px;
  background: #d93000;
  border-color: #ff5722;
  color: #ffffff;
}

.face-stop:hover {
  border-color: #ff7043;
  background: #ff3d00;
  color: #ffffff;
}

.face-stop.estop-active {
  background: #ffffff;
  color: #ff3d00;
  border-color: #ff3d00;
}

/* Row 2: Left Joystick, Center Power, Right Stick (same baseline!) */
.left-stick-slot {
  grid-column: 1;
  grid-row: 2;
  display: flex;
  align-items: center;
  justify-content: center;
}

.power-dock {
  grid-column: 2;
  grid-row: 2;
  display: flex;
  align-items: center;
  justify-content: center;
}

.right-stick-slot {
  grid-column: 3;
  grid-row: 2;
  display: flex;
  align-items: center;
  justify-content: center;
}

.power-btn-wrapper {
  background: transparent;
  border: none;
  cursor: pointer;
  padding: 4px;
}

.power-btn-wrapper:active .power-ring {
  transform: scale(0.95);
}

.power-ring {
  width: var(--power-ring);
  height: var(--power-ring);
  border-radius: 50%;
  border: 4px solid var(--border-panel);
  display: flex;
  align-items: center;
  justify-content: center;
  transition: all 0.25s ease;
  box-shadow: 0 0 16px rgba(0, 0, 0, 0.6);
  position: relative;
}

.power-ring.power-on {
  border-color: var(--accent-green);
  box-shadow: 0 0 22px rgba(0, 230, 118, 0.35);
}

.power-ring.holding {
  border-color: var(--accent-amber);
  background: conic-gradient(var(--accent-green) var(--progress, 0%), transparent 0%);
}

.power-disc {
  width: var(--power-disc);
  height: var(--power-disc);
  border-radius: 50%;
  background-color: #1a202c;
  display: flex;
  align-items: center;
  justify-content: center;
  transition: all 0.25s ease;
}

.power-disc.disc-on {
  background-color: #ffffff;
}

.power-icon {
  width: var(--power-icon);
  height: var(--power-icon);
  color: var(--text-primary);
}

.power-icon.icon-on {
  color: #082556;
}

/* Breakpoints: Large / Ultrawide (>= 1920px) */
@media (min-width: 1920px) {
  .gamepad-page {
    --face-btn: 82px;
    --power-ring: 112px;
    --power-disc: 88px;
    --power-icon: 40px;
    --grip-col: 370px;
    --trigger-w: 290px;
    --trigger-h: 68px;
  }

  .gamepad-wrapper {
    max-width: 1840px;
    max-height: 980px;
  }

  .face-btn {
    font-size: 24px;
  }

  .face-stop {
    font-size: 15px;
  }
}

/* Breakpoints: Medium desktop (<= 1440px) */
@media (max-width: 1440px) {
  .gamepad-page {
    --face-btn: 60px;
    --power-ring: 88px;
    --power-disc: 70px;
    --power-icon: 32px;
    --grip-col: 265px;
    --trigger-w: 220px;
    --trigger-h: 56px;
  }

  .gamepad-chassis {
    padding: 24px 28px 20px;
    column-gap: 18px;
  }
}

/* Breakpoints: Laptop (<= 1180px) */
@media (max-width: 1180px) {
  .gamepad-page {
    --face-btn: 52px;
    --power-ring: 78px;
    --power-disc: 62px;
    --power-icon: 28px;
    --grip-col: 220px;
    --trigger-w: 190px;
    --trigger-h: 52px;
    padding: 10px 14px;
  }

  .triggers-row {
    padding: 0 42px;
  }

  .gamepad-chassis {
    border-radius: 38px 38px 54px 54px;
    padding: 18px 20px 16px;
    column-gap: 14px;
    row-gap: 12px;
  }

  .face-btn {
    font-size: 16px;
  }

  .face-stop {
    font-size: 11px;
  }
}

/* Short viewport height */
@media (max-height: 720px) {
  .gamepad-page {
    --face-btn: 48px;
    --power-ring: 72px;
    --power-disc: 56px;
    --power-icon: 26px;
    --trigger-h: 46px;
    padding: 8px 14px;
  }

  .gamepad-chassis {
    padding: 14px 24px 12px;
    row-gap: 10px;
  }
}

/* Breakpoints: Tablet / Narrow (<= 920px) */
@media (max-width: 920px) {
  .gamepad-page {
    --face-btn: 46px;
    --power-ring: 68px;
    --power-disc: 54px;
    --power-icon: 24px;
    --grip-col: 190px;
    --trigger-w: 165px;
    --trigger-h: 48px;
  }

  .triggers-row {
    padding: 0 24px;
  }

  .gamepad-chassis {
    border-radius: 28px 28px 40px 40px;
    padding: 14px;
    column-gap: 10px;
  }

  .diamond-pad {
    gap: 4px;
  }
}

/* Breakpoints: Smartphone landscape (<= 800px) */
@media (max-width: 800px), (max-height: 500px) {
  .gamepad-page {
    --face-btn: 38px;
    --power-ring: 56px;
    --power-disc: 44px;
    --power-icon: 20px;
    --grip-col: 145px;
    --trigger-w: 150px;
    --trigger-h: 44px;
    padding: 4px 8px;
  }

  .triggers-row {
    padding: 0 16px;
  }

  .trigger-btn {
    gap: 8px;
  }

  .trigger-icon {
    width: 18px;
    height: 18px;
  }

  .trigger-label {
    font-size: 14px;
    letter-spacing: 1px;
  }

  .gamepad-chassis {
    border-radius: 20px 20px 28px 28px;
    padding: 10px;
    column-gap: 8px;
    row-gap: 6px;
  }

  .display-bezel {
    padding: 6px;
    border-radius: 12px;
  }

  .face-btn {
    font-size: 13px;
  }

  .face-stop {
    font-size: 9px;
    letter-spacing: 0.5px;
  }

  .power-ring {
    border-width: 3px;
  }
}

/* Breakpoints: Compact smartphone (<= 600px) */
@media (max-width: 600px) {
  .gamepad-page {
    --face-btn: 30px;
    --power-ring: 46px;
    --power-disc: 36px;
    --power-icon: 16px;
    --grip-col: 112px;
    --trigger-w: 130px;
    --trigger-h: 42px;
    padding: 2px 4px;
  }

  .triggers-row {
    padding: 0 10px;
  }

  .trigger-btn {
    gap: 6px;
  }

  .trigger-lt {
    border-radius: 14px 8px 0 0;
  }

  .trigger-rt {
    border-radius: 8px 14px 0 0;
  }

  .trigger-icon {
    width: 16px;
    height: 16px;
  }

  .trigger-label {
    font-size: 13px;
    letter-spacing: 0.8px;
  }

  .gamepad-chassis {
    border-radius: 14px 14px 20px 20px;
    padding: 6px;
    column-gap: 6px;
    row-gap: 4px;
  }

  .display-bezel {
    padding: 4px;
    border-radius: 8px;
  }

  .diamond-pad {
    gap: 3px;
  }

  .face-btn {
    font-size: 11px;
    border-width: 1.5px;
  }

  .face-stop {
    font-size: 8px;
    letter-spacing: 0.3px;
  }

  .power-btn-wrapper {
    padding: 2px;
  }
}

/* Breakpoints: Ultra-narrow screens (~300px height in landscape or <= 480px width)
   Hide display and diamond pad; show only sticks, power button, and larger LT/RT triggers */
@media (max-height: 400px), (max-width: 480px) {
  .gamepad-page {
    --power-ring: 64px;
    --power-disc: 50px;
    --power-icon: 24px;
    --trigger-w: 42%;
    --trigger-h: 46px;
    padding: 4px 6px;
  }

  .triggers-row {
    padding: 0 12px;
  }

  .trigger-btn {
    min-width: 120px;
    gap: 8px;
  }

  .trigger-icon {
    width: 20px;
    height: 20px;
  }

  .trigger-label {
    font-size: 15px;
    letter-spacing: 1.2px;
  }

  .display-bezel,
  .diamond-zone {
    display: none;
  }

  .gamepad-chassis {
    grid-template-columns: 1fr auto 1fr;
    grid-template-rows: 1fr;
    align-items: center;
    padding: 8px 12px;
    column-gap: 8px;
    row-gap: 0;
  }

  .left-stick-slot {
    grid-column: 1;
    grid-row: 1;
  }

  .power-dock {
    grid-column: 2;
    grid-row: 1;
  }

  .right-stick-slot {
    grid-column: 3;
    grid-row: 1;
  }
}

</style>
