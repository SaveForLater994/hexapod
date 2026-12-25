import { robot } from '../proto/data'

const DEFAULT_WS_URL = 'ws://192.168.4.1/ws'

export const WS_URL = import.meta.env.VITE_WS_URL || DEFAULT_WS_URL

export interface JoystickPacket {
  x: number
  y: number
  z: number
  yaw?: number
}

export interface WebSocketCallbacks {
  onOpen?: () => void
  onClose?: () => void
  onError?: (err: Event) => void
  onPing?: (rttMs: number) => void
  onTelemetry?: (telemetry: robot.data.Telemetry) => void
  onAlert?: (alert: robot.data.Alert) => void
}

const PING_INTERVAL_MS = 1000

class RobotWebSocketClient {
  private ws: WebSocket | null = null
  private reconnectTimer: ReturnType<typeof setTimeout> | null = null
  private pingTimer: ReturnType<typeof setInterval> | null = null
  private pingSentAt: number | null = null
  private shouldReconnect = false
  private callbacks: WebSocketCallbacks = {}

  connect(callbacks: WebSocketCallbacks = {}): void {
    this.callbacks = callbacks
    this.shouldReconnect = true
    this.openSocket()
  }

  reconnectIfNeeded(): boolean {
    if (this.ws && (this.ws.readyState === WebSocket.OPEN || this.ws.readyState === WebSocket.CONNECTING)) {
      return false
    }
    if (this.reconnectTimer) {
      clearTimeout(this.reconnectTimer)
      this.reconnectTimer = null
    }
    this.shouldReconnect = true
    this.openSocket()
    return true
  }

  disconnect(): void {
    this.shouldReconnect = false
    this.stopPingLoop()
    if (this.reconnectTimer) {
      clearTimeout(this.reconnectTimer)
      this.reconnectTimer = null
    }
    if (this.ws) {
      const socket = this.ws
      this.ws = null
      socket.close()
      this.callbacks.onClose?.()
    }
  }

  private startPingLoop(): void {
    this.stopPingLoop()
    this.sendPing()
    this.pingTimer = setInterval(() => {
      this.sendPing()
    }, PING_INTERVAL_MS)
  }

  private stopPingLoop(): void {
    if (this.pingTimer) {
      clearInterval(this.pingTimer)
      this.pingTimer = null
    }
    this.pingSentAt = null
  }

  private sendPing(): void {
    if (!this.ws || this.ws.readyState !== WebSocket.OPEN) {
      return
    }
    this.pingSentAt = performance.now()
    this.ws.send('ping')
  }

  get isConnected(): boolean {
    return this.ws !== null && this.ws.readyState === WebSocket.OPEN
  }

  sendJoystick(packet: JoystickPacket): boolean {
    if (!this.ws || this.ws.readyState !== WebSocket.OPEN) {
      return false
    }

    const message = robot.data.Joystick.create({
      position: robot.data.Vector.create({
        X: packet.x,
        Y: packet.y,
        Z: packet.z
      }),
      yaw: packet.yaw ?? 0
    })

    const buffer = robot.data.Joystick.encode(message).finish()
    this.ws.send(new Uint8Array(buffer))
    return true
  }

  private openSocket(): void {
    if (this.ws && (this.ws.readyState === WebSocket.OPEN || this.ws.readyState === WebSocket.CONNECTING)) {
      return
    }

    try {
      console.log('[WS] Connecting to:', WS_URL)
      const socket = new WebSocket(WS_URL)
      socket.binaryType = 'arraybuffer'

      socket.onopen = () => {
        if (this.ws !== socket) return
        console.log('[WS] Connected:', WS_URL)
        this.callbacks.onOpen?.()
        this.startPingLoop()
      }

      socket.onmessage = async (event: MessageEvent) => {
        if (this.ws !== socket) return
        if (typeof event.data === 'string') {
          if (event.data === 'pong' && this.pingSentAt !== null) {
            const rtt = Math.max(1, Math.round(performance.now() - this.pingSentAt))
            this.pingSentAt = null
            this.callbacks.onPing?.(rtt)
            return
          }
          console.log('[WS] Text message received:', event.data)
          return
        }

        let bytes: Uint8Array | null = null
        if (event.data instanceof ArrayBuffer) {
          bytes = new Uint8Array(event.data)
        } else if (event.data instanceof Blob) {
          bytes = new Uint8Array(await event.data.arrayBuffer())
        }

        if (!bytes) {
          return
        }

        try {
          const msg = robot.data.ServerMessage.decode(bytes)
          if (msg.payload === 'telemetry' && msg.telemetry) {
            this.callbacks.onTelemetry?.(robot.data.Telemetry.create(msg.telemetry))
            return
          }
          if (msg.payload === 'alert' && msg.alert) {
            this.callbacks.onAlert?.(robot.data.Alert.create(msg.alert))
            return
          }
        } catch {
          // Fall through to raw Telemetry decode below
        }

        try {
          const telemetry = robot.data.Telemetry.decode(bytes)
          this.callbacks.onTelemetry?.(telemetry)
        } catch (err) {
          console.error('[WS] Failed to decode incoming protobuf:', err)
        }
      }

      socket.onerror = (event: Event) => {
        if (this.ws !== socket) return
        console.error('[WS] Error:', event)
        this.callbacks.onError?.(event)
      }

      socket.onclose = (event: CloseEvent) => {
        if (this.ws !== socket) return
        console.warn('[WS] Closed:', event.code, event.reason)
        this.stopPingLoop()
        this.ws = null
        this.callbacks.onClose?.()
        if (this.shouldReconnect && !this.reconnectTimer) {
          this.reconnectTimer = setTimeout(() => {
            this.reconnectTimer = null
            if (this.shouldReconnect) {
              this.openSocket()
            }
          }, 2000)
        }
      }

      this.ws = socket
    } catch {
      if (this.shouldReconnect && !this.reconnectTimer) {
        this.reconnectTimer = setTimeout(() => {
          this.reconnectTimer = null
          if (this.shouldReconnect) {
            this.openSocket()
          }
        }, 2000)
      }
    }
  }
}

export const wsClient = new RobotWebSocketClient()
