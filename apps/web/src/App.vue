<template>
  <RouterView />
</template>

<script lang="ts">
import { defineComponent } from 'vue'
import { RouterView } from 'vue-router'

export default defineComponent({
  name: 'App',
  components: { RouterView },
})
</script>

<style>
*, *::before, *::after {
  box-sizing: border-box;
  margin: 0;
  padding: 0;
}

:root {
  --bg-base: #13243d;
  --bg-card: #1c3352;
  --bg-card-hover: #223d61;
  --border: rgba(0, 212, 255, 0.3);
  --border-strong: rgba(0, 212, 255, 0.65);
  --cyan: #00d4ff;
  --cyan-dim: rgba(0, 212, 255, 0.18);
  --green: #00ff88;
  --red: #ff4d6a;
  --text-primary: #eef4ff;
  --text-secondary: #90b4d4;
  --text-muted: #6088a8;
  --font-mono: 'JetBrains Mono', 'Courier New', monospace;
}

html, body {
  height: 100%;
  font-size: 17px;
  font-weight: 500;
  background: var(--bg-base);
  color: var(--text-primary);
  font-family: 'Inter', system-ui, sans-serif;
  -webkit-font-smoothing: antialiased;
}

#app {
  min-height: 100vh;
}
</style>
