<script setup lang="ts">
import Joystick from '../components/Joystick.vue'
import DigitalTwin from '../components/DigitalTwin.vue'

export type GaitMode = 'TRIPOD' | 'WAVE' | 'RIPPLE'
export type PoseMode = 'STAND' | 'SIT'

defineProps<{
  powerOn: boolean
  isHoldingPower: boolean
  holdProgress: number
  activeGait: GaitMode
  currentPose: PoseMode
  eStopTriggered: boolean
}>()

const emit = defineEmits<{
  (e: 'power-start'): void
  (e: 'power-end'): void
  (e: 'update:activeGait', gait: GaitMode): void
  (e: 'update:currentPose', pose: PoseMode): void
  (e: 'estop'): void
  (e: 'log', text: string, level?: 'INFO' | 'WARN' | 'ALERT' | 'ERROR'): void
}>()

const gaits: Array<{ id: GaitMode; roman: string; title: string }> = [
  { id: 'TRIPOD', roman: 'I', title: 'Tripod' },
  { id: 'WAVE', roman: 'II', title: 'Wave' },
  { id: 'RIPPLE', roman: 'III', title: 'Ripple' }
]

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
          title="Поворот влево (LT)"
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
          title="Поворот вправо (RT)"
          @click="$emit('log', 'Yaw Right (RT)', 'INFO')"
        >
          <span class="mono trigger-label">RT</span>
          <svg class="trigger-icon" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round">
            <path d="M15 14l5-5-5-5" />
            <path d="M4 20v-7a4 4 0 0 1 4-4h12" />
          </svg>
        </button>
      </div>

      <!-- Main Gamepad Chassis -->
      <div class="gamepad-chassis">
        <!-- Left Grip: Joystick -->
        <div class="grip-zone left-grip">
          <Joystick />
        </div>

        <!-- Center: Digital Twin Screen + Bottom Power Button -->
        <div class="center-zone">
          <div class="display-bezel">
            <DigitalTwin :power-on="powerOn" />
          </div>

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
        </div>

        <!-- Right Grip: Roman Gait Modes + Pose / E-STOP -->
        <div class="grip-zone right-grip">
          <!-- Walking Modes (Roman numerals) above right controls -->
          <div class="gait-cluster">
            <button
              v-for="gait in gaits"
              :key="gait.id"
              type="button"
              class="gait-btn"
              :class="{ active: activeGait === gait.id }"
              :title="gait.title"
              @click="selectGait(gait.id)"
            >
              {{ gait.roman }}
            </button>
          </div>

          <!-- Right Action Pad (Pose + E-STOP) -->
          <div class="right-pad">
            <div class="pose-row">
              <button
                type="button"
                class="pad-btn"
                :class="{ active: currentPose === 'STAND' }"
                title="Встать"
                @click="selectPose('STAND')"
              >
                <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round">
                  <polyline points="18 15 12 9 6 15" />
                </svg>
              </button>
              <button
                type="button"
                class="pad-btn"
                :class="{ active: currentPose === 'SIT' }"
                title="Сесть"
                @click="selectPose('SIT')"
              >
                <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round">
                  <polyline points="6 9 12 15 18 9" />
                </svg>
              </button>
            </div>

            <button
              type="button"
              class="estop-btn mono"
              :class="{ 'estop-active': eStopTriggered }"
              title="Аварийная остановка"
              @click="$emit('estop')"
            >
              STOP
            </button>
          </div>
        </div>
      </div>
    </div>
  </section>
</template>

<style scoped>
.gamepad-page {
  width: 100%;
  height: 100%;
  display: flex;
  align-items: center;
  justify-content: center;
  padding: 12px;
}

.gamepad-wrapper {
  width: 100%;
  max-width: 1060px;
  height: 100%;
  max-height: 600px;
  display: flex;
  flex-direction: column;
}

/* Top Shoulder Triggers (LT / RT) */
.triggers-row {
  display: flex;
  justify-content: space-between;
  padding: 0 56px;
  margin-bottom: -2px;
  z-index: 2;
}

.trigger-btn {
  width: 156px;
  height: 44px;
  background: linear-gradient(180deg, #1d2530 0%, #12171e 100%);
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
  border-radius: 18px 8px 0 0;
}

.trigger-rt {
  border-radius: 8px 18px 0 0;
}

.trigger-btn:hover {
  border-color: var(--accent-cyan);
  color: var(--accent-cyan);
  box-shadow: 0 -4px 16px rgba(0, 210, 255, 0.16);
}

.trigger-btn:active {
  transform: translateY(2px);
  background: rgba(0, 210, 255, 0.14);
}

.trigger-icon {
  width: 18px;
  height: 18px;
}

.trigger-label {
  font-size: 14px;
  font-weight: 700;
  letter-spacing: 1.5px;
}

/* Main Gamepad Body */
.gamepad-chassis {
  flex: 1;
  background: linear-gradient(180deg, #141a21 0%, #0d1116 100%);
  border: 1px solid var(--border-panel);
  border-radius: 44px 44px 64px 64px;
  box-shadow:
    0 24px 60px rgba(0, 0, 0, 0.7),
    inset 0 1px 0 rgba(255, 255, 255, 0.05);
  display: grid;
  grid-template-columns: 260px 1fr 260px;
  gap: 20px;
  padding: 28px 32px 24px;
  position: relative;
  overflow: hidden;
}

.grip-zone {
  display: flex;
  flex-direction: column;
  align-items: center;
  justify-content: center;
}

.left-grip {
  justify-content: center;
}

/* Center Column: Digital Twin Display + Power Button */
.center-zone {
  display: flex;
  flex-direction: column;
  align-items: center;
  justify-content: space-between;
  gap: 18px;
  min-width: 0;
  min-height: 0;
}

.display-bezel {
  width: 100%;
  flex: 1;
  min-height: 0;
  padding: 8px;
  background: #090c10;
  border: 1px solid var(--border-panel);
  border-radius: 16px;
  box-shadow: inset 0 2px 10px rgba(0, 0, 0, 0.8);
}

.power-dock {
  display: flex;
  align-items: center;
  justify-content: center;
  padding-bottom: 4px;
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
  width: 82px;
  height: 82px;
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
  box-shadow: 0 0 20px rgba(0, 230, 118, 0.35);
}

.power-ring.holding {
  border-color: var(--accent-amber);
  background: conic-gradient(var(--accent-green) var(--progress, 0%), transparent 0%);
}

.power-disc {
  width: 64px;
  height: 64px;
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
  width: 30px;
  height: 30px;
  color: var(--text-primary);
}

.power-icon.icon-on {
  color: #082556;
}

/* Right Grip: Roman Gait Modes + Action Pad */
.right-grip {
  justify-content: center;
  gap: 28px;
}

.gait-cluster {
  display: flex;
  align-items: center;
  justify-content: center;
  gap: 12px;
}

.gait-btn {
  width: 56px;
  height: 56px;
  border-radius: 50%;
  background: radial-gradient(circle at 35% 30%, #1f2732 0%, #10151b 100%);
  border: 2px solid var(--border-panel);
  color: var(--text-primary);
  font-family: Georgia, 'Times New Roman', serif;
  font-size: 18px;
  font-weight: 700;
  letter-spacing: 1px;
  cursor: pointer;
  display: flex;
  align-items: center;
  justify-content: center;
  box-shadow: 0 4px 10px rgba(0, 0, 0, 0.5);
  transition: all 0.18s ease;
}

.gait-btn:hover {
  border-color: var(--accent-cyan);
  color: var(--text-highlight);
}

.gait-btn.active {
  border-color: var(--accent-cyan);
  background: radial-gradient(circle at 35% 30%, rgba(0, 210, 255, 0.28) 0%, rgba(0, 210, 255, 0.08) 100%);
  color: var(--accent-cyan);
  box-shadow: 0 0 18px rgba(0, 210, 255, 0.3);
}

.right-pad {
  display: flex;
  flex-direction: column;
  align-items: center;
  gap: 18px;
  width: 100%;
  max-width: 186px;
}

.pose-row {
  display: grid;
  grid-template-columns: 1fr 1fr;
  gap: 12px;
  width: 100%;
}

.pad-btn {
  height: 52px;
  border-radius: 14px;
  background: var(--bg-html);
  border: 1px solid var(--border-panel);
  color: var(--text-primary);
  display: flex;
  align-items: center;
  justify-content: center;
  cursor: pointer;
  transition: all 0.18s ease;
}

.pad-btn svg {
  width: 24px;
  height: 24px;
}

.pad-btn:hover {
  border-color: var(--accent-cyan);
  color: var(--text-highlight);
}

.pad-btn.active {
  border-color: var(--accent-cyan);
  background: rgba(0, 210, 255, 0.12);
  color: var(--accent-cyan);
}

.estop-btn {
  width: 100%;
  height: 52px;
  border-radius: 14px;
  background: linear-gradient(180deg, #ff3d00 0%, #b32a00 100%);
  border: 1px solid #ff5722;
  color: #ffffff;
  font-size: 14px;
  font-weight: 800;
  letter-spacing: 2px;
  cursor: pointer;
  box-shadow: 0 0 18px rgba(255, 61, 0, 0.35);
  transition: all 0.18s ease;
}

.estop-btn:hover {
  filter: brightness(1.12);
  box-shadow: 0 0 24px rgba(255, 61, 0, 0.65);
}

.estop-btn.estop-active {
  background: #ffffff;
  color: #ff3d00;
  animation: pulse-opacity 0.5s infinite;
}

@media (max-width: 900px) {
  .gamepad-chassis {
    grid-template-columns: 200px 1fr 200px;
    padding: 20px;
  }

  .triggers-row {
    padding: 0 28px;
  }
}
</style>
