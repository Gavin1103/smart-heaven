<template>
  <div class="error-page">
    <div class="bg-grid" />

    <div class="content">
      <div class="lock-icon">
        <svg viewBox="0 0 24 24" fill="none" xmlns="http://www.w3.org/2000/svg">
          <rect x="5" y="11" width="14" height="10" rx="1" stroke="#ff4d6a" stroke-width="1.5"/>
          <path d="M8 11V7a4 4 0 0 1 8 0v4" stroke="#ff4d6a" stroke-width="1.5" stroke-linecap="round"/>
          <circle cx="12" cy="16" r="1.5" fill="#ff4d6a"/>
        </svg>
      </div>

      <div class="error-code">403</div>
      <div class="error-badge">ACCESS DENIED</div>
      <p class="error-message">
        You don't have the required permissions<br />
        to access this resource.
      </p>

      <div class="action-row">
        <button class="action-btn secondary" @click="$router.back()">← GO BACK</button>
        <RouterLink to="/" class="action-btn">HOME</RouterLink>
      </div>
    </div>

    <div class="scan-line" />
  </div>
</template>

<script lang="ts">
import { defineComponent } from 'vue'
import { RouterLink } from 'vue-router'

export default defineComponent({
  name: 'ForbiddenView',
  components: { RouterLink },
})
</script>

<style scoped>
.error-page {
  min-height: 100vh;
  display: flex;
  align-items: center;
  justify-content: center;
  background: var(--bg-base);
  position: relative;
  overflow: hidden;
}

.bg-grid {
  position: fixed;
  inset: 0;
  background-image:
    linear-gradient(rgba(255, 77, 106, 0.03) 1px, transparent 1px),
    linear-gradient(90deg, rgba(255, 77, 106, 0.03) 1px, transparent 1px);
  background-size: 48px 48px;
  pointer-events: none;
}

.content {
  position: relative;
  z-index: 1;
  display: flex;
  flex-direction: column;
  align-items: center;
  text-align: center;
  padding: 2rem;
}

.lock-icon {
  width: 52px;
  height: 52px;
  margin-bottom: 1rem;
  animation: pulse 3s ease-in-out infinite;
}

@keyframes pulse {
  0%, 100% { opacity: 1; transform: scale(1); }
  50% { opacity: 0.7; transform: scale(0.95); }
}

.error-code {
  font-family: var(--font-mono);
  font-size: clamp(6rem, 20vw, 10rem);
  font-weight: 900;
  line-height: 1;
  color: transparent;
  background: linear-gradient(180deg, #ff4d6a 0%, rgba(255, 77, 106, 0.25) 100%);
  -webkit-background-clip: text;
  background-clip: text;
  letter-spacing: -0.04em;
}

.error-badge {
  font-family: var(--font-mono);
  font-size: 0.7rem;
  font-weight: 700;
  letter-spacing: 0.25em;
  color: var(--red);
  background: rgba(255, 77, 106, 0.1);
  border: 1px solid rgba(255, 77, 106, 0.4);
  border-radius: 2px;
  padding: 0.3rem 0.9rem;
  margin-top: 0.5rem;
  margin-bottom: 1.5rem;
}

.error-message {
  color: var(--text-secondary);
  font-size: 0.9rem;
  line-height: 1.7;
  max-width: 380px;
  margin-bottom: 2.5rem;
}

.action-row {
  display: flex;
  gap: 0.75rem;
  flex-wrap: wrap;
  justify-content: center;
}

.action-btn {
  display: inline-block;
  padding: 0.7rem 1.5rem;
  background: transparent;
  border: 1px solid rgba(255, 77, 106, 0.5);
  border-radius: 2px;
  color: var(--red);
  font-family: var(--font-mono);
  font-size: 0.75rem;
  font-weight: 700;
  letter-spacing: 0.15em;
  text-decoration: none;
  cursor: pointer;
  transition: background 0.2s, box-shadow 0.2s;
}

.action-btn:hover {
  background: rgba(255, 77, 106, 0.1);
  box-shadow: 0 0 20px rgba(255, 77, 106, 0.2);
}

.action-btn.secondary {
  border-color: var(--border);
  color: var(--text-secondary);
}

.action-btn.secondary:hover {
  border-color: var(--border-strong);
  background: var(--cyan-dim);
  color: var(--cyan);
  box-shadow: none;
}

.scan-line {
  position: fixed;
  top: -100%;
  left: 0;
  right: 0;
  height: 2px;
  background: linear-gradient(90deg, transparent, rgba(255, 77, 106, 0.4), transparent);
  animation: scan 8s linear infinite;
  pointer-events: none;
}

@keyframes scan {
  from { top: -2px; }
  to { top: 100vh; }
}
</style>
