<script setup lang="ts">
defineEmits<{
  (e: 'reboot'): void
}>()
</script>

<template>
  <section class="screen-view info-view">
    <div class="info-grid">
      <!-- Left Card: Hardware & Memory -->
      <div class="panel info-card">
        <div class="panel-header">
          <span class="title">АППАРАТНАЯ ПЛАТФОРМА И РЕСУРСЫ</span>
          <span class="mono text-cyan">HARDWARE & MEMORY</span>
        </div>
        <div class="info-body mono">
          <div class="info-row">
            <span>Контроллер:</span>
            <span class="text-highlight">ESP32 @ 240MHz</span>
            <span>RAM </span>
            <span>FLASH</span>
            
          </div>
          <div class="info-row">
            <span>Uptime сессии:</span>
            <span class="text-highlight">01:24:18</span>
          </div>
          <div class="info-row">
            <span>Flash / Web UI Bundle:</span>
            <span class="text-amber">312 KB / 1024 KB (30%)</span>
          </div>
          <div class="progress-bar-container">
            <div class="progress-bar-fill" style="width: 30%;"></div>
          </div>
          <div class="info-row" style="margin-top: 15px;">
            <span>Оперативная память (Free Heap):</span>
            <span class="text-green">248 KB / 512 KB</span>
          </div>
          <div class="info-row">
            <span>Периферия I2C / PWM:</span>
            <span class="text-green">MPU6050 (OK) | PCA9685 (OK)</span>
          </div>
          <div class="info-row">
            <span>Сервоприводы:</span>
            <span class="text-green">18 DOF (Coxa/Femur/Tibia)</span>
          </div>
        </div>
      </div>

      <!-- Right Card: Network & Build Info -->
      <div class="panel info-card">
        <div class="panel-header">
          <span class="title">СЕТЬ И ВЕРСИЯ ПО</span>
          <span class="mono text-cyan">NETWORK & BUILD</span>
        </div>
        <div class="info-body mono">
          <div class="info-row">
            <span>Версия системы:</span>
            <span class="text-highlight">SPIDER-HEX OS v1.2</span>
          </div>
          <div class="info-row">
            <span>Дата сборки:</span>
            <span class="text-primary">2025-03-01 14:00:00</span>
          </div>
          <div class="info-row">
            <span>Режим работы сети:</span>
            <span class="text-green">WiFi AP (SSID: SPIDER_GCS)</span>
          </div>
          <div class="info-row">
            <span>IP-адрес станции:</span>
            <span class="text-highlight">192.168.4.1</span>
          </div>
          <div class="info-row">
            <span>Протокол телеметрии:</span>
            <span class="text-cyan">WebSocket / UDP (50Hz)</span>
          </div>
          
          <div class="safety-legend">
            <span class="label text-highlight" style="display: block; margin-bottom: 5px;">SAFETY LEGEND:</span>
            <span class="text-green">&gt;= 7.2V (Nominal)</span> | 
            <span class="text-amber">6.6-7.1V (Warn)</span> | 
            <span class="text-red">&lt; 6.6V (Critical)</span>
          </div>
          <div>
            <p>МАНУАЛ ПОЛЬЗОВАТЕЛЯ ГЕЙМПАДА</p>
          </div>
          <div class="reboot-container" style="margin-top: 20px;">
            <button class="amber-btn" @click="$emit('reboot')">
              ПЕРЕЗАГРУЗИТЬ КОНТРОЛЛЕР (REBOOT MCU)
            </button>
          </div>
        </div>
      </div>
    </div>
  </section>
</template>

<style scoped>
.info-view {
  display: grid;
  grid-template-columns: 1fr 1fr;
  gap: 16px;
  width: 100%;
  height: 100%;
}

.info-grid {
  display: contents;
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

.info-card {
  display: flex;
  flex-direction: column;
}

.info-body {
  flex: 1;
  padding: 20px;
  display: flex;
  flex-direction: column;
  gap: 12px;
  font-size: 12px;
}

.info-row {
  display: flex;
  justify-content: space-between;
  padding: 6px 0;
  border-bottom: 1px dashed var(--border-panel);
}

.progress-bar-container {
  width: 100%;
  height: 6px;
  background: var(--border-panel);
  border-radius: 3px;
  overflow: hidden;
  margin-top: 4px;
}

.progress-bar-fill {
  height: 100%;
  background: var(--accent-amber);
}

.safety-legend {
  background: rgba(0,0,0,0.3);
  border: 1px solid var(--border-panel);
  padding: 10px;
  font-size: 11px;
  margin-top: 10px;
}

.amber-btn {
  width: 100%;
  background: transparent;
  border: 1px solid var(--accent-amber);
  color: var(--accent-amber);
  padding: 10px;
  font-weight: 700;
  font-size: 11px;
  cursor: pointer;
  transition: all 0.2s;
}

.amber-btn:hover {
  background: rgba(255, 179, 0, 0.1);
  color: var(--text-highlight);
}
</style>
