<script setup lang="ts">
import { ref, onMounted, onUnmounted } from 'vue'
// @ts-ignore
import uPlot from 'uplot'
import 'uplot/dist/uPlot.min.css'

const uplotContainer = ref<HTMLDivElement | null>(null)
let uplotInstance: any = null

onMounted(() => {
  initUPlot()
})

onUnmounted(() => {
  if (uplotInstance) {
    uplotInstance.destroy()
  }
})

const initUPlot = () => {
  if (!uplotContainer.value) return
  if (uplotInstance) {
    uplotInstance.destroy()
    uplotContainer.value.innerHTML = ''
  }

  const opts = {
    width: uplotContainer.value.clientWidth || 600,
    height: 280,
    class: 'uplot-custom',
    series: [
      { label: 'Time', stroke: '#9099A3' },
      { label: 'Servo Temp (°C)', stroke: '#FFB300', fill: 'rgba(255, 179, 0, 0.1)' },
      { label: 'Current (A)', stroke: '#00D2FF', fill: 'rgba(0, 210, 255, 0.1)' },
      { label: 'Voltage (V)', stroke: '#00E676' }
    ],
    axes: [
      { stroke: '#222A33', grid: { stroke: '#222A33', width: 1 }, ticks: { stroke: '#222A33' }, values: (_u: any, vals: any[]) => vals.map(v => `${v}s`) },
      { stroke: '#222A33', grid: { stroke: '#222A33', width: 1 }, ticks: { stroke: '#222A33' } }
    ],
    legend: { live: true }
  }

  const xData = [0, 5, 10, 15, 20, 25, 30, 35, 40, 45, 50]
  const tempDa = [38, 39, 41, 40, 43, 45, 44, 46, 48, 47, 48]
  const currDa = [1.2, 1.3, 1.5, 1.4, 1.8, 2.1, 1.9, 1.6, 1.4, 1.5, 1.4]
  const voltDa = [8.1, 8.0, 7.9, 7.9, 7.8, 7.7, 7.8, 7.8, 7.8, 7.8, 7.8]

  const data = [xData, tempDa, currDa, voltDa]
  uplotInstance = new uPlot(opts, data, uplotContainer.value)
}
</script>

<template>
  <section class="screen-view telemetry-view">
    <div class="panel telemetry-main-panel">
      <div class="panel-header">
        <span class="title">TELEMETRY & SENSORS (UPLOT DYNAMIC CHARTS)</span>
        <span class="mono text-cyan">UPDATE RATE: 50Hz</span>
      </div>
      <div class="uplot-wrapper" ref="uplotContainer"></div>
      <div class="telemetry-grid-stats">
        <div class="stat-card">
          <span class="label">MAX SERVO TEMP</span>
          <span class="mono text-amber">48.0 °C</span>
        </div>
        <div class="stat-card">
          <span class="label">PEAK CURRENT</span>
          <span class="mono text-cyan">2.1 A</span>
        </div>
        <div class="stat-card">
          <span class="label">BUS VOLTAGE</span>
          <span class="mono text-green">7.8 V</span>
        </div>
        <div class="stat-card">
          <span class="label">PACKET LOSS</span>
          <span class="mono text-green">0.0 %</span>
        </div>
      </div>
    </div>
  </section>
</template>

<style scoped>
.telemetry-view {
  display: flex;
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

.telemetry-main-panel {
  flex: 1;
  display: flex;
  flex-direction: column;
}

.uplot-wrapper {
  flex: 1;
  padding: 16px;
  display: flex;
  align-items: center;
  justify-content: center;
}

.telemetry-grid-stats {
  display: grid;
  grid-template-columns: repeat(4, 1fr);
  gap: 12px;
  padding: 16px;
  border-top: 1px solid var(--border-panel);
  background: rgba(0,0,0,0.2);
}

.stat-card {
  background: var(--bg-html);
  border: 1px solid var(--border-panel);
  padding: 10px 14px;
  display: flex;
  flex-direction: column;
  gap: 4px;
}

.stat-card .label {
  font-size: 10px;
  color: var(--text-primary);
}

.stat-card .mono {
  font-size: 16px;
  font-weight: 700;
}
</style>
