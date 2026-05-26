<template>
  <div id="app"></div>
</template>

<script>
import { health } from './services/api'

export default {
  name: 'App',
  async created() {
    const result = await health.ping()
    console.log('[health]', result)
  },
}
</script>

<style>
</style>
