import type { GaitMode } from '../pages/GamepadPage.vue'

export interface GamepadCallbacks {
  onConnect?: (gamepad: Gamepad) => void
  onDisconnect?: (gamepad: Gamepad) => void
  onLeftStickMove?: (pos: { x: number; y: number }) => void
  onLeftStickFrame?: (pos: { rawX: number; rawY: number; x: number; y: number }) => void
  onLeftStickFlickX?: (dir: -1 | 1) => void
  onRightStickMove?: (z: number) => void
  onYawChange?: (yaw: number) => void
  onRtPress?: () => void
  onGaitChange?: (gait: GaitMode) => void
  onEStop?: () => void
  onPowerStart?: () => void
  onPowerEnd?: () => void
  onPrevTab?: () => void
  onNextTab?: () => void
}

// Button & axis indices (W3C Standard Gamepad)
const BTN_BOTTOM = 0 // A / Cross -> III (RIPPLE)
const BTN_RIGHT = 1 // B / Circle -> II (WAVE)
const BTN_LEFT = 2 // X / Square -> STOP (E-STOP)
const BTN_TOP = 3 // Y / Triangle -> I (TRIPOD)
const BTN_LB = 4 // Left Bumper -> Previous navbar page
const BTN_RB = 5 // Right Bumper -> Next navbar page
const BTN_LT = 6 // Left Trigger -> Yaw Left (-1)
const BTN_RT = 7 // Right Trigger -> Yaw Right (+1)
const BTN_START = 9 // Start / Options / Menu -> Power hold

const AXIS_LEFT_X = 0
const AXIS_LEFT_Y = 1
const AXIS_RIGHT_Y = 3

const STICK_DEADZONE = 0.15
const TRIGGER_DEADZONE = 0.15
const STICK_FLICK_THRESHOLD = 0.7
const STICK_FLICK_RESET = 0.45

function applyDeadzone(raw: number): number {
  if (Math.abs(raw) < STICK_DEADZONE) return 0
  const scaled = (Math.abs(raw) - STICK_DEADZONE) / (1 - STICK_DEADZONE)
  return Math.round(Math.sign(raw) * Math.min(1, scaled) * 100)
}

function isTriggerActive(btn: GamepadButton | undefined): boolean {
  if (!btn) return false
  return btn.value >= TRIGGER_DEADZONE
}

function isButtonPressed(btn: GamepadButton | undefined): boolean {
  if (!btn) return false
  return btn.pressed || btn.value > 0.5
}

class GamepadService {
  private callbacks: GamepadCallbacks = {}
  private rafId: number | null = null
  private activeIndex: number | null = null
  private running = false

  private prevLeft = { x: 0, y: 0 }
  private prevRightZ = 0
  private prevYaw = 0
  private prevRtActive = false
  private leftFlickXState: -1 | 0 | 1 = 0
  private prevButtons: Record<number, boolean> = {}

  start(callbacks: GamepadCallbacks = {}): void {
    this.callbacks = callbacks
    if (this.running) return
    this.running = true

    window.addEventListener('gamepadconnected', this.handleConnected)
    window.addEventListener('gamepaddisconnected', this.handleDisconnected)

    const pads = navigator.getGamepads?.() ?? []
    for (const pad of pads) {
      if (pad && pad.connected) {
        this.activeIndex = pad.index
        this.callbacks.onConnect?.(pad)
        break
      }
    }

    this.poll()
  }

  stop(): void {
    this.running = false
    if (this.rafId !== null) {
      cancelAnimationFrame(this.rafId)
      this.rafId = null
    }
    window.removeEventListener('gamepadconnected', this.handleConnected)
    window.removeEventListener('gamepaddisconnected', this.handleDisconnected)
    this.resetState()
    this.activeIndex = null
  }

  private handleConnected = (event: GamepadEvent): void => {
    if (this.activeIndex === null) {
      this.activeIndex = event.gamepad.index
    }
    this.callbacks.onConnect?.(event.gamepad)
  }

  private handleDisconnected = (event: GamepadEvent): void => {
    this.callbacks.onDisconnect?.(event.gamepad)
    if (this.activeIndex === event.gamepad.index) {
      this.activeIndex = null
      this.resetState()

      const pads = navigator.getGamepads?.() ?? []
      for (const pad of pads) {
        if (pad && pad.connected && pad.index !== event.gamepad.index) {
          this.activeIndex = pad.index
          break
        }
      }
    }
  }

  private resetState(): void {
    if (this.prevLeft.x !== 0 || this.prevLeft.y !== 0) {
      this.prevLeft = { x: 0, y: 0 }
      this.callbacks.onLeftStickMove?.({ x: 0, y: 0 })
    }
    if (this.prevRightZ !== 0) {
      this.prevRightZ = 0
      this.callbacks.onRightStickMove?.(0)
    }
    if (this.prevYaw !== 0) {
      this.prevYaw = 0
      this.callbacks.onYawChange?.(0)
    }
    if (this.prevButtons[BTN_START]) {
      this.callbacks.onPowerEnd?.()
    }
    this.prevRtActive = false
    this.leftFlickXState = 0
    this.prevButtons = {}
  }

  private getActiveGamepad(): Gamepad | null {
    const pads = navigator.getGamepads?.()
    if (!pads) return null

    if (this.activeIndex !== null) {
      const pad = pads[this.activeIndex]
      if (pad && pad.connected) return pad
    }

    for (const pad of pads) {
      if (pad && pad.connected) {
        this.activeIndex = pad.index
        return pad
      }
    }

    return null
  }

  private poll = (): void => {
    if (!this.running) return

    const pad = this.getActiveGamepad()
    if (pad) {
      // Left stick: axis[0] (X), axis[1] inverted (Y) with 0.15 deadzone
      const rawLeftX = pad.axes[AXIS_LEFT_X] ?? 0
      const rawLeftY = -(pad.axes[AXIS_LEFT_Y] ?? 0)
      const lx = applyDeadzone(rawLeftX)
      const ly = applyDeadzone(rawLeftY)
      if (lx !== this.prevLeft.x || ly !== this.prevLeft.y) {
        this.prevLeft = { x: lx, y: ly }
        this.callbacks.onLeftStickMove?.({ x: lx, y: ly })
      }
      if (lx !== 0 || ly !== 0) {
        this.callbacks.onLeftStickFrame?.({ rawX: rawLeftX, rawY: rawLeftY, x: lx, y: ly })
      }

      // Left stick X flick (> 0.7 / < -0.7) for page/slide switching
      if (rawLeftX > STICK_FLICK_THRESHOLD && this.leftFlickXState !== 1) {
        this.leftFlickXState = 1
        this.callbacks.onLeftStickFlickX?.(1)
      } else if (rawLeftX < -STICK_FLICK_THRESHOLD && this.leftFlickXState !== -1) {
        this.leftFlickXState = -1
        this.callbacks.onLeftStickFlickX?.(-1)
      } else if (Math.abs(rawLeftX) < STICK_FLICK_RESET) {
        this.leftFlickXState = 0
      }

      // Right stick: axis[3] inverted (Z) with 0.15 deadzone
      const rz = applyDeadzone(-(pad.axes[AXIS_RIGHT_Y] ?? 0))
      if (rz !== this.prevRightZ) {
        this.prevRightZ = rz
        this.callbacks.onRightStickMove?.(rz)
      }

      // Triggers LT (6) / RT (7) with 0.15 deadzone -> yaw (-1 / 0 / +1)
      const lt = isTriggerActive(pad.buttons[BTN_LT])
      const rt = isTriggerActive(pad.buttons[BTN_RT])
      if (rt && !this.prevRtActive) {
        this.callbacks.onRtPress?.()
      }
      this.prevRtActive = rt
      const yaw = lt && !rt ? -1 : rt && !lt ? 1 : 0
      if (yaw !== this.prevYaw) {
        this.prevYaw = yaw
        this.callbacks.onYawChange?.(yaw)
      }

      // Bumpers LB (4) / RB (5) -> switch navbar tabs
      this.checkRisingEdge(pad, BTN_LB, () => this.callbacks.onPrevTab?.())
      this.checkRisingEdge(pad, BTN_RB, () => this.callbacks.onNextTab?.())

      // Diamond face buttons (rising edge)
      this.checkRisingEdge(pad, BTN_TOP, () => this.callbacks.onGaitChange?.('TRIPOD'))
      this.checkRisingEdge(pad, BTN_RIGHT, () => this.callbacks.onGaitChange?.('WAVE'))
      this.checkRisingEdge(pad, BTN_BOTTOM, () => this.callbacks.onGaitChange?.('RIPPLE'))
      this.checkRisingEdge(pad, BTN_LEFT, () => this.callbacks.onEStop?.())

      // Start button (9) -> hold-to-toggle power
      const startNow = isButtonPressed(pad.buttons[BTN_START])
      const startPrev = Boolean(this.prevButtons[BTN_START])
      if (startNow && !startPrev) {
        this.callbacks.onPowerStart?.()
      } else if (!startNow && startPrev) {
        this.callbacks.onPowerEnd?.()
      }
      this.prevButtons[BTN_START] = startNow
    }

    this.rafId = requestAnimationFrame(this.poll)
  }

  private checkRisingEdge(pad: Gamepad, btnIndex: number, onPress: () => void): void {
    const now = isButtonPressed(pad.buttons[btnIndex])
    const prev = Boolean(this.prevButtons[btnIndex])
    if (now && !prev) {
      onPress()
    }
    this.prevButtons[btnIndex] = now
  }
}

export const gamepadService = new GamepadService()
