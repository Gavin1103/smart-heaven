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
  --bg-base: #070d1a;
  --bg-card: #0d1526;
  --bg-card-hover: #111d33;
  --border: rgba(0, 212, 255, 0.2);
  --border-strong: rgba(0, 212, 255, 0.5);
  --cyan: #00d4ff;
  --cyan-dim: rgba(0, 212, 255, 0.15);
  --green: #00ff88;
  --red: #ff4d6a;
  --text-primary: #e0e8ff;
  --text-secondary: #6b8aaa;
  --text-muted: #3a5070;
  --font-mono: 'Courier New', 'Lucida Console', monospace;
}

html, body {
  height: 100%;
  background: var(--bg-base);
  color: var(--text-primary);
  font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', system-ui, sans-serif;
  -webkit-font-smoothing: antialiased;
}

#app {
  min-height: 100vh;
}
</style>
