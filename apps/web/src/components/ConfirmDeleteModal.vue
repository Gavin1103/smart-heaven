<template>
  <!--
    ConfirmDeleteModal — reusable delete confirmation dialog.

    Use the default slot to inject the confirmation sentence with
    rich markup (e.g. a <strong> element). Falls back to the
    plain `label` prop if no slot content is provided.

    Example:
      <ConfirmDeleteModal
        v-if="deleteTarget"
        :deleting="deleting"
        :error="deleteError"
        @confirm="executeDelete"
        @cancel="deleteTarget = null"
      >
        Delete device <strong>{{ deleteTarget.code }}</strong>?
        This cannot be undone.
      </ConfirmDeleteModal>
  -->
  <Transition name="modal-fade">
    <div class="modal-backdrop" @click.self="$emit('cancel')">
      <div class="modal-card modal-card--narrow">
        <div class="modal-header">
          <span>CONFIRM DELETE</span>
          <button class="modal-close" @click="$emit('cancel')">✕</button>
        </div>

        <p class="confirm-text">
          <slot>{{ label }}</slot>
        </p>

        <Transition name="error-slide">
          <div v-if="error" class="banner banner--error">
            <span>&#9888;</span> {{ error }}
          </div>
        </Transition>

        <div class="modal-actions">
          <button class="cancel-btn" @click="$emit('cancel')" :disabled="deleting">
            CANCEL
          </button>
          <button class="delete-confirm-btn" @click="$emit('confirm')" :disabled="deleting">
            <span v-if="!deleting">DELETE</span>
            <span v-else>DELETING<span class="blink">_</span></span>
          </button>
        </div>
      </div>
    </div>
  </Transition>
</template>

<script lang="ts">
import { defineComponent } from 'vue'

export default defineComponent({
  name: 'ConfirmDeleteModal',
  props: {
    /** Fallback label shown when no slot content is provided */
    label: { type: String, default: '' },
    /** Shows the loading spinner on the DELETE button */
    deleting: { type: Boolean, default: false },
    /** Optional error message shown inside the modal */
    error: { type: String, default: '' },
  },
  emits: ['confirm', 'cancel'],
})
</script>

<!-- All classes used here (.modal-backdrop, .modal-card, .confirm-text, etc.)
     are defined in shared.css — no local styles needed. -->
