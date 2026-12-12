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
  onTelemetry?: (telemetry: robot.data.Telemetry) => void
}

class RobotWebSocketClient {
  private ws: WebSocket | null = null
  private reconnectTimer: ReturnType<typeof setTimeout> | null = null
  private shouldReconnect = false
  private callbacks: WebSocketCallbacks = {}

  connect(callbacks: WebSocketCallbacks = {}): void {
    this.callbacks = callbacks
    this.shouldReconnect = true
    this.openSocket()
  }

  disconnect(): void {
    this.shouldReconnect = false
    if (this.reconnectTimer) {
      clearTimeout(this.reconnectTimer)
      this.reconnectTimer = null
    }
    if (this.ws) {
      this.ws.close()
      this.ws = null
    }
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
      const socket = new WebSocket(WS_URL)
      socket.binaryType = 'arraybuffer'

      socket.onopen = () => {
        this.callbacks.onOpen?.()
      }

      socket.onmessage = (event: MessageEvent) => {
        if (event.data instanceof ArrayBuffer) {
          try {
            const telemetry = robot.data.Telemetry.decode(new Uint8Array(event.data))
            this.callbacks.onTelemetry?.(telemetry)
          } catch {
            // Ignore non-telemetry binary frames
          }
        }
      }

      socket.onerror = (event: Event) => {
        this.callbacks.onError?.(event)
      }

      socket.onclose = () => {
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
