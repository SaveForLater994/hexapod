<script setup lang="ts">
defineProps<{
  activeTab: string
}>()

defineEmits<{
  (e: 'update:activeTab', tab: any): void
}>()

const navItems = [
  { id: 'dashboard', label: 'DASHBOARD', icon: 'M3 9l9-7 9 7v11a2 2 0 0 1-2 2H5a2 2 0 0 1-2-2z' },
  { id: 'telemetry', label: 'TELEMETRY', icon: 'M18 20V10M12 20V4M6 20v-6' },
  { id: 'control', label: 'CONTROL', icon: 'M12 2a10 10 0 1 0 10 10A10 10 0 0 0 12 2zm0 18a8 8 0 1 1 8-8 8 8 0 0 1-8 8z' },
  { id: 'console', label: 'CONSOLE', icon: 'M4 17l6-6-6-6M12 19h8' },
  { id: 'profile', label: 'PROFILE', icon: 'M20 21v-2a4 4 0 0 0-4-4H8a4 4 0 0 0-4 4v2M12 11a4 4 0 1 0 0-8 4 4 0 0 0 0 8z' },
  { id: 'info', label: 'INFO', icon: 'M12 2a10 10 0 1 0 10 10A10 10 0 0 0 12 2zm0 14v-4m0-4h.01' }
]
</script>

<template>
  <nav class="nav-sidebar">
    <button 
      v-for="tab in navItems" 
      :key="tab.id"
      @click="$emit('update:activeTab', tab.id)"
      class="nav-btn"
      :class="{ active: activeTab === tab.id }"
    >
      <svg class="nav-icon" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
        <path :d="tab.icon"></path>
      </svg>
      <span class="nav-label">{{ tab.label }}</span>
    </button>
  </nav>
</template>

<style scoped>
.nav-sidebar {
  width: 140px;
  background-color: var(--bg-panel);
  border-right: 1px solid var(--border-panel);
  display: flex;
  flex-direction: column;
  flex-shrink: 0;
  padding: 8px 0;
  gap: 4px;
}

.nav-btn {
  display: flex;
  flex-direction: column;
  align-items: center;
  justify-content: center;
  padding: 12px 0;
  background: transparent;
  border: none;
  color: var(--text-primary);
  cursor: pointer;
  transition: all 0.2s;
  gap: 6px;
  border-left: 3px solid transparent;
}

.nav-btn:hover {
  background-color: rgba(0, 210, 255, 0.05);
  color: var(--text-highlight);
}

.nav-btn.active {
  background-color: rgba(0, 210, 255, 0.1);
  color: var(--accent-cyan);
  border-left-color: var(--accent-cyan);
}

.nav-icon {
  width: 20px;
  height: 20px;
}

.nav-label {
  font-size: 11px;
  font-weight: 600;
  letter-spacing: 0.5px;
}
</style>
