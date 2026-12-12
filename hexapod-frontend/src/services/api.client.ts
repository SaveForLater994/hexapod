export type PowerValue = 'on' | 'off'
export type GaitModeParam = 'tripod' | 'wave' | 'ripple'

const DEFAULT_API_BASE_URL = 'http://192.168.4.1'

export const API_BASE_URL = (import.meta.env.VITE_API_BASE_URL || DEFAULT_API_BASE_URL).replace(
  /\/+$/,
  ''
)

async function postRequest(path: string, query?: Record<string, string>): Promise<Response> {
  const url = new URL(`${API_BASE_URL}${path}`)
  if (query) {
    Object.entries(query).forEach(([key, val]) => {
      url.searchParams.set(key, val)
    })
  }

  const response = await fetch(url.toString(), {
    method: 'POST'
  })

  if (!response.ok) {
    throw new Error(`HTTP ${response.status} ${response.statusText}`)
  }

  return response
}

export const apiClient = {
  setPower(value: PowerValue): Promise<Response> {
    return postRequest('/api/power', { value })
  },

  setMode(mode: GaitModeParam): Promise<Response> {
    return postRequest('/api/mode', { value: mode })
  },

  stop(): Promise<Response> {
    return postRequest('/api/stop')
  }
}
