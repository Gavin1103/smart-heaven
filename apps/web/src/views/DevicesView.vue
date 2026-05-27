<template>
  <div class="page">
    <!-- Toast -->
    <Transition name="toast-slide">
      <div v-if="toast.visible" class="toast toast--success">
        <span>{{ toast.message }}</span>
      </div>
    </Transition>

    <header class="top-bar">
      <div class="top-left">
        <button v-if="selectedDevice" class="back-btn" @click="closeLogs">&#8592; {{ selectedType!.key }}</button>
        <button v-else-if="selectedType" class="back-btn" @click="selectedType = null">&#8592; TYPES</button>
        <button v-else class="back-btn" @click="router.push('/')">&#8592; BACK</button>
        <span class="page-title">
          DEVICES
          <span v-if="selectedType" class="page-title-sub">/ {{ selectedType.key }}</span>
          <span v-if="selectedDevice" class="page-title-sub">/ {{ selectedDevice.code }}</span>
        </span>
      </div>
      <div class="top-right-actions">
        <template v-if="selectedDevice">
          <button class="refresh-btn" @click="loadLogs(true)" :disabled="loadingLogs">&#8635; REFRESH</button>
          <label class="auto-refresh-label">
            <input type="checkbox" v-model="autoRefresh" />
            AUTO
          </label>
        </template>
        <template v-else>
          <button v-if="selectedType" class="refresh-btn" @click="refreshStates" :disabled="refreshing">
            <span v-if="!refreshing">&#8635; REFRESH STATE</span>
            <span v-else>REFRESHING<span class="blink">_</span></span>
          </button>
          <button v-if="isAdmin && selectedType" class="create-btn" @click="openCreate">+ NEW DEVICE</button>
        </template>
      </div>
    </header>

    <main class="content">
      <div v-if="loadError" class="banner banner--error">
        <span>&#9888;</span> {{ loadError }}
      </div>

      <div v-if="loading" class="loading-row">LOADING<span class="blink">_</span></div>

      <!-- Step 3: logs for selected device -->
      <template v-if="selectedDevice">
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
              <td class="dim">{{ formatLogDate(log.createdAt) }}</td>
              <td>
                <span class="level-badge" :class="`level-badge--${(log.level ?? 'info').toLowerCase()}`">
                  {{ log.level }}
                </span>
              </td>
              <td class="dim event-cell">{{ log.eventType }}</td>
              <td class="message-cell">{{ log.message }}</td>
            </tr>
          </tbody>
        </table>

        <div v-if="!loadingLogs && hasMore" class="load-more-row">
          <button class="load-more-btn" @click="loadMoreLogs" :disabled="loadingMore">
            <span v-if="!loadingMore">LOAD MORE</span>
            <span v-else>LOADING<span class="blink">_</span></span>
          </button>
        </div>
      </template>

      <!-- Step 1: hardware type picker -->
      <template v-else-if="!selectedType">
        <div class="section-label">SELECT HARDWARE TYPE</div>
        <div v-if="hardwareTypeOptions.length === 0" class="empty-hint">
          No hardware types found.
        </div>
        <div class="type-grid">
          <button
            v-for="ht in hardwareTypeOptions"
            :key="ht.key"
            class="type-card"
            @click="selectedType = ht"
          >
            <span class="type-card-key">{{ ht.key }}</span>
            <span class="type-card-name">{{ ht.name }}</span>
            <span class="type-card-count">{{ deviceCountFor(ht.key) }} device{{ deviceCountFor(ht.key) !== 1 ? 's' : '' }}</span>
          </button>
        </div>
      </template>

      <!-- Step 2: device table for selected type -->
      <template v-else>
        <table class="data-table">
          <thead>
            <tr>
              <th>ID</th>
              <th>CODE</th>
              <th>NAME</th>
              <th>STATUS</th>
              <th>STATE</th>
              <th>API KEY</th>
              <th>LOCATION</th>
              <th>LAST SEEN</th>
              <th>ACTIONS</th>
            </tr>
          </thead>
          <tbody>
            <tr v-if="filteredDevices.length === 0">
              <td colspan="9" class="empty-cell">No devices for this hardware type.</td>
            </tr>
            <tr v-for="item in filteredDevices" :key="item.id">
              <td class="dim">#{{ item.id }}</td>
              <td class="key-cell">{{ item.code }}</td>
              <td>{{ item.name }}</td>
              <td>
                <span class="status-badge" :class="`status-badge--${(item.status ?? 'OFFLINE').toLowerCase()}`">
                  {{ item.status ?? 'OFFLINE' }}
                </span>
              </td>
              <td>
                <div v-if="stateMap[item.id]" class="state-cell">
                  <span class="state-value">{{ stateMap[item.id].state }}</span>
                  <span v-if="stateMap[item.id].statusMessage" class="state-msg">{{ stateMap[item.id].statusMessage }}</span>
                </div>
                <span v-else class="dim">—</span>
              </td>
              <td>
                <span class="apikey-badge" :class="item.hasApiKey ? 'apikey-badge--set' : 'apikey-badge--none'">
                  {{ item.hasApiKey ? 'SET' : 'NONE' }}
                </span>
              </td>
              <td class="dim">{{ item.locationName ?? '—' }}</td>
              <td class="dim">{{ formatDate(item.lastSeenAt) }}</td>
              <td>
                <div class="actions-cell">
                  <button class="action-btn action-btn--logs" @click="openLogs(item)">LOGS</button>
                  <template v-if="isAdmin">
                    <button class="action-btn action-btn--edit" @click="openEdit(item)">EDIT</button>
                    <button class="action-btn action-btn--key" @click="openApiKey(item)">API KEY</button>
                    <button class="action-btn action-btn--delete" @click="confirmDelete(item)">DELETE</button>
                  </template>
                </div>
              </td>
            </tr>
          </tbody>
        </table>
      </template>
    </main>

    <!-- Create / Edit modal -->
    <Transition name="modal-fade">
      <div v-if="modal.open" class="modal-backdrop" @click.self="closeModal">
        <div class="modal-card">
          <div class="modal-header">
            <span>{{ modal.mode === 'create' ? 'NEW DEVICE' : 'EDIT DEVICE' }}</span>
            <button class="modal-close" @click="closeModal">✕</button>
          </div>

          <form @submit.prevent="submitModal" novalidate>
            <div class="field">
              <label>NAME *</label>
              <input v-model="modal.name" type="text" placeholder="e.g. Bridge - Tile 1" required />
            </div>
            <template v-if="modal.mode === 'create'">
              <div class="field">
                <label>CODE *</label>
                <input v-model="modal.code" type="text" placeholder="e.g. B-T1" required />
              </div>
              <div class="field">
                <label>HARDWARE TYPE</label>
                <input :value="selectedType!.key + ' — ' + selectedType!.name" disabled />
              </div>
            </template>
            <div class="field">
              <label>LOCATION</label>
              <input v-model="modal.locationName" type="text" placeholder="e.g. Bridge tile 1" />
            </div>
            <div class="field">
              <label>DESCRIPTION</label>
              <input v-model="modal.description" type="text" placeholder="e.g. bridge on tile 1" />
            </div>

            <Transition name="error-slide">
              <div v-if="modal.error" class="banner banner--error">
                <span>&#9888;</span> {{ modal.error }}
              </div>
            </Transition>

            <div class="modal-actions">
              <button type="button" class="cancel-btn" @click="closeModal" :disabled="modal.saving">CANCEL</button>
              <button type="submit" class="submit-btn" :disabled="modal.saving">
                <span v-if="!modal.saving">{{ modal.mode === 'create' ? 'CREATE' : 'SAVE' }}</span>
                <span v-else>SAVING<span class="blink">_</span></span>
              </button>
            </div>
          </form>
        </div>
      </div>
    </Transition>

    <!-- API key modals -->
    <Transition name="modal-fade">
      <div v-if="apiKey.confirmTarget" class="modal-backdrop" @click.self="apiKey.confirmTarget = null">
        <div class="modal-card modal-card--narrow">
          <div class="modal-header">
            <span>GENERATE API KEY</span>
            <button class="modal-close" @click="apiKey.confirmTarget = null">✕</button>
          </div>
          <p class="confirm-text">
            Generate a new API key for <strong>{{ apiKey.confirmTarget.code }}</strong>?
            Any existing key will be <span class="warn">immediately invalidated</span>.
          </p>
          <Transition name="error-slide">
            <div v-if="apiKey.error" class="banner banner--error">
              <span>&#9888;</span> {{ apiKey.error }}
            </div>
          </Transition>
          <div class="modal-actions">
            <button class="cancel-btn" @click="apiKey.confirmTarget = null" :disabled="apiKey.generating">CANCEL</button>
            <button class="submit-btn" @click="executeGenerateApiKey" :disabled="apiKey.generating">
              <span v-if="!apiKey.generating">GENERATE</span>
              <span v-else>GENERATING<span class="blink">_</span></span>
            </button>
          </div>
        </div>
      </div>
    </Transition>

    <Transition name="modal-fade">
      <div v-if="apiKey.result" class="modal-backdrop">
        <div class="modal-card">
          <div class="modal-header">
            <span>API KEY GENERATED</span>
          </div>
          <div class="apikey-warning">
            &#9888; Store this key securely — it cannot be retrieved again.
          </div>
          <div class="apikey-box">
            <span class="apikey-value">{{ apiKey.result }}</span>
            <button class="copy-btn" @click="copyApiKey" :class="{ 'copy-btn--copied': apiKey.copied }">
              {{ apiKey.copied ? 'COPIED' : 'COPY' }}
            </button>
          </div>
          <div class="modal-actions">
            <button class="submit-btn" @click="apiKey.result = ''">DONE</button>
          </div>
        </div>
      </div>
    </Transition>

    <!-- Delete confirmation modal -->
    <Transition name="modal-fade">
      <div v-if="deleteTarget" class="modal-backdrop" @click.self="deleteTarget = null">
        <div class="modal-card modal-card--narrow">
          <div class="modal-header">
            <span>CONFIRM DELETE</span>
            <button class="modal-close" @click="deleteTarget = null">✕</button>
          </div>
          <p class="confirm-text">
            Delete device <strong>{{ deleteTarget.code }}</strong> — {{ deleteTarget.name }}?
            This cannot be undone.
          </p>
          <Transition name="error-slide">
            <div v-if="deleteError" class="banner banner--error">
              <span>&#9888;</span> {{ deleteError }}
            </div>
          </Transition>
          <div class="modal-actions">
            <button class="cancel-btn" @click="deleteTarget = null" :disabled="deleting">CANCEL</button>
            <button class="delete-confirm-btn" @click="executeDelete" :disabled="deleting">
              <span v-if="!deleting">DELETE</span>
              <span v-else>DELETING<span class="blink">_</span></span>
            </button>
          </div>
        </div>
      </div>
    </Transition>
  </div>
</template>

<script lang="ts">
import { defineComponent, ref, computed, onMounted, onUnmounted, reactive, watch } from 'vue'
import { useRouter } from 'vue-router'
import { devices, hardwareTypes, deviceState, logs, type Device, type HardwareType, type DeviceState, type LogEntry } from '@/services/api'
import { getPayload } from '@/services/auth'

interface DeviceExtended extends Device {
  description?: string | null
  locationName?: string | null
  status?: string
  lastSeenAt?: string | null
  hardwareType?: HardwareType
}

export default defineComponent({
  name: 'DevicesView',
  setup() {
    const router = useRouter()
    const payload = getPayload()
    const isAdmin = computed(() => payload?.role === 'ADMIN')

    const allDevices = ref<DeviceExtended[]>([])
    const hardwareTypeOptions = ref<HardwareType[]>([])
    const stateMap = ref<Record<number, DeviceState>>({})
    const selectedType = ref<HardwareType | null>(null)
    const loading = ref(true)
    const loadError = ref('')
    const refreshing = ref(false)

    const filteredDevices = computed(() =>
      selectedType.value
        ? allDevices.value.filter(
            (d) =>
              (d.hardwareType?.key ?? d.hardwareTypeKey) === selectedType.value!.key,
          )
        : [],
    )

    function deviceCountFor(key: string) {
      return allDevices.value.filter(
        (d) => (d.hardwareType?.key ?? d.hardwareTypeKey) === key,
      ).length
    }

    const modal = reactive({
      open: false,
      mode: 'create' as 'create' | 'edit',
      id: 0,
      name: '',
      code: '',
      locationName: '',
      description: '',
      error: '',
      saving: false,
    })

    const deleteTarget = ref<DeviceExtended | null>(null)
    const deleteError = ref('')
    const deleting = ref(false)

    const apiKey = reactive({
      confirmTarget: null as DeviceExtended | null,
      generating: false,
      error: '',
      result: '',
      copied: false,
    })

    function openApiKey(item: DeviceExtended) {
      apiKey.confirmTarget = item
      apiKey.error = ''
      apiKey.result = ''
    }

    async function executeGenerateApiKey() {
      if (!apiKey.confirmTarget) return
      apiKey.error = ''
      apiKey.generating = true
      try {
        const targetId = apiKey.confirmTarget.id
        const res = await devices.generateApiKey(targetId)
        const device = allDevices.value.find((d) => d.id === targetId)
        if (device) device.hasApiKey = true
        apiKey.confirmTarget = null
        apiKey.result = res.apiKey
        apiKey.copied = false
      } catch (err: unknown) {
        apiKey.error = err instanceof Error ? err.message : 'Failed to generate API key'
      } finally {
        apiKey.generating = false
      }
    }

    async function copyApiKey() {
      await navigator.clipboard.writeText(apiKey.result)
      apiKey.copied = true
      setTimeout(() => { apiKey.copied = false }, 2000)
    }

    const toast = reactive({ visible: false, message: '' })
    let toastTimer: ReturnType<typeof setTimeout> | null = null

    function showToast(message: string) {
      if (toastTimer) clearTimeout(toastTimer)
      toast.message = message
      toast.visible = true
      toastTimer = setTimeout(() => { toast.visible = false }, 3000)
    }

    async function loadAll() {
      loading.value = true
      loadError.value = ''
      try {
        const [devList, htList] = await Promise.all([
          devices.findAll() as Promise<DeviceExtended[]>,
          hardwareTypes.findAll(),
        ])
        allDevices.value = devList
        hardwareTypeOptions.value = htList
      } catch (err: unknown) {
        loadError.value = err instanceof Error ? err.message : 'Failed to load data'
      } finally {
        loading.value = false
      }
    }

    async function refreshStates() {
      const targets = filteredDevices.value
      if (targets.length === 0) return
      refreshing.value = true
      try {
        const states = await deviceState.getByDeviceIds(targets.map((d) => d.id))
        const map: Record<number, DeviceState> = { ...stateMap.value }
        states.forEach((s) => { map[s.deviceId] = s })
        stateMap.value = map
      } finally {
        refreshing.value = false
      }
    }

    watch(selectedType, (type) => {
      if (type) refreshStates()
    })

    function openCreate() {
      modal.id = 0
      modal.name = ''
      modal.code = ''
      modal.locationName = ''
      modal.description = ''
      modal.error = ''
      modal.mode = 'create'
      modal.open = true
    }

    function openEdit(item: DeviceExtended) {
      modal.id = item.id
      modal.name = item.name
      modal.code = item.code
      modal.locationName = item.locationName ?? ''
      modal.description = (item.description as string | null | undefined) ?? ''
      modal.error = ''
      modal.mode = 'edit'
      modal.open = true
    }

    function closeModal() {
      modal.open = false
    }

    async function submitModal() {
      modal.error = ''
      if (!modal.name.trim()) {
        modal.error = 'Name is required.'
        return
      }
      if (modal.mode === 'create' && !modal.code.trim()) {
        modal.error = 'Code is required.'
        return
      }
      modal.saving = true
      try {
        if (modal.mode === 'create') {
          await devices.create({
            name: modal.name.trim(),
            code: modal.code.trim(),
            hardwareTypeKey: selectedType.value!.key,
            ...(modal.locationName.trim() ? { locationName: modal.locationName.trim() } : {}),
            ...(modal.description.trim() ? { description: modal.description.trim() } : {}),
          })
          showToast(`Device "${modal.code.trim()}" aangemaakt`)
        } else {
          await devices.update(modal.id, {
            name: modal.name.trim(),
            locationName: modal.locationName.trim() || null,
            description: modal.description.trim() || null,
          })
          showToast(`Device "${modal.code}" bijgewerkt`)
        }
        modal.open = false
        await loadAll()
      } catch (err: unknown) {
        modal.error = err instanceof Error ? err.message : 'Operation failed'
      } finally {
        modal.saving = false
      }
    }

    function confirmDelete(item: DeviceExtended) {
      deleteError.value = ''
      deleteTarget.value = item
    }

    async function executeDelete() {
      if (!deleteTarget.value) return
      deleteError.value = ''
      deleting.value = true
      try {
        const label = deleteTarget.value.code
        await devices.delete(deleteTarget.value.id)
        deleteTarget.value = null
        showToast(`Device "${label}" verwijderd`)
        await loadAll()
      } catch (err: unknown) {
        deleteError.value = err instanceof Error ? err.message : 'Delete failed'
      } finally {
        deleting.value = false
      }
    }

    function formatDate(val?: string | null) {
      if (!val) return '—'
      return new Date(val).toLocaleString('nl-NL', { dateStyle: 'short', timeStyle: 'short' })
    }

    // Logs
    const LOG_PAGE_SIZE = 50
    const selectedDevice = ref<DeviceExtended | null>(null)
    const logEntries = ref<LogEntry[]>([])
    const logPage = ref(1)
    const hasMore = ref(false)
    const levelFilter = ref('ALL')
    const autoRefresh = ref(false)
    const loadingLogs = ref(false)
    const loadingMore = ref(false)
    let refreshTimer: ReturnType<typeof setInterval> | null = null

    const filteredLogs = computed(() =>
      levelFilter.value === 'ALL'
        ? logEntries.value
        : logEntries.value.filter((l) => l.level === levelFilter.value),
    )

    function openLogs(item: DeviceExtended) {
      selectedDevice.value = item
      levelFilter.value = 'ALL'
      logPage.value = 1
      logEntries.value = []
      loadLogs(true)
    }

    function closeLogs() {
      stopAutoRefresh()
      autoRefresh.value = false
      selectedDevice.value = null
      logEntries.value = []
    }

    async function loadLogs(reset = false) {
      if (!selectedDevice.value) return
      if (reset) { logPage.value = 1; logEntries.value = [] }
      loadingLogs.value = true
      try {
        const result = await logs.findMany({ deviceId: selectedDevice.value.id, page: logPage.value, limit: LOG_PAGE_SIZE })
        if (reset) {
          logEntries.value = result
        } else {
          logEntries.value.push(...result)
        }
        hasMore.value = result.length === LOG_PAGE_SIZE
      } catch {
        // silently ignore
      } finally {
        loadingLogs.value = false
      }
    }

    async function loadMoreLogs() {
      if (!selectedDevice.value || loadingMore.value) return
      loadingMore.value = true
      logPage.value++
      try {
        const result = await logs.findMany({ deviceId: selectedDevice.value.id, page: logPage.value, limit: LOG_PAGE_SIZE })
        logEntries.value.push(...result)
        hasMore.value = result.length === LOG_PAGE_SIZE
      } catch {
        logPage.value--
      } finally {
        loadingMore.value = false
      }
    }

    function startAutoRefresh() {
      refreshTimer = setInterval(() => loadLogs(true), 10000)
    }

    function stopAutoRefresh() {
      if (refreshTimer) { clearInterval(refreshTimer); refreshTimer = null }
    }

    watch(autoRefresh, (val) => { val ? startAutoRefresh() : stopAutoRefresh() })

    function formatLogDate(val: string) {
      return new Date(val).toLocaleString('nl-NL', { dateStyle: 'short', timeStyle: 'medium' })
    }

    onMounted(loadAll)
    onUnmounted(stopAutoRefresh)

    return {
      router,
      isAdmin,
      hardwareTypeOptions,
      stateMap,
      refreshing,
      refreshStates,
      selectedType,
      filteredDevices,
      deviceCountFor,
      loading,
      loadError,
      modal,
      deleteTarget,
      deleteError,
      deleting,
      apiKey,
      openApiKey,
      executeGenerateApiKey,
      copyApiKey,
      toast,
      openCreate,
      openEdit,
      closeModal,
      submitModal,
      confirmDelete,
      executeDelete,
      formatDate,
      selectedDevice,
      logEntries,
      filteredLogs,
      hasMore,
      levelFilter,
      autoRefresh,
      loadingLogs,
      loadingMore,
      openLogs,
      closeLogs,
      loadLogs,
      loadMoreLogs,
      formatLogDate,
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

.back-btn:hover {
  border-color: var(--cyan);
  color: var(--cyan);
}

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

.top-right-actions {
  display: flex;
  align-items: center;
  gap: 0.6rem;
}

.refresh-btn {
  background: transparent;
  border: 1px solid var(--border);
  border-radius: 2px;
  color: var(--text-secondary);
  font-family: var(--font-mono);
  font-size: 0.7rem;
  letter-spacing: 0.1em;
  padding: 0.4rem 0.9rem;
  cursor: pointer;
  transition: border-color 0.2s, color 0.2s;
}

.refresh-btn:hover:not(:disabled) {
  border-color: var(--cyan);
  color: var(--cyan);
}

.refresh-btn:disabled {
  opacity: 0.5;
  cursor: not-allowed;
}

.create-btn {
  background: linear-gradient(135deg, rgba(0, 212, 255, 0.15), rgba(0, 102, 255, 0.15));
  border: 1px solid var(--border-strong);
  border-radius: 2px;
  color: var(--cyan);
  font-family: var(--font-mono);
  font-size: 0.7rem;
  font-weight: 700;
  letter-spacing: 0.1em;
  padding: 0.4rem 0.9rem;
  cursor: pointer;
  transition: background 0.2s, box-shadow 0.2s;
}

.create-btn:hover {
  background: linear-gradient(135deg, rgba(0, 212, 255, 0.25), rgba(0, 102, 255, 0.25));
  box-shadow: 0 0 16px rgba(0, 212, 255, 0.2);
}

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

/* Hardware type picker */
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

.type-card-count {
  font-family: var(--font-mono);
  font-size: 0.7rem;
  color: var(--text-secondary);
  margin-top: 0.25rem;
}

/* Device table */
.data-table {
  width: 100%;
  border-collapse: collapse;
  font-family: var(--font-mono);
  font-size: 0.8rem;
}

.data-table th {
  text-align: left;
  font-size: 0.65rem;
  letter-spacing: 0.12em;
  color: var(--text-secondary);
  border-bottom: 1px solid var(--border);
  padding: 0.5rem 0.75rem;
}

.data-table td {
  padding: 0.65rem 0.75rem;
  border-bottom: 1px solid var(--border);
  color: var(--text-primary);
  vertical-align: middle;
}

.data-table tr:last-child td { border-bottom: none; }
.data-table tbody tr:hover td { background: var(--bg-card-hover); }

.key-cell { color: var(--cyan); font-weight: 700; }
.dim { color: var(--text-secondary); font-size: 0.75rem; }

.empty-cell {
  text-align: center;
  color: var(--text-secondary);
  padding: 2rem !important;
}

.status-badge {
  font-size: 0.6rem;
  letter-spacing: 0.1em;
  padding: 0.2rem 0.5rem;
  border-radius: 2px;
  border: 1px solid currentColor;
}

.status-badge--online      { color: var(--green); }
.status-badge--offline     { color: var(--text-secondary); }
.status-badge--maintenance { color: #f0a500; }
.status-badge--error       { color: var(--red); }

.state-cell {
  display: inline-flex;
  flex-direction: column;
  gap: 0.15rem;
}

.state-value {
  font-family: var(--font-mono);
  font-size: 0.75rem;
  color: var(--text-primary);
  font-weight: 600;
}

.state-msg {
  font-family: var(--font-mono);
  font-size: 0.65rem;
  color: var(--text-secondary);
}

.apikey-badge {
  font-size: 0.6rem;
  letter-spacing: 0.1em;
  padding: 0.2rem 0.5rem;
  border-radius: 2px;
  border: 1px solid currentColor;
}

.apikey-badge--set  { color: var(--green); }
.apikey-badge--none { color: var(--text-secondary); }

.actions-cell { display: flex; gap: 0.5rem; }

.action-btn {
  background: transparent;
  border: 1px solid var(--border);
  border-radius: 2px;
  font-family: var(--font-mono);
  font-size: 0.6rem;
  letter-spacing: 0.1em;
  padding: 0.25rem 0.55rem;
  cursor: pointer;
  transition: border-color 0.2s, color 0.2s;
}

.action-btn--logs   { color: var(--text-secondary); }
.action-btn--logs:hover { border-color: var(--text-secondary); color: var(--text-primary); }
.action-btn--edit   { color: var(--cyan); }
.action-btn--edit:hover { border-color: var(--cyan); }
.action-btn--key    { color: #f0a500; }
.action-btn--key:hover { border-color: #f0a500; }
.action-btn--delete { color: var(--red); }
.action-btn--delete:hover { border-color: var(--red); }

/* Shared */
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

.modal-backdrop {
  position: fixed;
  inset: 0;
  background: rgba(0, 0, 0, 0.65);
  display: flex;
  align-items: center;
  justify-content: center;
  z-index: 100;
  padding: 1rem;
}

.modal-card {
  background: var(--bg-card);
  border: 1px solid var(--border-strong);
  border-radius: 4px;
  padding: 1.75rem;
  width: 100%;
  max-width: 460px;
  box-shadow: 0 0 60px rgba(0, 212, 255, 0.08), 0 20px 60px rgba(0, 0, 0, 0.5);
}

.modal-card--narrow { max-width: 360px; }

.modal-header {
  display: flex;
  align-items: center;
  justify-content: space-between;
  margin-bottom: 1.5rem;
  font-family: var(--font-mono);
  font-size: 0.8rem;
  font-weight: 700;
  letter-spacing: 0.12em;
  color: var(--cyan);
}

.modal-close {
  background: transparent;
  border: none;
  color: var(--text-secondary);
  font-size: 0.85rem;
  cursor: pointer;
  padding: 0.1rem 0.3rem;
  transition: color 0.2s;
}
.modal-close:hover { color: var(--red); }

.field { margin-bottom: 1.1rem; }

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
  padding: 0.6rem 0.75rem;
  color: var(--text-primary);
  font-size: 0.85rem;
  font-family: var(--font-mono);
  outline: none;
  transition: border-color 0.2s, box-shadow 0.2s;
  box-sizing: border-box;
}

.field input:focus {
  border-color: var(--cyan);
  box-shadow: 0 0 0 2px rgba(0, 212, 255, 0.12);
}

.field input:disabled {
  opacity: 0.5;
  cursor: not-allowed;
}

.modal-actions {
  display: flex;
  justify-content: flex-end;
  gap: 0.75rem;
  margin-top: 1.25rem;
}

.cancel-btn {
  background: transparent;
  border: 1px solid var(--border);
  border-radius: 2px;
  color: var(--text-secondary);
  font-family: var(--font-mono);
  font-size: 0.7rem;
  letter-spacing: 0.1em;
  padding: 0.45rem 0.9rem;
  cursor: pointer;
  transition: border-color 0.2s, color 0.2s;
}

.cancel-btn:hover:not(:disabled) {
  border-color: var(--border-strong);
  color: var(--text-primary);
}

.cancel-btn:disabled { opacity: 0.5; cursor: not-allowed; }

.submit-btn {
  background: linear-gradient(135deg, rgba(0, 212, 255, 0.15), rgba(0, 102, 255, 0.15));
  border: 1px solid var(--border-strong);
  border-radius: 2px;
  color: var(--cyan);
  font-family: var(--font-mono);
  font-size: 0.7rem;
  font-weight: 700;
  letter-spacing: 0.1em;
  padding: 0.45rem 0.9rem;
  cursor: pointer;
  transition: background 0.2s, box-shadow 0.2s;
}

.submit-btn:hover:not(:disabled) {
  background: linear-gradient(135deg, rgba(0, 212, 255, 0.25), rgba(0, 102, 255, 0.25));
  box-shadow: 0 0 14px rgba(0, 212, 255, 0.2);
}

.submit-btn:disabled { opacity: 0.6; cursor: not-allowed; }

.delete-confirm-btn {
  background: rgba(255, 77, 106, 0.12);
  border: 1px solid rgba(255, 77, 106, 0.5);
  border-radius: 2px;
  color: var(--red);
  font-family: var(--font-mono);
  font-size: 0.7rem;
  font-weight: 700;
  letter-spacing: 0.1em;
  padding: 0.45rem 0.9rem;
  cursor: pointer;
  transition: background 0.2s, box-shadow 0.2s;
}

.delete-confirm-btn:hover:not(:disabled) {
  background: rgba(255, 77, 106, 0.22);
  box-shadow: 0 0 14px rgba(255, 77, 106, 0.2);
}

.delete-confirm-btn:disabled { opacity: 0.6; cursor: not-allowed; }

.confirm-text {
  font-family: var(--font-mono);
  font-size: 0.8rem;
  color: var(--text-secondary);
  margin-bottom: 1rem;
  line-height: 1.6;
}

.confirm-text strong { color: var(--text-primary); }
.warn { color: #f0a500; }

.apikey-warning {
  background: rgba(240, 165, 0, 0.08);
  border: 1px solid rgba(240, 165, 0, 0.4);
  border-radius: 2px;
  padding: 0.6rem 0.75rem;
  font-family: var(--font-mono);
  font-size: 0.75rem;
  color: #f0a500;
  margin-bottom: 1rem;
}

.apikey-box {
  display: flex;
  align-items: center;
  gap: 0.75rem;
  background: rgba(0, 0, 0, 0.3);
  border: 1px solid var(--border);
  border-radius: 2px;
  padding: 0.65rem 0.75rem;
  margin-bottom: 0.5rem;
}

.apikey-value {
  flex: 1;
  font-family: var(--font-mono);
  font-size: 0.72rem;
  color: var(--cyan);
  word-break: break-all;
}

.copy-btn {
  flex-shrink: 0;
  background: transparent;
  border: 1px solid var(--border);
  border-radius: 2px;
  color: var(--text-secondary);
  font-family: var(--font-mono);
  font-size: 0.6rem;
  letter-spacing: 0.1em;
  padding: 0.25rem 0.6rem;
  cursor: pointer;
  transition: border-color 0.2s, color 0.2s;
}

.copy-btn:hover { border-color: var(--cyan); color: var(--cyan); }

.copy-btn--copied {
  border-color: var(--green) !important;
  color: var(--green) !important;
}

.modal-fade-enter-active,
.modal-fade-leave-active { transition: opacity 0.2s ease; }
.modal-fade-enter-from,
.modal-fade-leave-to { opacity: 0; }

.error-slide-enter-active,
.error-slide-leave-active { transition: opacity 0.2s, transform 0.2s; }
.error-slide-enter-from,
.error-slide-leave-to { opacity: 0; transform: translateY(-5px); }

.toast {
  position: fixed;
  bottom: 1.75rem;
  right: 1.75rem;
  z-index: 200;
  font-family: var(--font-mono);
  font-size: 0.78rem;
  letter-spacing: 0.06em;
  padding: 0.7rem 1.1rem;
  border-radius: 3px;
  pointer-events: none;
}

.toast--success {
  background: rgba(0, 255, 136, 0.1);
  border: 1px solid rgba(0, 255, 136, 0.45);
  color: var(--green);
  box-shadow: 0 0 20px rgba(0, 255, 136, 0.12);
}

.toast-slide-enter-active,
.toast-slide-leave-active { transition: opacity 0.25s ease, transform 0.25s ease; }
.toast-slide-enter-from,
.toast-slide-leave-to { opacity: 0; transform: translateY(10px); }

.blink { animation: blink 1s step-end infinite; }
@keyframes blink {
  0%, 100% { opacity: 1; }
  50% { opacity: 0; }
}

/* Log toolbar */
.log-toolbar {
  display: flex;
  align-items: center;
  justify-content: space-between;
  margin-bottom: 1.25rem;
}

.level-filters { display: flex; gap: 0.4rem; }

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

.event-cell { white-space: nowrap; }
.message-cell { color: var(--text-primary); word-break: break-word; }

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
</style>
