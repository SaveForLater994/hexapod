<script setup lang="ts">
import { ref, onMounted, onUnmounted } from 'vue'
import * as THREE from 'three'

defineProps<{
  powerOn: boolean
  isHoldingPower: boolean
  holdProgress: number
  batteryPercent: number
  alerts: Array<{ id: number; type: string; text: string }>
}>()

defineEmits<{
  (e: 'power-start'): void
  (e: 'power-end'): void
}>()

const canvasContainer = ref<HTMLDivElement | null>(null)
let renderer: THREE.WebGLRenderer | null = null
let scene: THREE.Scene | null = null
let camera: THREE.PerspectiveCamera | null = null
let cube: THREE.Mesh | null = null
let innerCube: THREE.Mesh | null = null
let animationFrameId: number | null = null

onMounted(() => {
  if (canvasContainer.value) {
    scene = new THREE.Scene()
    camera = new THREE.PerspectiveCamera(60, canvasContainer.value.clientWidth / canvasContainer.value.clientHeight, 0.1, 1000)
    renderer = new THREE.WebGLRenderer({ antialias: true, alpha: true })
    renderer.setSize(canvasContainer.value.clientWidth, canvasContainer.value.clientHeight)
    renderer.setPixelRatio(window.devicePixelRatio)
    canvasContainer.value.appendChild(renderer.domElement)

    // Create wireframe cyber cube
    const geometry = new THREE.BoxGeometry(2.2, 1.2, 2.6)
    const material = new THREE.MeshBasicMaterial({
      color: 0x00D2FF,
      wireframe: true,
      transparent: true,
      opacity: 0.8
    })
    cube = new THREE.Mesh(geometry, material)
    scene.add(cube)

    const innerGeo = new THREE.BoxGeometry(2.1, 1.1, 2.5)
    const innerMat = new THREE.MeshBasicMaterial({
      color: 0x11151A,
      transparent: true,
      opacity: 0.9
    })
    innerCube = new THREE.Mesh(innerGeo, innerMat)
    scene.add(innerCube)

    camera.position.z = 4.5
    camera.position.y = 1.5
    camera.lookAt(0, 0, 0)

    const animate = () => {
      animationFrameId = requestAnimationFrame(animate)
      if (cube && innerCube) {
        cube.rotation.x += 0.005
        cube.rotation.y += 0.008
        innerCube.rotation.x = cube.rotation.x
        innerCube.rotation.y = cube.rotation.y
      }
      if (renderer && scene && camera) {
        renderer.render(scene, camera)
      }
    }
    animate()
  }
})

onUnmounted(() => {
  if (animationFrameId) cancelAnimationFrame(animationFrameId)
  if (renderer && renderer.domElement) {
    renderer.domElement.remove()
  }
})
</script>

<template>
  <section class="screen-view dashboard-view">
    <!-- Left Power Card -->
    <div class="panel power-card">
      <div class="panel-header">
        <span class="title">SPIDER-HEX v1.2</span>
        <span class="status-badge" :class="powerOn ? 'bg-green' : 'bg-red'">{{ powerOn ? 'ACTIVE' : 'STANDBY' }}</span>
      </div>
      
      <div class="power-center">
        <!-- Master Power Button -->
        <div 
          class="power-btn-wrapper"
          @mousedown="$emit('power-start')"
          @mouseup="$emit('power-end')"
          @mouseleave="$emit('power-end')"
          @touchstart.prevent="$emit('power-start')"
          @touchend.prevent="$emit('power-end')"
        >
          <div class="power-ring" :class="{ 'power-on': powerOn, 'holding': isHoldingPower }" :style="isHoldingPower ? { '--progress': holdProgress + '%' } : {}">
            <div class="power-disc" :class="{ 'disc-on': powerOn }">
              <svg class="power-icon" :class="{ 'icon-on': powerOn }" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.5">
                <path stroke-linecap="round" d="M18.36 6.64a9 9 0 1 1-12.73 0"></path>
                <line stroke-linecap="round" x1="12" y1="2" x2="12" y2="12"></line>
              </svg>
            </div>
          </div>
        </div>
        <p class="hold-hint">Удержание 0.8с (ВКЛ/ВЫКЛ)</p>

        <!-- Circular Battery Gauge -->
        <div class="battery-gauge">
          <svg class="circular-chart" viewBox="0 0 36 36">
            <path class="circle-bg"
              d="M18 2.0845 a 15.9155 15.9155 0 0 1 0 31.831 a 15.9155 15.9155 0 0 1 0 -31.831"
            />
            <path class="circle"
              :stroke-dasharray="`${batteryPercent}, 100`"
              d="M18 2.0845 a 15.9155 15.9155 0 0 1 0 31.831 a 15.9155 15.9155 0 0 1 0 -31.831"
            />
          </svg>
          <div class="gauge-content">
            <span class="mono gauge-val">{{ batteryPercent }}%</span>
            <span class="gauge-lbl">BATTERY</span>
          </div>
        </div>
      </div>
    </div>

    <!-- Central Three.js 3D Model Card -->
    <div class="panel model-card">
      <div class="panel-header">
        <span class="title">3D KINEMATIC VIEW (THREE.JS CUBE)</span>
        <span class="mono text-cyan">18-DOF MESH</span>
      </div>
      <div ref="canvasContainer" class="three-canvas-container"></div>
      <div class="model-overlay-info">
        <span>SPIDER-HEX ROBOT MODEL</span>
        <span class="mono text-green">STATUS: NOMINAL</span>
      </div>
    </div>

    <!-- Right Alerts Card -->
    <div class="panel alerts-card">
      <div class="panel-header">
        <span class="title">ALERTS & ERRORS</span>
        <span class="hazard-stripe"></span>
      </div>
      <div class="alerts-list">
        <div v-for="alert in alerts" :key="alert.id" class="alert-item" :class="alert.type.toLowerCase()">
          <span class="mono alert-type">[{{ alert.type }}]</span>
          <span class="alert-text">{{ alert.text }}</span>
        </div>
      </div>
      <div class="session-info mono">
        SESSION ID: GCS-0419<br>
        UPTIME: 01:24:18
      </div>
    </div>
  </section>
</template>

<style scoped>
.dashboard-view {
  display: grid;
  grid-template-columns: 280px 1fr 320px;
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

.power-card, .alerts-card, .model-card {
  display: flex;
  flex-direction: column;
}

.power-center {
  flex: 1;
  display: flex;
  flex-direction: column;
  align-items: center;
  justify-content: center;
  gap: 20px;
  padding: 20px;
}

.power-btn-wrapper {
  cursor: pointer;
  padding: 10px;
}

.power-ring {
  width: 120px;
  height: 120px;
  border-radius: 50%;
  border: 5px solid var(--border-panel);
  display: flex;
  align-items: center;
  justify-content: center;
  transition: all 0.3s;
  box-shadow: 0 0 15px rgba(0,0,0,0.5);
  position: relative;
}

.power-ring.power-on {
  border-color: var(--accent-green);
  box-shadow: 0 0 20px rgba(0, 230, 118, 0.4);
}

.power-ring.holding {
  border-color: var(--accent-amber);
  background: conic-gradient(var(--accent-green) var(--progress, 0%), transparent 0%);
}

.power-disc {
  width: 96px;
  height: 96px;
  border-radius: 50%;
  background-color: #1A202C;
  display: flex;
  align-items: center;
  justify-content: center;
  transition: all 0.3s;
}

.power-disc.disc-on {
  background-color: #FFFFFF;
}

.power-icon {
  width: 44px;
  height: 44px;
  color: var(--text-primary);
}

.power-icon.icon-on {
  color: #082556;
}

.hold-hint {
  font-size: 10px;
  color: var(--text-primary);
  text-align: center;
}

.battery-gauge {
  width: 90px;
  height: 90px;
  position: relative;
  display: flex;
  align-items: center;
  justify-content: center;
}

.circular-chart {
  width: 100%;
  height: 100%;
}

.circle-bg {
  fill: none;
  stroke: var(--border-panel);
  stroke-width: 3.8;
}

.circle {
  fill: none;
  stroke: var(--accent-cyan);
  stroke-width: 3.8;
  stroke-linecap: round;
  transition: stroke-dasharray 0.5s ease;
}

.gauge-content {
  position: absolute;
  display: flex;
  flex-direction: column;
  align-items: center;
  justify-content: center;
}

.gauge-val {
  font-size: 16px;
  font-weight: 700;
  color: var(--text-highlight);
}

.gauge-lbl {
  font-size: 9px;
  color: var(--text-primary);
}

.model-card {
  overflow: hidden;
}

.three-canvas-container {
  flex: 1;
  width: 100%;
  height: 100%;
}

.model-overlay-info {
  position: absolute;
  bottom: 12px;
  left: 16px;
  right: 16px;
  display: flex;
  justify-content: space-between;
  font-size: 11px;
  pointer-events: none;
  background: rgba(17, 21, 26, 0.8);
  padding: 6px 12px;
  border: 1px solid var(--border-panel);
}

.hazard-stripe {
  width: 40px;
  height: 12px;
  background: repeating-linear-gradient(-45deg, #FFB300, #FFB300 4px, #11151A 4px, #11151A 8px);
}

.alerts-list {
  flex: 1;
  padding: 12px;
  display: flex;
  flex-direction: column;
  gap: 8px;
  overflow-y: auto;
}

.alert-item {
  padding: 8px 10px;
  border-radius: 2px;
  background: rgba(0,0,0,0.2);
  border-left: 3px solid var(--border-panel);
  font-size: 12px;
  display: flex;
  gap: 8px;
}

.alert-item.alert {
  border-left-color: var(--accent-red);
  background: rgba(255, 61, 0, 0.05);
}

.alert-item.warning {
  border-left-color: var(--accent-amber);
  background: rgba(255, 179, 0, 0.05);
}

.alert-item.info {
  border-left-color: var(--accent-cyan);
  background: rgba(0, 210, 255, 0.05);
}

.session-info {
  padding: 12px;
  border-top: 1px solid var(--border-panel);
  font-size: 11px;
  color: var(--text-primary);
  background: rgba(0,0,0,0.2);
}
</style>
