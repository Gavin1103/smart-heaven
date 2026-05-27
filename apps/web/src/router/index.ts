import { createRouter, createWebHistory } from 'vue-router'
import { isAuthenticated } from '@/services/auth'
import LoginView from '@/views/LoginView.vue'
import HomeView from '@/views/HomeView.vue'
import UnauthorizedView from '@/views/UnauthorizedView.vue'
import ForbiddenView from '@/views/ForbiddenView.vue'
import HardwareTypesView from '@/views/HardwareTypesView.vue'
import DevicesView from '@/views/DevicesView.vue'
import UsersView from '@/views/UsersView.vue'
import LogsView from '@/views/LogsView.vue'

const router = createRouter({
  history: createWebHistory(),
  routes: [
    { path: '/login', name: 'login', component: LoginView, meta: { public: true } },
    { path: '/401', name: 'unauthorized', component: UnauthorizedView, meta: { public: true } },
    { path: '/403', name: 'forbidden', component: ForbiddenView, meta: { public: true } },
    { path: '/', name: 'home', component: HomeView },
    { path: '/hardware-types', name: 'hardware-types', component: HardwareTypesView },
    { path: '/devices', name: 'devices', component: DevicesView },
    { path: '/users', name: 'users', component: UsersView },
    { path: '/logs', name: 'logs', component: LogsView },
    { path: '/:pathMatch(.*)*', redirect: '/' },
  ],
})

router.beforeEach((to) => {
  const isPublic = to.meta.public === true
  const authenticated = isAuthenticated()

  if (!isPublic && !authenticated) {
    return { name: 'login' }
  }

  if (to.name === 'login' && authenticated) {
    return { name: 'home' }
  }
})

export default router
