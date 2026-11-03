<script setup lang="ts">
// Profile view component
</script>

<template>
  <section class="screen-view profile-view">
    <div class="panel profile-panel">
      <div class="panel-header">
        <span class="title">ПРОФИЛИ КАЛИБРОВКИ СЕРВОПРИВОДОВ</span>
        <span class="mono text-cyan">18-DOF TRIM & LIMITS</span>
      </div>
      <div class="profile-content">
        <div class="servo-group" v-for="leg in ['LF (Left-Front)', 'LM (Left-Middle)', 'LR (Left-Rear)', 'RF (Right-Front)', 'RM (Right-Middle)', 'RR (Right-Rear)']" :key="leg">
          <span class="label text-highlight">{{ leg }}</span>
          <div class="sliders-row">
            <label>Coxa: <input type="range" min="-30" max="30" value="0"> <span class="mono">0°</span></label>
            <label>Femur: <input type="range" min="-45" max="45" value="0"> <span class="mono">0°</span></label>
            <label>Tibia: <input type="range" min="-45" max="45" value="0"> <span class="mono">0°</span></label>
          </div>
        </div>
      </div>
    </div>
  </section>
</template>

<style scoped>
.profile-view {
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

.profile-panel {
  flex: 1;
  display: flex;
  flex-direction: column;
}

.profile-content {
  flex: 1;
  padding: 20px;
  display: flex;
  flex-direction: column;
  gap: 16px;
  overflow-y: auto;
}

.servo-group {
  background: rgba(0,0,0,0.2);
  border: 1px solid var(--border-panel);
  padding: 12px 16px;
  display: flex;
  flex-direction: column;
  gap: 8px;
}

.sliders-row {
  display: grid;
  grid-template-columns: repeat(3, 1fr);
  gap: 16px;
  font-size: 11px;
  color: var(--text-primary);
}

.sliders-row label {
  display: flex;
  flex-direction: column;
  gap: 4px;
}

.sliders-row input[type="range"] {
  width: 100%;
  accent-color: var(--accent-cyan);
}
</style>
