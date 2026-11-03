<script setup lang="ts">
import { ref, onMounted } from 'vue'
import nipplejs from 'nipplejs'

defineProps<{
  activeGait: 'TRIPOD' | 'WAVE' | 'RIPPLE'
  currentPose: 'STAND' | 'SIT'
  eStopTriggered: boolean
}>()

defineEmits<{
  (e: 'update:activeGait', gait: 'TRIPOD' | 'WAVE' | 'RIPPLE'): void
  (e: 'update:currentPose', pose: 'STAND' | 'SIT'): void
  (e: 'estop'): void
  (e: 'log', text: string, level?: 'INFO' | 'WARN' | 'ALERT' | 'ERROR'): void
}>()

const joystickZone = ref<HTMLDivElement | null>(null)
const joystickPos = ref({ x: 0, y: 0 })

onMounted(() => {
  setTimeout(() => {
    if (joystickZone.value) {
      const manager = nipplejs.create({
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
        }
      })
      manager.on('end', () => {
        joystickPos.value = { x: 0, y: 0 }
      })
    }
  }, 100)
})
</script>

<template>
  <section class="screen-view control-view">
    <!-- Left Control Zone -->
    <div class="panel control-left-panel">
      <div class="panel-header">
        <span class="title">GAIT SELECTOR & MOVE</span>
      </div>
      <div class="gait-buttons">
        <button 
          @click="$emit('update:activeGait', 'TRIPOD'); $emit('log', 'Gait switched to [TRIPOD]', 'INFO')" 
          class="cyber-btn" :class="{ active: activeGait === 'TRIPOD' }"
        >
          [ТРИПОД (TRIPOD)]
        </button>
        <button 
          @click="$emit('update:activeGait', 'WAVE'); $emit('log', 'Gait switched to [WAVE]', 'INFO')" 
          class="cyber-btn" :class="{ active: activeGait === 'WAVE' }"
        >
          [ВОЛНА (WAVE)]
        </button>
        <button 
          @click="$emit('update:activeGait', 'RIPPLE'); $emit('log', 'Gait switched to [RIPPLE]', 'INFO')" 
          class="cyber-btn" :class="{ active: activeGait === 'RIPPLE' }"
        >
          [РЯБЬ (RIPPLE)]
        </button>
      </div>

      <div class="joystick-section">
        <span class="label">ПЕРЕМЕЩЕНИЕ (MOVE - NIPPLE.JS)</span>
        <div ref="joystickZone" class="nipple-zone"></div>
        <div class="mono vector-readout">VECTOR X: {{ joystickPos.x }} | Y: {{ joystickPos.y }}</div>
      </div>
    </div>

    <!-- Central Wireframe Scheme -->
    <div class="panel control-center-panel">
      <div class="panel-header">
        <span class="title">SPIDER-HEX WIREFRAME KINEMATICS</span>
        <span class="mono text-cyan">ACTIVE GAIT: {{ activeGait }}</span>
      </div>
      <div class="hex-wireframe-container">
        <svg class="hex-svg" viewBox="0 0 400 300">
          <polygon points="160,100 240,100 280,150 240,200 160,200 120,150" fill="none" stroke="#00D2FF" stroke-width="2" />
          <circle cx="200" cy="150" r="30" fill="#11151A" stroke="#00D2FF" stroke-width="1.5" />
          <text x="200" y="154" fill="#FFFFFF" font-size="10" text-anchor="middle" class="mono">CORE</text>

          <!-- Legs -->
          <line x1="160" y1="100" x2="100" y2="60" stroke="#00E676" stroke-width="2" />
          <line x1="100" y1="60" x2="60" y2="80" stroke="#00E676" stroke-width="2" />
          <circle cx="60" cy="80" r="4" fill="#00E676" />

          <line x1="120" y1="150" x2="50" y2="150" stroke="#00E676" stroke-width="2" />
          <line x1="50" y1="150" x2="20" y2="150" stroke="#00E676" stroke-width="2" />
          <circle cx="20" cy="150" r="4" fill="#00E676" />

          <line x1="160" y1="200" x2="100" y2="240" stroke="#00E676" stroke-width="2" />
          <line x1="100" y1="240" x2="60" y2="220" stroke="#00E676" stroke-width="2" />
          <circle cx="60" cy="220" r="4" fill="#00E676" />

          <line x1="240" y1="100" x2="300" y2="60" stroke="#00E676" stroke-width="2" />
          <line x1="300" y1="60" x2="340" y2="80" stroke="#00E676" stroke-width="2" />
          <circle cx="340" cy="80" r="4" fill="#00E676" />

          <line x1="280" y1="150" x2="350" y2="150" stroke="#00E676" stroke-width="2" />
          <line x1="350" y1="150" x2="380" y2="150" stroke="#00E676" stroke-width="2" />
          <circle cx="380" cy="150" r="4" fill="#00E676" />

          <line x1="240" y1="200" x2="300" y2="240" stroke="#00E676" stroke-width="2" />
          <line x1="300" y1="240" x2="340" y2="220" stroke="#00E676" stroke-width="2" />
          <circle cx="340" cy="220" r="4" fill="#00E676" />
        </svg>
      </div>
    </div>

    <!-- Right Action Panel -->
    <div class="panel control-right-panel">
      <div class="panel-header">
        <span class="title">ACTION & E-STOP</span>
      </div>
      
      <div class="action-buttons-group">
        <button class="cyber-btn preset" @click="$emit('log', '[INFO] Preset [ТАНЕЦ А] executed.', 'INFO')">[ТАНЕЦ А]</button>
        <button class="cyber-btn preset" @click="$emit('log', '[INFO] Preset [ТАНЕЦ Б] executed.', 'INFO')">[ТАНЕЦ Б]</button>
        
        <div class="yaw-control">
          <span class="label">ПОВОРОТ (YAW)</span>
          <div class="yaw-btns">
            <button class="cyber-btn" @click="$emit('log', 'Yaw Left command sent', 'INFO')">&lt;- YAW L</button>
            <button class="cyber-btn" @click="$emit('log', 'Yaw Right command sent', 'INFO')">YAW R -&gt;</button>
          </div>
        </div>

        <div class="pose-control">
          <button 
            class="cyber-btn" :class="{ active: currentPose === 'STAND' }" 
            @click="$emit('update:currentPose', 'STAND'); $emit('log', 'Robot posture: STAND', 'INFO')"
          >
            ВСТАТЬ (STAND)
          </button>
          <button 
            class="cyber-btn" :class="{ active: currentPose === 'SIT' }" 
            @click="$emit('update:currentPose', 'SIT'); $emit('log', 'Robot posture: SIT', 'INFO')"
          >
            СЕСТЬ (SIT)
          </button>
        </div>

        <button 
          class="estop-btn" 
          :class="{ 'estop-active': eStopTriggered }"
          @click="$emit('estop')"
        >
          АВАР. СТОП (E-STOP)
        </button>
      </div>
    </div>
  </section>
</template>

<style scoped>
.control-view {
  display: grid;
  grid-template-columns: 280px 1fr 280px;
  gap: 16px;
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

.control-left-panel, .control-right-panel, .control-center-panel {
  display: flex;
  flex-direction: column;
}

.gait-buttons {
  padding: 12px;
  display: flex;
  flex-direction: column;
  gap: 8px;
  border-bottom: 1px solid var(--border-panel);
}

.cyber-btn {
  background: var(--bg-html);
  border: 1px solid var(--border-panel);
  color: var(--text-primary);
  padding: 10px;
  font-size: 12px;
  font-weight: 600;
  cursor: pointer;
  text-align: center;
  transition: all 0.2s;
  letter-spacing: 0.5px;
}

.cyber-btn:hover {
  border-color: var(--accent-cyan);
  color: var(--text-highlight);
}

.cyber-btn.active {
  border-color: var(--accent-cyan);
  background: rgba(0, 210, 255, 0.1);
  color: var(--accent-cyan);
  box-shadow: 0 0 10px rgba(0, 210, 255, 0.2);
}

.joystick-section {
  flex: 1;
  padding: 12px;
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
  background: rgba(0,0,0,0.3);
  border: 1px dashed var(--border-panel);
  border-radius: 50%;
  margin: 10px 0;
}

.vector-readout {
  font-size: 11px;
  color: var(--text-highlight);
  margin-top: 8px;
}

.hex-wireframe-container {
  flex: 1;
  display: flex;
  align-items: center;
  justify-content: center;
  padding: 20px;
}

.hex-svg {
  width: 100%;
  max-width: 400px;
  height: auto;
}

.action-buttons-group {
  padding: 12px;
  display: flex;
  flex-direction: column;
  gap: 12px;
  flex: 1;
}

.yaw-control {
  display: flex;
  flex-direction: column;
  gap: 6px;
}

.yaw-btns {
  display: grid;
  grid-template-columns: 1fr 1fr;
  gap: 6px;
}

.pose-control {
  display: grid;
  grid-template-columns: 1fr 1fr;
  gap: 6px;
}

.estop-btn {
  margin-top: auto;
  background: linear-gradient(-45deg, #FF3D00, #b32a00);
  border: 1px solid #FF3D00;
  color: #FFFFFF;
  padding: 14px;
  font-size: 13px;
  font-weight: 800;
  cursor: pointer;
  text-align: center;
  letter-spacing: 1px;
  box-shadow: 0 0 15px rgba(255, 61, 0, 0.4);
  transition: all 0.2s;
}

.estop-btn:hover {
  background: #ff4a14;
  box-shadow: 0 0 25px rgba(255, 61, 0, 0.8);
}

.estop-btn.estop-active {
  background: #FFFFFF;
  color: #FF3D00;
  animation: pulse 0.5s infinite;
}

@keyframes pulse {
  0% { opacity: 1; }
  50% { opacity: 0.4; }
  100% { opacity: 1; }
}
</style>
