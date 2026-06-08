import { createApp } from 'vue'
import App from './App.vue'
import router from './router'
import { ApiError } from './services/api'
import './assets/shared.css'

const app = createApp(App)
app.use(router)
app.mount('#app')

window.addEventListener('unhandledrejection', (event) => {
  if (event.reason instanceof ApiError) {
    if (event.reason.status === 401) {
      router.push('/401')
    } else if (event.reason.status === 403) {
      router.push('/403')
    }
  }
})
