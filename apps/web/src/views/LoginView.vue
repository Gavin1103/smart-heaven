<template>
  <div class="login-page">
    <div class="bg-grid" />
    <div class="bg-glow" :class="{ 'bg-glow--success': success }" />

    <Transition name="card-fade" mode="out-in">
      <div v-if="!success" class="login-card" key="form">
        <div class="logo">
          <svg class="logo-icon" viewBox="0 0 40 40" fill="none" xmlns="http://www.w3.org/2000/svg">
            <polygon points="20,2 36,11 36,29 20,38 4,29 4,11" stroke="#00d4ff" stroke-width="1.5" fill="rgba(0,212,255,0.06)" />
            <polygon points="20,10 29,15 29,25 20,30 11,25 11,15" stroke="#00d4ff" stroke-width="1" fill="rgba(0,212,255,0.1)" />
            <circle cx="20" cy="20" r="3" fill="#00d4ff" />
          </svg>
          <div class="logo-text">
            <span class="logo-title">SMART HEAVEN</span>
            <span class="logo-sub">CITY MONITORING PLATFORM</span>
          </div>
        </div>

        <div class="divider" />

        <form @submit.prevent="handleLogin" novalidate>
          <div class="field">
            <label for="email">EMAIL ADDRESS</label>
            <input
              id="email"
              v-model="email"
              type="email"
              placeholder="user@domain.com"
              required
              autocomplete="email"
              :disabled="loading"
            />
          </div>

          <div class="field">
            <label for="password">PASSWORD</label>
            <input
              id="password"
              v-model="password"
              type="password"
              placeholder="••••••••"
              required
              autocomplete="current-password"
              :disabled="loading"
            />
          </div>

          <Transition name="error-slide">
            <div v-if="errorMsg" class="error-banner">
              <span class="error-icon">⚠</span> {{ errorMsg }}
            </div>
          </Transition>

          <button type="submit" :disabled="loading" class="login-btn">
            <span v-if="!loading">LOGIN TO SYSTEM</span>
            <span v-else class="loading-text">AUTHENTICATING<span class="blink">_</span></span>
          </button>
        </form>

        <p class="card-footer">Smart Heaven — City Simulation Network © 2025</p>
      </div>

      <div v-else class="success-card" key="success">
        <div class="success-ring">
          <svg viewBox="0 0 64 64" fill="none" xmlns="http://www.w3.org/2000/svg">
            <circle cx="32" cy="32" r="28" stroke="#00ff88" stroke-width="2" class="success-circle" />
            <polyline points="20,33 28,41 44,24" stroke="#00ff88" stroke-width="2.5" stroke-linecap="round" stroke-linejoin="round" class="success-check" />
          </svg>
        </div>
        <p class="success-title">ACCESS GRANTED</p>
        <p class="success-sub">Redirecting to dashboard<span class="blink">_</span></p>
      </div>
    </Transition>
  </div>
</template>

<script lang="ts">
import { defineComponent, ref } from 'vue'
import { useRouter } from 'vue-router'
import { auth } from '@/services/api'
import { setToken } from '@/services/auth'

export default defineComponent({
  name: 'LoginView',
  setup() {
    const router = useRouter()
    const email = ref('')
    const password = ref('')
    const loading = ref(false)
    const errorMsg = ref('')
    const success = ref(false)

    async function handleLogin() {
      errorMsg.value = ''
      loading.value = true
      try {
        const result = await auth.login(email.value, password.value)
        setToken(result.token)
        success.value = true
        setTimeout(() => router.push('/'), 1600)
      } catch (err: unknown) {
        if (err instanceof Error) {
          errorMsg.value = err.message
        } else {
          errorMsg.value = 'Login failed. Please try again.'
        }
        loading.value = false
      }
    }

    return { email, password, loading, errorMsg, success, handleLogin }
  },
})
</script>

<style scoped>
.login-page {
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
    linear-gradient(rgba(0, 212, 255, 0.1) 1px, transparent 1px),
    linear-gradient(90deg, rgba(0, 212, 255, 0.1) 1px, transparent 1px);
  background-size: 48px 48px;
  animation: grid-drift 30s linear infinite;
  pointer-events: none;
}

@keyframes grid-drift {
  from { background-position: 0 0; }
  to { background-position: 48px 48px; }
}

.bg-glow {
  position: fixed;
  top: -200px;
  left: 50%;
  transform: translateX(-50%);
  width: 600px;
  height: 600px;
  background: radial-gradient(circle, rgba(0, 212, 255, 0.14) 0%, transparent 70%);
  pointer-events: none;
  transition: background 0.8s ease;
}

.bg-glow--success {
  background: radial-gradient(circle, rgba(0, 255, 136, 0.18) 0%, transparent 70%);
}

/* --- Login card --- */

.login-card {
  position: relative;
  z-index: 1;
  width: 100%;
  max-width: 420px;
  margin: 1rem;
  background: var(--bg-card);
  border: 1px solid var(--border);
  border-radius: 4px;
  padding: 2.5rem;
  box-shadow: 0 0 60px rgba(0, 212, 255, 0.06), 0 20px 60px rgba(0, 0, 0, 0.4);
}

.logo {
  display: flex;
  align-items: center;
  gap: 1rem;
  margin-bottom: 1.5rem;
}

.logo-icon {
  width: 48px;
  height: 48px;
  flex-shrink: 0;
}

.logo-text {
  display: flex;
  flex-direction: column;
}

.logo-title {
  font-family: var(--font-mono);
  font-size: 1.1rem;
  font-weight: 700;
  color: var(--cyan);
  letter-spacing: 0.15em;
}

.logo-sub {
  font-family: var(--font-mono);
  font-size: 0.6rem;
  color: var(--text-secondary);
  letter-spacing: 0.12em;
  margin-top: 2px;
}

.divider {
  height: 1px;
  background: var(--border);
  margin-bottom: 1.75rem;
}

.field {
  margin-bottom: 1.25rem;
}

.field label {
  display: block;
  font-family: var(--font-mono);
  font-size: 0.65rem;
  letter-spacing: 0.12em;
  color: var(--text-secondary);
  margin-bottom: 0.4rem;
}

.field input {
  width: 100%;
  background: rgba(0, 0, 0, 0.25);
  border: 1px solid var(--border);
  border-radius: 2px;
  padding: 0.65rem 0.75rem;
  color: var(--text-primary);
  font-size: 0.9rem;
  font-family: var(--font-mono);
  outline: none;
  transition: border-color 0.2s, box-shadow 0.2s;
}

.field input:focus {
  border-color: var(--cyan);
  box-shadow: 0 0 0 2px rgba(0, 212, 255, 0.12);
}

.field input:disabled {
  opacity: 0.5;
  cursor: not-allowed;
}

.field input::placeholder {
  color: var(--text-muted);
}

.error-banner {
  display: flex;
  align-items: center;
  gap: 0.5rem;
  background: rgba(255, 77, 106, 0.1);
  border: 1px solid rgba(255, 77, 106, 0.4);
  border-radius: 2px;
  padding: 0.6rem 0.75rem;
  color: var(--red);
  font-family: var(--font-mono);
  font-size: 0.78rem;
  margin-bottom: 1rem;
}

.error-icon { flex-shrink: 0; }

.error-slide-enter-active,
.error-slide-leave-active {
  transition: opacity 0.2s, transform 0.2s;
}
.error-slide-enter-from,
.error-slide-leave-to {
  opacity: 0;
  transform: translateY(-6px);
}

.login-btn {
  width: 100%;
  padding: 0.75rem;
  background: linear-gradient(135deg, rgba(0, 212, 255, 0.15), rgba(0, 102, 255, 0.15));
  border: 1px solid var(--border-strong);
  border-radius: 2px;
  color: var(--cyan);
  font-family: var(--font-mono);
  font-size: 0.8rem;
  font-weight: 700;
  letter-spacing: 0.15em;
  cursor: pointer;
  transition: background 0.2s, box-shadow 0.2s, border-color 0.2s;
  margin-top: 0.25rem;
}

.login-btn:hover:not(:disabled) {
  background: linear-gradient(135deg, rgba(0, 212, 255, 0.25), rgba(0, 102, 255, 0.25));
  box-shadow: 0 0 20px rgba(0, 212, 255, 0.2);
}

.login-btn:disabled {
  opacity: 0.6;
  cursor: not-allowed;
}

.card-footer {
  margin-top: 1.75rem;
  font-family: var(--font-mono);
  font-size: 0.6rem;
  color: var(--text-muted);
  text-align: center;
  letter-spacing: 0.08em;
}

/* --- Success card --- */

.success-card {
  position: relative;
  z-index: 1;
  width: 100%;
  max-width: 420px;
  margin: 1rem;
  background: var(--bg-card);
  border: 1px solid rgba(0, 255, 136, 0.4);
  border-radius: 4px;
  padding: 3rem 2.5rem;
  box-shadow: 0 0 60px rgba(0, 255, 136, 0.12), 0 20px 60px rgba(0, 0, 0, 0.4);
  display: flex;
  flex-direction: column;
  align-items: center;
  gap: 1.25rem;
}

.success-ring {
  width: 80px;
  height: 80px;
}

.success-circle {
  stroke-dasharray: 176;
  stroke-dashoffset: 176;
  animation: draw-circle 0.5s ease forwards;
}

.success-check {
  stroke-dasharray: 40;
  stroke-dashoffset: 40;
  animation: draw-check 0.35s ease 0.45s forwards;
}

@keyframes draw-circle {
  to { stroke-dashoffset: 0; }
}

@keyframes draw-check {
  to { stroke-dashoffset: 0; }
}

.success-title {
  font-family: var(--font-mono);
  font-size: 1rem;
  font-weight: 700;
  letter-spacing: 0.2em;
  color: var(--green);
}

.success-sub {
  font-family: var(--font-mono);
  font-size: 0.75rem;
  color: var(--text-secondary);
  letter-spacing: 0.08em;
}

/* --- Card transition --- */

.card-fade-enter-active {
  transition: opacity 0.3s ease, transform 0.3s ease;
}
.card-fade-leave-active {
  transition: opacity 0.25s ease, transform 0.25s ease;
}
.card-fade-enter-from {
  opacity: 0;
  transform: scale(0.97) translateY(8px);
}
.card-fade-leave-to {
  opacity: 0;
  transform: scale(1.02) translateY(-6px);
}

/* --- Shared --- */

.blink {
  animation: blink 1s step-end infinite;
}

@keyframes blink {
  0%, 100% { opacity: 1; }
  50% { opacity: 0; }
}
</style>
