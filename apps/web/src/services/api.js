const BASE_URL = process.env.VUE_APP_API_URL ?? 'http://localhost:3000'

let authToken = null

export function setAuthToken(token) {
  authToken = token
}

async function request(method, path, body, headers = {}) {
  const options = {
    method,
    headers: {
      'Content-Type': 'application/json',
      ...(authToken ? { Authorization: `Bearer ${authToken}` } : {}),
      ...headers,
    },
  }

  if (body !== undefined) {
    options.body = JSON.stringify(body)
  }

  const response = await fetch(`${BASE_URL}${path}`, options)

  if (response.status === 204) return null

  return response.json()
}

// --- Health ---

export const health = {
  ping: () => request('GET', '/health'),
}

// --- Auth ---

export const auth = {
  login: (email, password) => request('POST', '/auth/login', { email, password }),
}

// --- Users ---

export const users = {
  create: (dto) => request('POST', '/users', dto),
  findAll: () => request('GET', '/users'),
  me: () => request('GET', '/users/me'),
  findById: (id) => request('GET', `/users/${id}`),
  update: (id, dto) => request('PATCH', `/users/${id}`, dto),
  delete: (id) => request('DELETE', `/users/${id}`),
}

// --- Devices ---

export const devices = {
  create: (dto) => request('POST', '/devices', dto),
  findAll: () => request('GET', '/devices'),
  findById: (id) => request('GET', `/devices/${id}`),
  update: (id, dto) => request('PATCH', `/devices/${id}`, dto),
  delete: (id) => request('DELETE', `/devices/${id}`),
  generateApiKey: (id) => request('POST', `/devices/${id}/api-key`),
}

// --- Device State ---

export const deviceState = {
  getByDeviceId: (deviceId) => request('GET', `/device-state/${deviceId}`),
  upsert: (deviceId, dto, apiKey) =>
    request('PUT', `/device-state/${deviceId}`, dto, apiKey ? { 'X-Api-Key': apiKey } : {}),
}

// --- Telemetry ---

export const telemetry = {
  send: (dto, apiKey) =>
    request('POST', '/telemetry', dto, apiKey ? { 'X-Api-Key': apiKey } : {}),
}

// --- Logs ---

export const logs = {
  create: (dto) => request('POST', '/logs', dto),
  findMany: ({ page = 1, limit = 25, deviceId } = {}) => {
    const params = new URLSearchParams({ page, limit })
    if (deviceId !== undefined) params.set('deviceId', deviceId)
    return request('GET', `/logs?${params}`)
  },
}

// --- Hardware Types ---

export const hardwareTypes = {
  create: (dto) => request('POST', '/hardware-types', dto),
  findAll: () => request('GET', '/hardware-types'),
  findByKey: (key) => request('GET', `/hardware-types/${key}`),
  update: (key, dto) => request('PATCH', `/hardware-types/${key}`, dto),
  delete: (key) => request('DELETE', `/hardware-types/${key}`),
}
