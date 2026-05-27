<template>
  <div class="page">
    <!-- Toast notification -->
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
              <input v-model="modal.name" type="text" placeholder="e.g. Traffic Light" required />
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

    <!-- Delete confirmation (reusable component) -->
    <ConfirmDeleteModal
      v-if="deleteTarget"
      :deleting="deleting"
      :error="deleteError"
      @confirm="executeDelete"
      @cancel="deleteTarget = null"
    >
      Delete hardware type <strong>{{ deleteTarget.key }}</strong>?
      This cannot be undone.
    </ConfirmDeleteModal>
  </div>
</template>

<script lang="ts">
import { defineComponent, ref, computed, onMounted, reactive } from 'vue'
import { useRouter } from 'vue-router'
import { hardwareTypes, type HardwareType } from '@/services/api'
import { getPayload } from '@/services/auth'
import { useToast } from '@/composables/useToast'
import { formatDate } from '@/utils/formatDate'
import ConfirmDeleteModal from '@/components/ConfirmDeleteModal.vue'

export default defineComponent({
  name: 'HardwareTypesView',
  components: { ConfirmDeleteModal },
  setup() {
    const router = useRouter()
    const payload = getPayload()
    const isAdmin = computed(() => payload?.role === 'ADMIN')
    const { toast, showToast } = useToast()

    const items = ref<HardwareType[]>([])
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

    const deleteTarget = ref<HardwareType | null>(null)
    const deleteError = ref('')
    const deleting = ref(false)

    async function loadItems() {
      loading.value = true
      loadError.value = ''
      try {
        items.value = await hardwareTypes.findAll()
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

    function openEdit(item: HardwareType) {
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

    function confirmDelete(item: HardwareType) {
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
/* View-specific overrides — shared styles live in src/assets/shared.css */
.content { max-width: 1000px; }
</style>
