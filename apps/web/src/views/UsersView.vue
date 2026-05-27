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
        <span class="page-title">USERS</span>
      </div>
      <button v-if="isAdmin" class="create-btn" @click="openCreate">+ NEW USER</button>
    </header>

    <main class="content">
      <div v-if="loadError" class="banner banner--error">
        <span>&#9888;</span> {{ loadError }}
      </div>

      <div v-if="loading" class="loading-row">LOADING<span class="blink">_</span></div>

      <table v-else class="data-table">
        <thead>
          <tr>
            <th>ID</th>
            <th>EMAIL</th>
            <th>FIRST NAME</th>
            <th>LAST NAME</th>
            <th v-if="isAdmin">ACTIONS</th>
          </tr>
        </thead>
        <tbody>
          <tr v-if="items.length === 0">
            <td :colspan="isAdmin ? 5 : 4" class="empty-cell">No users found.</td>
          </tr>
          <tr v-for="item in items" :key="item.id">
            <td class="dim">#{{ item.id }}</td>
            <td class="key-cell">{{ item.email }}</td>
            <td>{{ item.firstName }}</td>
            <td>{{ item.lastName }}</td>
            <td v-if="isAdmin">
              <div class="actions-cell">
                <button class="action-btn action-btn--edit" @click="openEdit(item)">EDIT</button>
                <button
                  class="action-btn action-btn--delete"
                  :disabled="item.id === currentUserId"
                  @click="confirmDelete(item)"
                >DELETE</button>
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
            <span>{{ modal.mode === 'create' ? 'NEW USER' : 'EDIT USER' }}</span>
            <button class="modal-close" @click="closeModal">✕</button>
          </div>

          <form @submit.prevent="submitModal" novalidate>
            <template v-if="modal.mode === 'create'">
              <div class="field">
                <label>EMAIL *</label>
                <input v-model="modal.email" type="email" placeholder="user@domain.com" required />
              </div>
              <div class="field">
                <label>PASSWORD *</label>
                <input v-model="modal.password" type="password" placeholder="min. 6 characters" required />
              </div>
            </template>
            <div class="field">
              <label>FIRST NAME *</label>
              <input v-model="modal.firstName" type="text" placeholder="John" required />
            </div>
            <div class="field">
              <label>LAST NAME *</label>
              <input v-model="modal.lastName" type="text" placeholder="Doe" required />
            </div>
            <template v-if="modal.mode === 'edit'">
              <div class="field">
                <label>NEW PASSWORD <span class="optional">(optional)</span></label>
                <input v-model="modal.password" type="password" placeholder="Leave blank to keep current" />
              </div>
            </template>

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

    <!-- Delete confirmation (reusable component) -->
    <ConfirmDeleteModal
      v-if="deleteTarget"
      :deleting="deleting"
      :error="deleteError"
      @confirm="executeDelete"
      @cancel="deleteTarget = null"
    >
      Delete user <strong>{{ deleteTarget.email }}</strong>?
      This cannot be undone.
    </ConfirmDeleteModal>
  </div>
</template>

<script lang="ts">
import { defineComponent, ref, computed, onMounted, reactive } from 'vue'
import { useRouter } from 'vue-router'
import { users, type User } from '@/services/api'
import { getPayload } from '@/services/auth'
import { useToast } from '@/composables/useToast'
import ConfirmDeleteModal from '@/components/ConfirmDeleteModal.vue'

export default defineComponent({
  name: 'UsersView',
  components: { ConfirmDeleteModal },
  setup() {
    const router = useRouter()
    const payload = getPayload()
    const isAdmin = computed(() => payload?.role === 'ADMIN')
    // payload.sub holds the user's numeric ID as a string
    const currentUserId = computed(() => (payload?.sub ? Number(payload.sub) : null))
    const { toast, showToast } = useToast()

    const items = ref<User[]>([])
    const loading = ref(true)
    const loadError = ref('')

    const modal = reactive({
      open: false,
      mode: 'create' as 'create' | 'edit',
      id: 0,
      email: '',
      password: '',
      firstName: '',
      lastName: '',
      error: '',
      saving: false,
    })

    const deleteTarget = ref<User | null>(null)
    const deleteError = ref('')
    const deleting = ref(false)

    async function loadItems() {
      loading.value = true
      loadError.value = ''
      try {
        items.value = await users.findAll()
      } catch (err: unknown) {
        loadError.value = err instanceof Error ? err.message : 'Failed to load users'
      } finally {
        loading.value = false
      }
    }

    function openCreate() {
      modal.id = 0
      modal.email = ''
      modal.password = ''
      modal.firstName = ''
      modal.lastName = ''
      modal.error = ''
      modal.mode = 'create'
      modal.open = true
    }

    function openEdit(item: User) {
      modal.id = item.id
      modal.email = item.email
      modal.password = ''
      modal.firstName = item.firstName
      modal.lastName = item.lastName
      modal.error = ''
      modal.mode = 'edit'
      modal.open = true
    }

    function closeModal() {
      modal.open = false
    }

    async function submitModal() {
      modal.error = ''
      if (!modal.firstName.trim() || !modal.lastName.trim()) {
        modal.error = 'First name and last name are required.'
        return
      }
      if (modal.mode === 'create' && (!modal.email.trim() || !modal.password)) {
        modal.error = 'Email and password are required.'
        return
      }
      modal.saving = true
      try {
        if (modal.mode === 'create') {
          await users.create({
            email: modal.email.trim(),
            password: modal.password,
            firstName: modal.firstName.trim(),
            lastName: modal.lastName.trim(),
          })
          showToast(`User "${modal.email.trim()}" aangemaakt`)
        } else {
          const dto: { firstName?: string; lastName?: string; password?: string } = {
            firstName: modal.firstName.trim(),
            lastName: modal.lastName.trim(),
          }
          if (modal.password) dto.password = modal.password
          await users.update(modal.id, dto)
          showToast(`User "${modal.email}" bijgewerkt`)
        }
        modal.open = false
        await loadItems()
      } catch (err: unknown) {
        modal.error = err instanceof Error ? err.message : 'Operation failed'
      } finally {
        modal.saving = false
      }
    }

    function confirmDelete(item: User) {
      deleteError.value = ''
      deleteTarget.value = item
    }

    async function executeDelete() {
      if (!deleteTarget.value) return
      deleteError.value = ''
      deleting.value = true
      try {
        const label = deleteTarget.value.email
        await users.delete(deleteTarget.value.id)
        deleteTarget.value = null
        showToast(`User "${label}" verwijderd`)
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
      currentUserId,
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
    }
  },
})
</script>

<style scoped>
/* View-specific overrides — shared styles live in src/assets/shared.css */
.content  { max-width: 900px; }
.optional { font-size: 0.6rem; opacity: 0.6; }
</style>
