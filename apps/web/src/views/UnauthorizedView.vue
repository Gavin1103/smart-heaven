<template>
  <div class="error-page">
    <div class="bg-grid" />

    <div class="content">
      <div class="error-code">401</div>
      <div class="error-badge">UNAUTHORIZED</div>
      <p class="error-message">
        Your session has expired or you are not authenticated.<br />
        Please log in to access this platform.
      </p>
      <RouterLink to="/login" class="action-btn">RETURN TO LOGIN</RouterLink>
    </div>

    <div class="scan-line" />
  </div>
</template>

<script lang="ts">
import { defineComponent } from 'vue'
import { RouterLink } from 'vue-router'

export default defineComponent({
  name: 'UnauthorizedView',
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

.error-code {
  font-family: var(--font-mono);
  font-size: clamp(6rem, 20vw, 10rem);
  font-weight: 900;
  line-height: 1;
  color: transparent;
  background: linear-gradient(180deg, #ff4d6a 0%, rgba(255, 77, 106, 0.3) 100%);
  -webkit-background-clip: text;
  background-clip: text;
  letter-spacing: -0.04em;
  animation: glitch 6s infinite;
  position: relative;
}

.error-code::before,
.error-code::after {
  content: '401';
  position: absolute;
  inset: 0;
  background: linear-gradient(180deg, #ff4d6a 0%, rgba(255, 77, 106, 0.3) 100%);
  -webkit-background-clip: text;
  background-clip: text;
  color: transparent;
}

.error-code::before {
  left: 2px;
  clip-path: polygon(0 20%, 100% 20%, 100% 40%, 0 40%);
  animation: glitch-clip1 6s infinite;
  opacity: 0.5;
}

.error-code::after {
  left: -2px;
  clip-path: polygon(0 60%, 100% 60%, 100% 75%, 0 75%);
  animation: glitch-clip2 6s infinite;
  opacity: 0.5;
}

@keyframes glitch {
  0%, 90%, 100% { transform: translate(0); }
  91% { transform: translate(-2px, 1px); }
  92% { transform: translate(2px, -1px); }
  93% { transform: translate(0); }
}

@keyframes glitch-clip1 {
  0%, 90%, 100% { transform: translate(0); opacity: 0; }
  91% { transform: translate(-4px); opacity: 0.5; }
  92% { transform: translate(4px); opacity: 0.5; }
  93% { transform: translate(0); opacity: 0; }
}

@keyframes glitch-clip2 {
  0%, 90%, 100% { transform: translate(0); opacity: 0; }
  91% { transform: translate(4px); opacity: 0.5; }
  92% { transform: translate(-4px); opacity: 0.5; }
  93% { transform: translate(0); opacity: 0; }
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

.action-btn {
  display: inline-block;
  padding: 0.75rem 2rem;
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
