<template>
  <div class="page">
    <!-- Toast -->
    <Transition name="toast-slide">
      <div v-if="toast.visible" class="toast" :class="`toast--${toast.type}`">
        <span>{{ toast.message }}</span>
      </div>
    </Transition>

    <header class="top-bar">
      <div class="top-left">
        <button class="back-btn" @click="router.push('/')">&#8592; BACK</button>
        <span class="page-title">HARDWARE TYPES</span>
      </div>
      <button v-if="isAdmin" class="create-btn" @click="openCreate">+ NEW TYPE</button>
    </header>

    <main class="content">
      <div v-if="loadError" class="banner banner--error">
        <span>&#9888;</span> {{ loadError }}
      </div>

      <div v-if="loading" class="loading-row">LOADING<span class="blink">_</span></div>

      <table v-else class="data-table">
        <thead>
          <tr>
            <th>KEY</th>
            <th>NAME</th>
            <th>CREATED AT</th>
            <th>UPDATED AT</th>
            <th v-if="isAdmin">ACTIONS</th>
          </tr>
        </thead>
        <tbody>
          <tr v-if="items.length === 0">
            <td :colspan="isAdmin ? 5 : 4" class="empty-cell">No hardware types found.</td>
          </tr>
          <tr v-for="item in items" :key="item.key">
            <td class="key-cell">{{ item.key }}</td>
            <td>{{ item.name }}</td>
            <td class="dim">{{ formatDate(item.createdAt) }}</td>
            <td class="dim">{{ formatDate(item.updatedAt) }}</td>
            <td v-if="isAdmin">
              <div class="actions-cell">
                <button class="action-btn action-btn--edit" @click="openEdit(item)">EDIT</button>
                <button class="action-btn action-btn--delete" @click="confirmDelete(item)">DELETE</button>
              </div>
            </td>
          </tr>
        </tbody>
      </table>
    </main>

    <!-- Create / Edit modal -->
    <Transition name="modal-fade">
      <div v-if="modal.open" class="modal-backdrop" @click.self="closeModal">
        <div class="modal-card">
          <div class="modal-header">
            <span>{{ modal.mode === 'create' ? 'NEW HARDWARE TYPE' : 'EDIT HARDWARE TYPE' }}</span>
            <button class="modal-close" @click="closeModal">✕</button>
          </div>

          <form @submit.prevent="submitModal" novalidate>
            <div class="field">
              <label>KEY</label>
              <input
                v-model="modal.key"
                type="text"
                placeholder="e.g. TRAFFIC_LIGHT"
                :disabled="modal.mode === 'edit'"
                required
              />
            </div>
            <div class="field">
              <label>NAME</label>
              <input
                v-model="modal.name"
                type="text"
                placeholder="e.g. Traffic Light"
                required
              />
            </div>

            <Transition name="error-slide">
              <div v-if="modal.error" class="banner banner--error">
                <span>&#9888;</span> {{ modal.error }}
              </div>
            </Transition>

            <div class="modal-actions">
              <button type="button" class="cancel-btn" @click="closeModal" :disabled="modal.saving">
                CANCEL
              </button>
              <button type="submit" class="submit-btn" :disabled="modal.saving">
                <span v-if="!modal.saving">{{ modal.mode === 'create' ? 'CREATE' : 'SAVE' }}</span>
                <span v-else>SAVING<span class="blink">_</span></span>
              </button>
            </div>
          </form>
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
            Delete hardware type <strong>{{ deleteTarget.key }}</strong>?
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
import { defineComponent, ref, computed, onMounted, reactive } from 'vue'
import { useRouter } from 'vue-router'
import { hardwareTypes, type HardwareType } from '@/services/api'
import { getPayload } from '@/services/auth'

interface HardwareTypeExtended extends HardwareType {
  createdAt?: string
  updatedAt?: string
}

export default defineComponent({
  name: 'HardwareTypesView',
  setup() {
    const router = useRouter()
    const payload = getPayload()
    const isAdmin = computed(() => payload?.role === 'ADMIN')

    const items = ref<HardwareTypeExtended[]>([])
    const loading = ref(true)
    const loadError = ref('')

    const modal = reactive({
      open: false,
      mode: 'create' as 'create' | 'edit',
      key: '',
      name: '',
      error: '',
      saving: false,
    })

    const deleteTarget = ref<HardwareTypeExtended | null>(null)
    const deleteError = ref('')
    const deleting = ref(false)

    const toast = reactive({ visible: false, message: '', type: 'success' as 'success' | 'error' })
    let toastTimer: ReturnType<typeof setTimeout> | null = null

    function showToast(message: string, type: 'success' | 'error' = 'success') {
      if (toastTimer) clearTimeout(toastTimer)
      toast.message = message
      toast.type = type
      toast.visible = true
      toastTimer = setTimeout(() => { toast.visible = false }, 3000)
    }

    async function loadItems() {
      loading.value = true
      loadError.value = ''
      try {
        items.value = (await hardwareTypes.findAll()) as HardwareTypeExtended[]
      } catch (err: unknown) {
        loadError.value = err instanceof Error ? err.message : 'Failed to load hardware types'
      } finally {
        loading.value = false
      }
    }

    function openCreate() {
      modal.key = ''
      modal.name = ''
      modal.error = ''
      modal.mode = 'create'
      modal.open = true
    }

    function openEdit(item: HardwareTypeExtended) {
      modal.key = item.key
      modal.name = item.name
      modal.error = ''
      modal.mode = 'edit'
      modal.open = true
    }

    function closeModal() {
      modal.open = false
    }

    async function submitModal() {
      modal.error = ''
      if (!modal.key.trim() || !modal.name.trim()) {
        modal.error = 'Key and name are required.'
        return
      }
      modal.saving = true
      try {
        if (modal.mode === 'create') {
          await hardwareTypes.create({ key: modal.key.trim(), name: modal.name.trim() })
          showToast(`Hardware type "${modal.key.trim()}" aangemaakt`)
        } else {
          await hardwareTypes.update(modal.key, { name: modal.name.trim() })
          showToast(`Hardware type "${modal.key}" bijgewerkt`)
        }
        modal.open = false
        await loadItems()
      } catch (err: unknown) {
        modal.error = err instanceof Error ? err.message : 'Operation failed'
      } finally {
        modal.saving = false
      }
    }

    function confirmDelete(item: HardwareTypeExtended) {
      deleteError.value = ''
      deleteTarget.value = item
    }

    async function executeDelete() {
      if (!deleteTarget.value) return
      deleteError.value = ''
      deleting.value = true
      try {
        const deletedKey = deleteTarget.value.key
        await hardwareTypes.delete(deletedKey)
        deleteTarget.value = null
        showToast(`Hardware type "${deletedKey}" verwijderd`)
        await loadItems()
      } catch (err: unknown) {
        deleteError.value = err instanceof Error ? err.message : 'Delete failed'
      } finally {
        deleting.value = false
      }
    }

    function formatDate(val?: string) {
      if (!val) return '—'
      return new Date(val).toLocaleString('nl-NL', {
        dateStyle: 'short',
        timeStyle: 'short',
      })
    }

    onMounted(loadItems)

    return {
      router,
      isAdmin,
      items,
      loading,
      loadError,
      modal,
      deleteTarget,
      deleteError,
      deleting,
      toast,
      openCreate,
      openEdit,
      closeModal,
      submitModal,
      confirmDelete,
      executeDelete,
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

/* Top bar */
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

/* Content */
.content {
  flex: 1;
  padding: 2rem;
  max-width: 1000px;
  width: 100%;
  margin: 0 auto;
}

.loading-row {
  font-family: var(--font-mono);
  font-size: 0.8rem;
  color: var(--text-secondary);
  padding: 2rem 0;
}

/* Table */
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

.data-table tr:last-child td {
  border-bottom: none;
}

.data-table tbody tr:hover td {
  background: var(--bg-card-hover);
}

.key-cell {
  color: var(--cyan);
  font-weight: 700;
}

.dim {
  color: var(--text-secondary);
  font-size: 0.75rem;
}

.empty-cell {
  text-align: center;
  color: var(--text-secondary);
  padding: 2rem !important;
}

.actions-cell {
  display: flex;
  gap: 0.5rem;
}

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

.action-btn--edit {
  color: var(--cyan);
}
.action-btn--edit:hover {
  border-color: var(--cyan);
}

.action-btn--delete {
  color: var(--red);
}
.action-btn--delete:hover {
  border-color: var(--red);
}

/* Banners */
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

/* Modal backdrop */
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
  max-width: 440px;
  box-shadow: 0 0 60px rgba(0, 212, 255, 0.08), 0 20px 60px rgba(0, 0, 0, 0.5);
}

.modal-card--narrow {
  max-width: 360px;
}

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
.modal-close:hover {
  color: var(--red);
}

/* Form fields */
.field {
  margin-bottom: 1.1rem;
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

/* Modal actions */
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

.cancel-btn:disabled {
  opacity: 0.5;
  cursor: not-allowed;
}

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

.submit-btn:disabled {
  opacity: 0.6;
  cursor: not-allowed;
}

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

.delete-confirm-btn:disabled {
  opacity: 0.6;
  cursor: not-allowed;
}

.confirm-text {
  font-family: var(--font-mono);
  font-size: 0.8rem;
  color: var(--text-secondary);
  margin-bottom: 1rem;
  line-height: 1.6;
}

.confirm-text strong {
  color: var(--text-primary);
}

/* Transitions */
.modal-fade-enter-active,
.modal-fade-leave-active {
  transition: opacity 0.2s ease;
}
.modal-fade-enter-from,
.modal-fade-leave-to {
  opacity: 0;
}

.error-slide-enter-active,
.error-slide-leave-active {
  transition: opacity 0.2s, transform 0.2s;
}
.error-slide-enter-from,
.error-slide-leave-to {
  opacity: 0;
  transform: translateY(-5px);
}

.blink {
  animation: blink 1s step-end infinite;
}

@keyframes blink {
  0%, 100% { opacity: 1; }
  50% { opacity: 0; }
}

/* Toast */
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

.toast--error {
  background: rgba(255, 77, 106, 0.1);
  border: 1px solid rgba(255, 77, 106, 0.45);
  color: var(--red);
}

.toast-slide-enter-active,
.toast-slide-leave-active {
  transition: opacity 0.25s ease, transform 0.25s ease;
}
.toast-slide-enter-from,
.toast-slide-leave-to {
  opacity: 0;
  transform: translateY(10px);
}
</style>
