<script setup lang="ts">
export type TabId = 'gamepad' | 'telemetry' | 'manual'

defineProps<{
  activeTab: TabId
}>()

defineEmits<{
  (e: 'update:activeTab', tab: TabId): void
}>()
</script>

<template>
  <aside class="nav-sidebar">
    <!-- Gamepad / Control -->
    <button
      type="button"
      class="nav-btn"
      :class="{ active: activeTab === 'gamepad' }"
      aria-label="Gamepad"
      title="Управление"
      @click="$emit('update:activeTab', 'gamepad')"
    >
      <svg class="nav-icon" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round">
        <rect x="2" y="6" width="20" height="12" rx="4" />
        <line x1="6" y1="12" x2="10" y2="12" />
        <line x1="8" y1="10" x2="8" y2="14" />
        <circle cx="15.5" cy="10.5" r="1" fill="currentColor" stroke="none" />
        <circle cx="17.5" cy="13.5" r="1" fill="currentColor" stroke="none" />
      </svg>
    </button>

    <!-- Console + Telemetry -->
    <button
      type="button"
      class="nav-btn"
      :class="{ active: activeTab === 'telemetry' }"
      aria-label="Telemetry & Console"
      title="Консоль и телеметрия"
      @click="$emit('update:activeTab', 'telemetry')"
    >
      <svg class="nav-icon" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round">
        <polyline points="4 17 10 11 4 5" />
        <line x1="12" y1="19" x2="20" y2="19" />
      </svg>
    </button>

    <!-- Manual -->
    <button
      type="button"
      class="nav-btn"
      :class="{ active: activeTab === 'manual' }"
      aria-label="Manual"
      title="Мануал"
      @click="$emit('update:activeTab', 'manual')"
    >
      <svg class="nav-icon" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round">
        <path d="M4 19.5A2.5 2.5 0 0 1 6.5 17H20" />
        <path d="M6.5 2H20v20H6.5A2.5 2.5 0 0 1 4 19.5v-15A2.5 2.5 0 0 1 6.5 2z" />
      </svg>
    </button>
  </aside>
</template>

<style scoped>
.nav-sidebar {
  width: var(--nav-width);
  background-color: var(--bg-panel);
  border-right: 1px solid var(--border-panel);
  display: flex;
  flex-direction: column;
  align-items: center;
  flex-shrink: 0;
  padding: 12px 0;
  gap: 8px;
}

.nav-btn {
  width: 100%;
  height: var(--nav-btn-height);
  display: flex;
  align-items: center;
  justify-content: center;
  background: transparent;
  border: none;
  border-left: 3px solid transparent;
  color: var(--text-primary);
  cursor: pointer;
  transition: background-color 0.2s, color 0.2s, border-color 0.2s;
}

.nav-btn:hover {
  background-color: rgba(0, 210, 255, 0.06);
  color: var(--text-highlight);
}

.nav-btn.active {
  background-color: rgba(0, 210, 255, 0.12);
  color: var(--accent-cyan);
  border-left-color: var(--accent-cyan);
}

.nav-icon {
  width: var(--nav-icon);
  height: var(--nav-icon);
  flex-shrink: 0;
}

@media (max-width: 800px), (max-height: 500px) {
  .nav-sidebar {
    padding: 8px 0;
    gap: 4px;
  }
}

@media (max-width: 600px) {
  .nav-sidebar {
    padding: 6px 0;
    gap: 2px;
  }

  .nav-btn {
    border-left-width: 2px;
  }
}
</style>
