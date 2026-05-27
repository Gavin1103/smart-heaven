<template>
  <div class="dashboard">
    <header class="top-bar">
      <div class="brand">
        <svg class="brand-icon" viewBox="0 0 24 24" fill="none" xmlns="http://www.w3.org/2000/svg">
          <polygon points="12,2 21,7 21,17 12,22 3,17 3,7" stroke="#00d4ff" stroke-width="1.5" fill="rgba(0,212,255,0.07)" />
          <circle cx="12" cy="12" r="2.5" fill="#00d4ff" />
        </svg>
        <span class="brand-name">SMART HEAVEN</span>
      </div>

      <div class="top-right">
        <div class="status-dot" />
        <span class="user-label">{{ userEmail }}</span>
        <span class="user-role">{{ userRole }}</span>
        <button class="logout-btn" @click="logout">LOGOUT</button>
      </div>
    </header>

    <main class="main-content">
      <div class="page-title">
        <h1>DASHBOARD</h1>
        <span class="page-sub">IoT Monitoring &amp; Control</span>
      </div>

      <div class="cards">
        <div class="card" @click="navigateTo('devices')">
          <div class="card-icon">📡</div>
          <div class="card-label">DEVICES</div>
          <div class="card-hint">Manage IoT nodes</div>
        </div>
        <div class="card">
          <div class="card-icon">📊</div>
          <div class="card-label">TELEMETRY</div>
          <div class="card-hint">Live sensor data</div>
        </div>
        <div class="card" @click="navigateTo('logs')">
          <div class="card-icon">📋</div>
          <div class="card-label">LOGS</div>
          <div class="card-hint">System events</div>
        </div>
        <div class="card" @click="navigateTo('hardware-types')">
          <div class="card-icon">⚙️</div>
          <div class="card-label">HARDWARE</div>
          <div class="card-hint">Device types</div>
        </div>
        <div class="card" @click="navigateTo('users')">
          <div class="card-icon">👤</div>
          <div class="card-label">USERS</div>
          <div class="card-hint">Account management</div>
        </div>
      </div>
    </main>
  </div>
</template>

<script lang="ts">
import { defineComponent, computed } from 'vue'
import { useRouter } from 'vue-router'
import { getPayload, removeToken } from '@/services/auth'

export default defineComponent({
  name: 'HomeView',
  setup() {
    const router = useRouter()
    const payload = getPayload()

    const userEmail = computed(() => payload?.email ?? 'unknown')
    const userRole = computed(() => payload?.role ?? '')

    function logout() {
      removeToken()
      router.push('/login')
    }

    function navigateTo(name: string) {
      router.push({ name })
    }

    return { userEmail, userRole, logout, navigateTo }
  },
})
</script>

<style scoped>
.dashboard {
  min-height: 100vh;
  background: var(--bg-base);
  display: flex;
  flex-direction: column;
}

.top-bar {
  display: flex;
  align-items: center;
  justify-content: space-between;
  padding: 0 1.5rem;
  height: 56px;
  background: var(--bg-card);
  border-bottom: 1px solid var(--border);
  flex-shrink: 0;
}

.brand {
  display: flex;
  align-items: center;
  gap: 0.6rem;
}

.brand-icon {
  width: 24px;
  height: 24px;
}

.brand-name {
  font-family: var(--font-mono);
  font-size: 0.85rem;
  font-weight: 700;
  color: var(--cyan);
  letter-spacing: 0.12em;
}

.top-right {
  display: flex;
  align-items: center;
  gap: 0.75rem;
}

.status-dot {
  width: 7px;
  height: 7px;
  border-radius: 50%;
  background: var(--green);
  box-shadow: 0 0 8px var(--green);
  animation: pulse-dot 2s ease-in-out infinite;
}

@keyframes pulse-dot {
  0%, 100% { opacity: 1; }
  50% { opacity: 0.5; }
}

.user-label {
  font-family: var(--font-mono);
  font-size: 0.75rem;
  color: var(--text-secondary);
}

.user-role {
  font-family: var(--font-mono);
  font-size: 0.6rem;
  letter-spacing: 0.1em;
  color: var(--cyan);
  background: var(--cyan-dim);
  border: 1px solid var(--border);
  border-radius: 2px;
  padding: 0.15rem 0.45rem;
}

.logout-btn {
  background: transparent;
  border: 1px solid var(--border);
  border-radius: 2px;
  color: var(--text-secondary);
  font-family: var(--font-mono);
  font-size: 0.65rem;
  letter-spacing: 0.1em;
  padding: 0.3rem 0.7rem;
  cursor: pointer;
  transition: border-color 0.2s, color 0.2s;
}

.logout-btn:hover {
  border-color: var(--red);
  color: var(--red);
}

.main-content {
  flex: 1;
  padding: 2.5rem 2rem;
  max-width: 960px;
  width: 100%;
  margin: 0 auto;
}

.page-title {
  margin-bottom: 2rem;
}

.page-title h1 {
  font-family: var(--font-mono);
  font-size: 1.4rem;
  font-weight: 700;
  letter-spacing: 0.15em;
  color: var(--text-primary);
}

.page-sub {
  font-family: var(--font-mono);
  font-size: 0.7rem;
  color: var(--text-secondary);
  letter-spacing: 0.1em;
}

.cards {
  display: grid;
  grid-template-columns: repeat(auto-fill, minmax(200px, 1fr));
  gap: 1rem;
}

.card {
  background: var(--bg-card);
  border: 1px solid var(--border);
  border-radius: 4px;
  padding: 1.5rem;
  cursor: pointer;
  transition: border-color 0.2s, box-shadow 0.2s, background 0.2s;
}

.card:hover {
  border-color: var(--border-strong);
  background: var(--bg-card-hover);
  box-shadow: 0 0 20px rgba(0, 212, 255, 0.08);
}

.card-icon {
  font-size: 1.75rem;
  margin-bottom: 0.75rem;
}

.card-label {
  font-family: var(--font-mono);
  font-size: 0.75rem;
  font-weight: 700;
  letter-spacing: 0.15em;
  color: var(--cyan);
  margin-bottom: 0.3rem;
}

.card-hint {
  font-size: 0.8rem;
  color: var(--text-secondary);
}
</style>
