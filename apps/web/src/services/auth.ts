const TOKEN_KEY = 'sh_token'

export interface JwtPayload {
  sub: string
  email: string
  role: string
  exp: number
  iat: number
}

export function getToken(): string | null {
  return localStorage.getItem(TOKEN_KEY)
}

export function setToken(token: string): void {
  localStorage.setItem(TOKEN_KEY, token)
}

export function removeToken(): void {
  localStorage.removeItem(TOKEN_KEY)
}

export function isAuthenticated(): boolean {
  const token = getToken()
  if (!token) return false
  try {
    const payload = parseJwt(token)
    return payload.exp * 1000 > Date.now()
  } catch {
    return false
  }
}

export function getPayload(): JwtPayload | null {
  const token = getToken()
  if (!token) return null
  try {
    return parseJwt(token)
  } catch {
    return null
  }
}

function parseJwt(token: string): JwtPayload {
  const base64 = token.split('.')[1].replace(/-/g, '+').replace(/_/g, '/')
  return JSON.parse(atob(base64)) as JwtPayload
}
