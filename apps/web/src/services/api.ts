import { getToken, removeToken } from './auth'

const BASE_URL = import.meta.env.VITE_API_URL ?? 'http://localhost:3000'

export class ApiError extends Error {
  constructor(
    public readonly status: number,
    message: string,
  ) {
    super(message)
    this.name = 'ApiError'
  }
}

interface ApiResponse<T> {
  success: boolean
  status: number
  message: string
  data: T
  timestamp: string
}

interface ApiErrorResponse {
  success: false
  status: number
  message: string
  errors?: string[]
  timestamp: string
}

async function request<T>(
  method: string,
  path: string,
  body?: unknown,
  extraHeaders: Record<string, string> = {},
): Promise<T> {
  const token = getToken()
  const headers: Record<string, string> = {
    'Content-Type': 'application/json',
    ...extraHeaders,
  }
  if (token) {
    headers['Authorization'] = `Bearer ${token}`
  }

  const response = await fetch(`${BASE_URL}${path}`, {
    method,
    headers,
    ...(body !== undefined ? { body: JSON.stringify(body) } : {}),
  })

  if (response.status === 204) return null as T

  const json = (await response.json()) as ApiResponse<T> | ApiErrorResponse

  if (!response.ok) {
    const err = json as ApiErrorResponse
    if (response.status === 401) removeToken()
    throw new ApiError(response.status, err.message ?? 'Request failed')
  }

  return (json as ApiResponse<T>).data
}

// --- Health ---

export const health = {
  ping: () => request<{ ok: boolean; message: string }>('GET', '/health'),
}

// --- Auth ---

export const auth = {
  login: (email: string, password: string) =>
    request<{ token: string }>('POST', '/auth/login', { email, password }),
}

// --- Users ---

export interface User {
  id: number
  email: string
  firstName: string
  lastName: string
}

export const users = {
  create: (dto: { email: string; password: string; firstName: string; lastName: string }) =>
    request<User>('POST', '/users', dto),
  findAll: () => request<User[]>('GET', '/users'),
  me: () => request<User>('GET', '/users/me'),
  findById: (id: number) => request<User>('GET', `/users/${id}`),
  update: (id: number, dto: { firstName?: string; lastName?: string; password?: string }) =>
    request<User>('PATCH', `/users/${id}`, dto),
  delete: (id: number) => request<void>('DELETE', `/users/${id}`),
}

// --- Devices ---

export interface Device {
  id: number
  code: string
  name: string
  hardwareTypeKey: string
  createdAt: string
  hasApiKey: boolean
  // Optional fields returned by the API but not always present
  description?: string | null
  locationName?: string | null
  status?: string
  lastSeenAt?: string | null
  hardwareType?: HardwareType
}

/** Fields that may be changed after device creation.
 *  Excludes server-managed read-only fields (id, code, hardwareTypeKey, createdAt, hasApiKey). */
export type UpdateDeviceDto = {
  name?: string
  locationName?: string | null
  description?: string | null
}

export const devices = {
  create: (dto: {
    code: string
    name: string
    hardwareTypeKey: string
    locationName?: string
    description?: string
  }) => request<Device>('POST', '/devices', dto),
  findAll: () => request<Device[]>('GET', '/devices'),
  findById: (id: number) => request<Device>('GET', `/devices/${id}`),
  update: (id: number, dto: UpdateDeviceDto) => request<Device>('PATCH', `/devices/${id}`, dto),
  delete: (id: number) => request<void>('DELETE', `/devices/${id}`),
  generateApiKey: (id: number) => request<{ apiKey: string }>('POST', `/devices/${id}/api-key`),
}

// --- Device State ---

export interface DeviceState {
  id: number
  deviceId: number
  state: string
  statusMessage?: string | null
  data?: Record<string, unknown> | null
  updatedAt: string
  createdAt: string
}

export const deviceState = {
  getByDeviceIds: (deviceIds: number[]) =>
    request<DeviceState[]>('GET', `/device-state?deviceIds=${deviceIds.join(',')}`),
  getByDeviceId: (deviceId: number) => request<DeviceState>('GET', `/device-state/${deviceId}`),
  upsert: (deviceId: number, dto: { state: string; statusMessage?: string; data?: Record<string, unknown> }, apiKey?: string) =>
    request<DeviceState>(
      'PUT',
      `/device-state/${deviceId}`,
      dto,
      apiKey ? { 'X-Api-Key': apiKey } : {},
    ),
}

// --- Telemetry ---

export interface TelemetryEntry {
  id: number
  deviceId: number
  payload: Record<string, unknown>
  createdAt: string
}

export const telemetry = {
  send: (dto: { deviceId: number; payload: Record<string, unknown> }, apiKey?: string) =>
    request<TelemetryEntry>('POST', '/telemetry', dto, apiKey ? { 'X-Api-Key': apiKey } : {}),
}

// --- Logs ---

export interface LogEntry {
  id: number
  deviceId: number
  level: string
  eventType: string
  message: string
  payload?: Record<string, unknown> | null
  createdAt: string
}

export const logs = {
  create: (dto: { deviceId: number; level: string; message: string }) =>
    request<LogEntry>('POST', '/logs', dto),
  findMany: (params: { page?: number; limit?: number; deviceId?: number } = {}) => {
    const query = new URLSearchParams({
      page: String(params.page ?? 1),
      limit: String(params.limit ?? 25),
    })
    if (params.deviceId !== undefined) query.set('deviceId', String(params.deviceId))
    return request<LogEntry[]>('GET', `/logs?${query}`)
  },
}

// --- Hardware Types ---

export interface HardwareType {
  key: string
  name: string
  description?: string
  createdAt?: string
  updatedAt?: string
}

export const hardwareTypes = {
  create: (dto: { key: string; name: string; description?: string }) =>
    request<HardwareType>('POST', '/hardware-types', dto),
  findAll: () => request<HardwareType[]>('GET', '/hardware-types'),
  findByKey: (key: string) => request<HardwareType>('GET', `/hardware-types/${key}`),
  update: (key: string, dto: Partial<HardwareType>) =>
    request<HardwareType>('PATCH', `/hardware-types/${key}`, dto),
  delete: (key: string) => request<void>('DELETE', `/hardware-types/${key}`),
}
