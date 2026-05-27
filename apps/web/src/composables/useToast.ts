/**
 * useToast — reactive toast notification composable.
 *
 * Manages a single toast that auto-dismisses after 3 seconds.
 * The timer is cleared when the owning component unmounts so no
 * state updates fire on an unmounted component.
 *
 * Usage:
 *   const { toast, showToast } = useToast()
 *
 *   showToast('Saved successfully')          // green success toast
 *   showToast('Something went wrong', 'error') // red error toast
 *
 * In the template:
 *   <Transition name="toast-slide">
 *     <div v-if="toast.visible" class="toast" :class="`toast--${toast.type}`">
 *       {{ toast.message }}
 *     </div>
 *   </Transition>
 */

import { reactive, onUnmounted } from 'vue'

export type ToastType = 'success' | 'error'

export interface ToastState {
  visible: boolean
  message: string
  type: ToastType
}

export function useToast() {
  const toast = reactive<ToastState>({
    visible: false,
    message: '',
    type: 'success',
  })

  let timer: ReturnType<typeof setTimeout> | null = null

  function showToast(message: string, type: ToastType = 'success') {
    if (timer) clearTimeout(timer)
    toast.message = message
    toast.type = type
    toast.visible = true
    timer = setTimeout(() => {
      toast.visible = false
    }, 3000)
  }

  onUnmounted(() => {
    if (timer) clearTimeout(timer)
  })

  return { toast, showToast }
}
