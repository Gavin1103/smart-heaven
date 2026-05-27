<template>
  <div class="page">
    <header class="top-bar">
      <div class="top-left">
        <button class="back-btn" @click="goBack">&#8592; {{ backLabel }}</button>
        <span class="page-title">
          LOGS
          <template v-if="step >= 2 && selectedType">
            <span class="page-title-sub">/ {{ selectedType.key }}</span>
          </template>
          <template v-if="step === 3 && selectedDevice">
            <span class="page-title-sub">/ {{ selectedDevice.code }}</span>
          </template>
        </span>
      </div>
      <div v-if="step === 3" class="top-right">
        <button class="refresh-btn" @click="loadLogs(true)" :disabled="loadingLogs">
          &#8635; REFRESH
        </button>
        <label class="auto-refresh-label">
          <input type="checkbox" v-model="autoRefresh" />
          AUTO
        </label>
      </div>
    </header>

    <main class="content">
      <div v-if="loadError" class="banner banner--error">
        <span>&#9888;</span> {{ loadError }}
      </div>

      <!-- Step 1: hardware type picker -->
      <template v-if="step === 1">
        <div v-if="loadingTypes" class="loading-row">LOADING<span class="blink">_</span></div>
        <template v-else>
          <div class="section-label">SELECT HARDWARE TYPE</div>
          <div v-if="hardwareTypeOptions.length === 0" class="empty-hint">No hardware types found.</div>
          <div class="type-grid">
            <button
              v-for="ht in hardwareTypeOptions"
              :key="ht.key"
              class="type-card"
              @click="selectType(ht)"
            >
              <span class="type-card-key">{{ ht.key }}</span>
              <span class="type-card-name">{{ ht.name }}</span>
            </button>
          </div>
        </template>
      </template>

      <!-- Step 2: device picker -->
      <template v-else-if="step === 2">
        <div v-if="loadingDevices" class="loading-row">LOADING<span class="blink">_</span></div>
        <template v-else>
          <div class="section-label">SELECT DEVICE</div>
          <div v-if="devicesForType.length === 0" class="empty-hint">No devices for this hardware type.</div>
          <div class="device-list">
            <button
              v-for="d in devicesForType"
              :key="d.id"
              class="device-row"
              @click="selectDevice(d)"
            >
              <span class="device-code">{{ d.code }}</span>
              <span class="device-name">{{ d.name }}</span>
              <span class="device-location">{{ d.locationName ?? '—' }}</span>
              <span class="status-badge" :class="`status-badge--${(d.status ?? 'OFFLINE').toLowerCase()}`">
                {{ d.status ?? 'OFFLINE' }}
              </span>
              <span class="arrow">&#8594;</span>
            </button>
          </div>
        </template>
      </template>

      <!-- Step 3: logs table -->
      <template v-else-if="step === 3">
        <div class="log-toolbar">
          <div class="level-filters">
            <button
              v-for="lvl in ['ALL', 'INFO', 'WARNING', 'ERROR']"
              :key="lvl"
              class="level-btn"
              :class="[`level-btn--${lvl.toLowerCase()}`, { 'level-btn--active': levelFilter === lvl }]"
              @click="levelFilter = lvl"
            >{{ lvl }}</button>
          </div>
          <span class="log-count">{{ filteredLogs.length }} entries</span>
        </div>

        <div v-if="loadingLogs" class="loading-row">LOADING<span class="blink">_</span></div>

        <table v-else class="log-table">
          <thead>
            <tr>
              <th>TIME</th>
              <th>LEVEL</th>
              <th>EVENT</th>
              <th>MESSAGE</th>
            </tr>
          </thead>
          <tbody>
            <tr v-if="filteredLogs.length === 0">
              <td colspan="4" class="empty-cell">No logs found.</td>
            </tr>
            <tr v-for="log in filteredLogs" :key="log.id" class="log-row">
              <td class="dim">{{ formatDate(log.createdAt) }}</td>
              <td>
                <span class="level-badge" :class="`level-badge--${log.level.toLowerCase()}`">
                  {{ log.level }}
                </span>
              </td>
              <td class="dim event-cell">{{ log.eventType }}</td>
              <td class="message-cell">{{ log.message }}</td>
            </tr>
          </tbody>
        </table>

        <div v-if="!loadingLogs && hasMore" class="load-more-row">
          <button class="load-more-btn" @click="loadMore" :disabled="loadingMore">
            <span v-if="!loadingMore">LOAD MORE</span>
            <span v-else>LOADING<span class="blink">_</span></span>
          </button>
        </div>
      </template>
    </main>
  </div>
</template>

<script lang="ts">
import { defineComponent, ref, computed, onMounted, onUnmounted, watch } from 'vue'
import { useRouter, useRoute } from 'vue-router'
import { hardwareTypes, devices, logs, type HardwareType, type LogEntry } from '@/services/api'

interface DeviceExtended {
  id: number
  code: string
  name: string
  hardwareTypeKey: string
  locationName?: string | null
  status?: string
  hasApiKey: boolean
  hardwareType?: HardwareType
}

const PAGE_SIZE = 50

export default defineComponent({
  name: 'LogsView',
  setup() {
    const router = useRouter()
    const route = useRoute()

    const step = ref(1)
    const hardwareTypeOptions = ref<HardwareType[]>([])
    const allDevices = ref<DeviceExtended[]>([])
    const selectedType = ref<HardwareType | null>(null)
    const selectedDevice = ref<DeviceExtended | null>(null)

    const loadingTypes = ref(false)
    const loadingDevices = ref(false)
    const loadingLogs = ref(false)
    const loadingMore = ref(false)
    const loadError = ref('')

    const logEntries = ref<LogEntry[]>([])
    const page = ref(1)
    const hasMore = ref(false)
    const levelFilter = ref('ALL')
    const autoRefresh = ref(false)
    let refreshTimer: ReturnType<typeof setInterval> | null = null

    const devicesForType = computed(() =>
      selectedType.value
        ? allDevices.value.filter(
            (d) => (d.hardwareType?.key ?? d.hardwareTypeKey) === selectedType.value!.key,
          )
        : [],
    )

    const filteredLogs = computed(() =>
      levelFilter.value === 'ALL'
        ? logEntries.value
        : logEntries.value.filter((l) => l.level === levelFilter.value),
    )

    const backLabel = computed(() => {
      if (step.value === 3) return selectedType.value?.key ?? 'DEVICES'
      if (step.value === 2) return 'TYPES'
      return 'BACK'
    })

    function goBack() {
      if (step.value === 3) {
        stopAutoRefresh()
        logEntries.value = []
        selectedDevice.value = null
        step.value = 2
      } else if (step.value === 2) {
        selectedType.value = null
        step.value = 1
      } else {
        router.push('/')
      }
    }

    async function loadTypes() {
      loadingTypes.value = true
      loadError.value = ''
      try {
        hardwareTypeOptions.value = await hardwareTypes.findAll()
      } catch (err: unknown) {
        loadError.value = err instanceof Error ? err.message : 'Failed to load hardware types'
      } finally {
        loadingTypes.value = false
      }
    }

    async function loadDevices() {
      loadingDevices.value = true
      loadError.value = ''
      try {
        allDevices.value = (await devices.findAll()) as DeviceExtended[]
      } catch (err: unknown) {
        loadError.value = err instanceof Error ? err.message : 'Failed to load devices'
      } finally {
        loadingDevices.value = false
      }
    }

    async function loadLogs(reset = false) {
      if (!selectedDevice.value) return
      loadError.value = ''
      if (reset) {
        page.value = 1
        logEntries.value = []
      }
      loadingLogs.value = true
      try {
        const result = await logs.findMany({ deviceId: selectedDevice.value.id, page: page.value, limit: PAGE_SIZE })
        if (reset) {
          logEntries.value = result
        } else {
          logEntries.value.push(...result)
        }
        hasMore.value = result.length === PAGE_SIZE
      } catch (err: unknown) {
        loadError.value = err instanceof Error ? err.message : 'Failed to load logs'
      } finally {
        loadingLogs.value = false
      }
    }

    async function loadMore() {
      if (!selectedDevice.value || loadingMore.value) return
      loadingMore.value = true
      page.value++
      try {
        const result = await logs.findMany({ deviceId: selectedDevice.value.id, page: page.value, limit: PAGE_SIZE })
        logEntries.value.push(...result)
        hasMore.value = result.length === PAGE_SIZE
      } catch (err: unknown) {
        loadError.value = err instanceof Error ? err.message : 'Failed to load more logs'
        page.value--
      } finally {
        loadingMore.value = false
      }
    }

    function selectType(ht: HardwareType) {
      selectedType.value = ht
      step.value = 2
    }

    function selectDevice(d: DeviceExtended) {
      selectedDevice.value = d
      levelFilter.value = 'ALL'
      page.value = 1
      logEntries.value = []
      step.value = 3
      loadLogs(true)
    }

    function startAutoRefresh() {
      refreshTimer = setInterval(() => loadLogs(true), 10000)
    }

    function stopAutoRefresh() {
      if (refreshTimer) { clearInterval(refreshTimer); refreshTimer = null }
    }

    watch(autoRefresh, (val) => {
      val ? startAutoRefresh() : stopAutoRefresh()
    })

    function formatDate(val: string) {
      return new Date(val).toLocaleString('nl-NL', { dateStyle: 'short', timeStyle: 'medium' })
    }

    // Support direct navigation with ?deviceId=X
    async function initFromQuery() {
      const deviceId = route.query.deviceId ? Number(route.query.deviceId) : null
      if (!deviceId) return
      await Promise.all([loadTypes(), loadDevices()])
      const device = allDevices.value.find((d) => d.id === deviceId)
      if (!device) return
      const htKey = device.hardwareType?.key ?? device.hardwareTypeKey
      const ht = hardwareTypeOptions.value.find((h) => h.key === htKey)
      if (ht) { selectedType.value = ht }
      selectDevice(device)
    }

    onMounted(async () => {
      if (route.query.deviceId) {
        await initFromQuery()
      } else {
        loadTypes()
        loadDevices()
      }
    })

    onUnmounted(stopAutoRefresh)

    return {
      step,
      hardwareTypeOptions,
      selectedType,
      selectedDevice,
      devicesForType,
      loadingTypes,
      loadingDevices,
      loadingLogs,
      loadingMore,
      loadError,
      logEntries,
      filteredLogs,
      hasMore,
      levelFilter,
      autoRefresh,
      backLabel,
      goBack,
      selectType,
      selectDevice,
      loadLogs,
      loadMore,
      formatDate,
    }
  },
})
</script>

<style scoped>
.page {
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

.top-left {
  display: flex;
  align-items: center;
  gap: 1rem;
}

.top-right {
  display: flex;
  align-items: center;
  gap: 0.75rem;
}

.back-btn {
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

.back-btn:hover { border-color: var(--cyan); color: var(--cyan); }

.page-title {
  font-family: var(--font-mono);
  font-size: 0.85rem;
  font-weight: 700;
  letter-spacing: 0.15em;
  color: var(--cyan);
}

.page-title-sub {
  color: var(--text-secondary);
  font-weight: 400;
}

.refresh-btn {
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

.refresh-btn:hover:not(:disabled) { border-color: var(--cyan); color: var(--cyan); }
.refresh-btn:disabled { opacity: 0.4; cursor: not-allowed; }

.auto-refresh-label {
  display: flex;
  align-items: center;
  gap: 0.35rem;
  font-family: var(--font-mono);
  font-size: 0.65rem;
  letter-spacing: 0.1em;
  color: var(--text-secondary);
  cursor: pointer;
  user-select: none;
}

.auto-refresh-label input { accent-color: var(--cyan); cursor: pointer; }

.content {
  flex: 1;
  padding: 2rem;
  max-width: 1100px;
  width: 100%;
  margin: 0 auto;
}

.loading-row {
  font-family: var(--font-mono);
  font-size: 0.8rem;
  color: var(--text-secondary);
  padding: 2rem 0;
}

.section-label {
  font-family: var(--font-mono);
  font-size: 0.65rem;
  letter-spacing: 0.15em;
  color: var(--text-secondary);
  margin-bottom: 1.25rem;
}

.empty-hint {
  font-family: var(--font-mono);
  font-size: 0.8rem;
  color: var(--text-secondary);
}

/* Hardware type grid */
.type-grid {
  display: grid;
  grid-template-columns: repeat(auto-fill, minmax(220px, 1fr));
  gap: 1rem;
}

.type-card {
  background: var(--bg-card);
  border: 1px solid var(--border);
  border-radius: 4px;
  padding: 1.4rem 1.25rem;
  cursor: pointer;
  text-align: left;
  display: flex;
  flex-direction: column;
  gap: 0.35rem;
  transition: border-color 0.2s, box-shadow 0.2s, background 0.2s;
}

.type-card:hover {
  border-color: var(--cyan);
  background: var(--bg-card-hover);
  box-shadow: 0 0 20px rgba(0, 212, 255, 0.08);
}

.type-card-key {
  font-family: var(--font-mono);
  font-size: 0.75rem;
  font-weight: 700;
  letter-spacing: 0.12em;
  color: var(--cyan);
}

.type-card-name {
  font-family: var(--font-mono);
  font-size: 0.85rem;
  color: var(--text-primary);
}

/* Device list */
.device-list {
  display: flex;
  flex-direction: column;
  gap: 0.5rem;
}

.device-row {
  display: flex;
  align-items: center;
  gap: 1.25rem;
  background: var(--bg-card);
  border: 1px solid var(--border);
  border-radius: 3px;
  padding: 0.85rem 1rem;
  cursor: pointer;
  text-align: left;
  transition: border-color 0.2s, background 0.2s;
}

.device-row:hover {
  border-color: var(--cyan);
  background: var(--bg-card-hover);
}

.device-code {
  font-family: var(--font-mono);
  font-size: 0.8rem;
  font-weight: 700;
  color: var(--cyan);
  min-width: 80px;
}

.device-name {
  font-family: var(--font-mono);
  font-size: 0.8rem;
  color: var(--text-primary);
  flex: 1;
}

.device-location {
  font-family: var(--font-mono);
  font-size: 0.75rem;
  color: var(--text-secondary);
  min-width: 100px;
}

.arrow {
  color: var(--text-secondary);
  font-size: 0.9rem;
  margin-left: auto;
}

/* Log toolbar */
.log-toolbar {
  display: flex;
  align-items: center;
  justify-content: space-between;
  margin-bottom: 1.25rem;
}

.level-filters {
  display: flex;
  gap: 0.4rem;
}

.level-btn {
  background: transparent;
  border: 1px solid var(--border);
  border-radius: 2px;
  font-family: var(--font-mono);
  font-size: 0.65rem;
  letter-spacing: 0.1em;
  padding: 0.3rem 0.65rem;
  cursor: pointer;
  color: var(--text-secondary);
  transition: border-color 0.15s, color 0.15s, background 0.15s;
}

.level-btn--active.level-btn--all     { border-color: var(--cyan); color: var(--cyan); background: rgba(0,212,255,0.07); }
.level-btn--active.level-btn--info    { border-color: var(--cyan); color: var(--cyan); background: rgba(0,212,255,0.07); }
.level-btn--active.level-btn--warning { border-color: #f0a500; color: #f0a500; background: rgba(240,165,0,0.07); }
.level-btn--active.level-btn--error   { border-color: var(--red); color: var(--red); background: rgba(255,77,106,0.07); }

.level-btn:not(.level-btn--active):hover { border-color: var(--border-strong); color: var(--text-primary); }

.log-count {
  font-family: var(--font-mono);
  font-size: 0.7rem;
  color: var(--text-secondary);
  letter-spacing: 0.08em;
}

/* Log table */
.log-table {
  width: 100%;
  border-collapse: collapse;
  font-family: var(--font-mono);
  font-size: 0.78rem;
}

.log-table th {
  text-align: left;
  font-size: 0.65rem;
  letter-spacing: 0.12em;
  color: var(--text-secondary);
  border-bottom: 1px solid var(--border);
  padding: 0.5rem 0.75rem;
}

.log-table td {
  padding: 0.55rem 0.75rem;
  border-bottom: 1px solid var(--border);
  vertical-align: top;
}

.log-table tr:last-child td { border-bottom: none; }
.log-row:hover td { background: var(--bg-card-hover); }

.dim { color: var(--text-secondary); font-size: 0.72rem; }
.event-cell { white-space: nowrap; }
.message-cell { color: var(--text-primary); word-break: break-word; }

.empty-cell {
  text-align: center;
  color: var(--text-secondary);
  padding: 2rem !important;
}

.level-badge {
  font-size: 0.6rem;
  letter-spacing: 0.1em;
  padding: 0.2rem 0.5rem;
  border-radius: 2px;
  border: 1px solid currentColor;
  white-space: nowrap;
}

.level-badge--info    { color: var(--cyan); }
.level-badge--warning { color: #f0a500; }
.level-badge--error   { color: var(--red); }

.status-badge {
  font-size: 0.6rem;
  letter-spacing: 0.1em;
  padding: 0.2rem 0.5rem;
  border-radius: 2px;
  border: 1px solid currentColor;
  white-space: nowrap;
}

.status-badge--online      { color: var(--green); }
.status-badge--offline     { color: var(--text-secondary); }
.status-badge--maintenance { color: #f0a500; }
.status-badge--error       { color: var(--red); }

.load-more-row {
  display: flex;
  justify-content: center;
  padding: 1.5rem 0;
}

.load-more-btn {
  background: transparent;
  border: 1px solid var(--border);
  border-radius: 2px;
  color: var(--text-secondary);
  font-family: var(--font-mono);
  font-size: 0.7rem;
  letter-spacing: 0.1em;
  padding: 0.5rem 1.5rem;
  cursor: pointer;
  transition: border-color 0.2s, color 0.2s;
}

.load-more-btn:hover:not(:disabled) { border-color: var(--cyan); color: var(--cyan); }
.load-more-btn:disabled { opacity: 0.5; cursor: not-allowed; }

.banner {
  display: flex;
  align-items: center;
  gap: 0.5rem;
  border-radius: 2px;
  padding: 0.6rem 0.75rem;
  font-family: var(--font-mono);
  font-size: 0.78rem;
  margin-bottom: 1rem;
}

.banner--error {
  background: rgba(255, 77, 106, 0.1);
  border: 1px solid rgba(255, 77, 106, 0.4);
  color: var(--red);
}

.blink { animation: blink 1s step-end infinite; }
@keyframes blink {
  0%, 100% { opacity: 1; }
  50%       { opacity: 0; }
}
</style>
