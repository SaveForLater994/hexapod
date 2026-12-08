<script setup lang="ts">
export interface LegStatus {
  id: 'FL' | 'ML' | 'RL' | 'FR' | 'MR' | 'RR'
  label: string
  working: boolean
  temp: number
}

const props = defineProps<{
  legs: LegStatus[]
}>()

const legColor = (id: LegStatus['id']) => {
  const leg = props.legs.find((l) => l.id === id)
  return leg?.working ? '#00E676' : '#FF3D00'
}
</script>

<template>
  <svg viewBox="0 0 220 176" class="hex-leg-map">
    <!-- Hexapod chassis -->
    <polygon
      points="85,48 135,48 150,88 135,128 85,128 70,88"
      fill="#0d1116"
      stroke="#222a33"
      stroke-width="2"
    />
    <polygon points="110,60 103,72 117,72" fill="#00d2ff" opacity="0.75" />

    <!-- FL -->
    <line x1="85" y1="53" x2="36" y2="28" :stroke="legColor('FL')" stroke-width="3.2" stroke-linecap="round" />
    <circle cx="36" cy="28" r="5" :fill="legColor('FL')" />
    <text x="16" y="22" fill="#9099a3" font-size="10" class="mono">FL</text>

    <!-- ML -->
    <line x1="70" y1="88" x2="22" y2="88" :stroke="legColor('ML')" stroke-width="3.2" stroke-linecap="round" />
    <circle cx="22" cy="88" r="5" :fill="legColor('ML')" />
    <text x="4" y="78" fill="#9099a3" font-size="10" class="mono">ML</text>

    <!-- RL -->
    <line x1="85" y1="123" x2="36" y2="148" :stroke="legColor('RL')" stroke-width="3.2" stroke-linecap="round" />
    <circle cx="36" cy="148" r="5" :fill="legColor('RL')" />
    <text x="16" y="166" fill="#9099a3" font-size="10" class="mono">RL</text>

    <!-- FR -->
    <line x1="135" y1="53" x2="184" y2="28" :stroke="legColor('FR')" stroke-width="3.2" stroke-linecap="round" />
    <circle cx="184" cy="28" r="5" :fill="legColor('FR')" />
    <text x="190" y="22" fill="#9099a3" font-size="10" class="mono">FR</text>

    <!-- MR -->
    <line x1="150" y1="88" x2="198" y2="88" :stroke="legColor('MR')" stroke-width="3.2" stroke-linecap="round" />
    <circle cx="198" cy="88" r="5" :fill="legColor('MR')" />
    <text x="198" y="78" fill="#9099a3" font-size="10" class="mono">MR</text>

    <!-- RR -->
    <line x1="135" y1="123" x2="184" y2="148" :stroke="legColor('RR')" stroke-width="3.2" stroke-linecap="round" />
    <circle cx="184" cy="148" r="5" :fill="legColor('RR')" />
    <text x="190" y="166" fill="#9099a3" font-size="10" class="mono">RR</text>
  </svg>
</template>

<style scoped>
.hex-leg-map {
  width: 100%;
  max-width: 240px;
  height: auto;
  display: block;
}
</style>
