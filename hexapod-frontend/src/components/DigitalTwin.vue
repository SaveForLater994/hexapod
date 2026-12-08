<script setup lang="ts">
import { ref, onMounted, onUnmounted } from 'vue'
import * as THREE from 'three'

defineProps<{
  powerOn: boolean
}>()

const canvasContainer = ref<HTMLDivElement | null>(null)
let renderer: THREE.WebGLRenderer | null = null
let scene: THREE.Scene | null = null
let camera: THREE.PerspectiveCamera | null = null
let cube: THREE.Mesh | null = null
let innerCube: THREE.Mesh | null = null
// const animationFrameId: number | null = null
let resizeObserver: ResizeObserver | null = null

const updateSize = () => {
  if (!canvasContainer.value || !renderer || !camera) return
  const width = canvasContainer.value.clientWidth
  const height = canvasContainer.value.clientHeight
  if (width === 0 || height === 0) return
  camera.aspect = width / height
  camera.updateProjectionMatrix()
  renderer.setSize(width, height)
}

onMounted(() => {
  if (!canvasContainer.value) return

  const width = canvasContainer.value.clientWidth || 320
  const height = canvasContainer.value.clientHeight || 220

  scene = new THREE.Scene()
  camera = new THREE.PerspectiveCamera(55, width / height, 0.1, 1000)
  renderer = new THREE.WebGLRenderer({ antialias: true, alpha: true })
  renderer.setSize(width, height)
  renderer.setPixelRatio(window.devicePixelRatio)
  canvasContainer.value.appendChild(renderer.domElement)

  const geometry = new THREE.BoxGeometry(2, 1.2, 2.6)
  const material = new THREE.MeshBasicMaterial({
    color: 0x00d2ff,
    wireframe: true,
    transparent: true,
    opacity: 0.85
  })
  cube = new THREE.Mesh(geometry, material)
  scene.add(cube)

  const innerGeo = new THREE.BoxGeometry(2.3, 1.1, 2.5)
  const innerMat = new THREE.MeshBasicMaterial({
    color: 0x11151a,
    transparent: true,
    opacity: 0.9
  })
  innerCube = new THREE.Mesh(innerGeo, innerMat)
  scene.add(innerCube)

  camera.position.z = 4.6
  camera.position.y = 1.5
  camera.lookAt(0, 0, 0)

  resizeObserver = new ResizeObserver(() => {
    updateSize()
  })
  resizeObserver.observe(canvasContainer.value)

  // const animate = () => {
  //   animationFrameId = requestAnimationFrame(animate)
  //   if (cube && innerCube) {
  //     cube.rotation.x += 0.005
  //     cube.rotation.y += 0.008
  //     cube.rotation.z += 0.001
  //     innerCube.rotation.x = cube.rotation.x
  //     innerCube.rotation.y = cube.rotation.y
  //   }
  //   if (renderer && scene && camera) {
  //     renderer.render(scene, camera)
  //   }
  // }
  // animate()
})

onUnmounted(() => {
  // if (animationFrameId) cancelAnimationFrame(animationFrameId)
  if (resizeObserver) resizeObserver.disconnect()
  if (renderer) {
    renderer.dispose()
    renderer.domElement.remove()
  }
})
</script>

<template>
  <div class="twin-display" :class="{ offline: !powerOn }">
    <div ref="canvasContainer" class="three-canvas-container" />
  </div>
</template>

<style scoped>
.twin-display {
  width: 100%;
  height: 100%;
  background: radial-gradient(circle at center, #0e1821 0%, #070a0d 100%);
  border: 2px solid var(--border-panel);
  border-radius: 12px;
  box-shadow: inset 0 0 24px rgba(0, 0, 0, 0.85), 0 0 0 1px rgba(0, 210, 255, 0.12);
  overflow: hidden;
  position: relative;
  transition: opacity 0.3s ease, filter 0.3s ease;
}

.twin-display.offline {
  opacity: 0.35;
  filter: grayscale(0.9);
}

.three-canvas-container {
  width: 100%;
  height: 100%;
}
</style>
