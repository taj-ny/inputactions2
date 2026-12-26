declare module "inputactions" {
    import { Signal } from "andromeda";

    const input: Input;

    /**
     * Initiates an InputActions² reload. This function returns before the engine is destroyed.
     */
    function reload(): void;

    interface Input {
        /**
         * This property always returns a new array.
         */
        readonly devices: InputDevice[];

        /**
         * This signal is also called for all existing devices after the inputActionsInit phase, even though no devices are added physically.
         */
        readonly deviceAdded: Signal<[device: InputDevice]>;
        /**
         * This signal is also called for all existing devices before the unload phase, even though no devices are removed physically.
         */
        readonly deviceRemoved: Signal<[device: InputDevice]>;

        /**
         * Installs the specified handler in the chain at its requested position ({@link InputEventHandler.position}).
         */
        installInputEventHandler(handler: InputEventHandler): void;
        /**
         * @throws {Error} The specified handler is not installed.
         */
        uninstallInputEventHandler(handler: InputEventHandler): void;

        /**
         * Emits the specified input event without sending it through the handler chain.
         */
        emitEvent(event: InputEvent): void;
        /**
         * Sends the specified input event through the handler chain then emits it if not blocked.
         */
        processEvent(event: InputEvent): void;
    }

    interface InputDevice {
        readonly name: string;

        /**
         * A truthy value if the device is a keyboard or null if it is not.
         */
        readonly keyboard: any | null;
        /**
         * A truthy value if the device is a pointer or null if it is not.
         */
        readonly pointer: any | null;
        /**
         * A truthy value if the device is a switch or null if it is not.
         */
        readonly switch: any | null;
        /**
         * A truthy value if the device is a tablet pad or null if it is not.
         */
        readonly tabletPad: any | null;
        /**
         * A truthy value if the device is a tablet tool or null if it is not.
         */
        readonly tabletTool: any | null;
        /**
         * A truthy value if the device is a touch or null if it is not.
         */
        readonly touch: any | null;
        /**
         * A truthy value if the device is a touchpad or null if it is not.
         */
        readonly touchpad: any | null;
    }

    abstract class InputEvent {
        sender: InputDevice;
    }

    interface InputEventContext {
        /**
         * Whether to block the event, preventing it from reaching the next handler. Changing this property after the event handler function has returned has
         * no effect.
         */
        block: boolean;
        /**
         * Whether this is an artificial input event that did not originate from an input device. Real events which had their properties modified also count as
         * synthetic.
         */
        readonly synthetic: boolean;

        /**
         * Sends the specified input event through the handler chain starting from the next handler, then emits the event if not blocked.
         *
         * If the InputEventHandler is no longer installed, this method does nothing.
         */
        processEvent(event: InputEvent): void;
    }

    /**
     * Processes, filters and emits input events. Events may be modified by simply changing their properties.
     */
    class InputEventHandler {
        /**
         * Where to install the handler in the chain. Lower positions come first.
         */
        get position(): number;
        protected set position(value: number);

        protected constructor();

        /**
         * Generic method called for all events.
         * @returns Whether to call the specialized event method. Default: true
         */
        event?(event: InputEvent, context: InputEventContext): boolean;

        gestureHoldBegin?(event: GestureHoldBeginEvent, context: InputEventContext): void;
        gestureHoldEnd?(event: GestureHoldEndEvent, context: InputEventContext): void;

        gesturePinchBegin?(event: GesturePinchBeginEvent, context: InputEventContext): void;
        gesturePinchUpdate?(event: GesturePinchUpdateEvent, context: InputEventContext): void;
        gesturePinchEnd?(event: GesturePinchEndEvent, context: InputEventContext): void;

        gestureSwipeBegin?(event: GestureSwipeBeginEvent, context: InputEventContext): void;
        gestureSwipeUpdate?(event: GestureSwipeUpdateEvent, context: InputEventContext): void;
        gestureSwipeEnd?(event: GestureSwipeEndEvent, context: InputEventContext): void;

        keyboardKey?(event: KeyboardKeyEvent, context: InputEventContext): void;

        pointerButton?(event: PointerButtonEvent, context: InputEventContext): void;
        pointerFrame?(event: PointerFrameEvent, context: InputEventContext): void;
        pointerMotion?(event: PointerMotionEvent, context: InputEventContext): void;
        pointerMotionAbsolute?(event: PointerMotionAbsoluteEvent, context: InputEventContext): void;
        pointerScrollContinuous?(event: PointerScrollContinuousEvent, context: InputEventContext): void;
        pointerScrollFinger?(event: PointerScrollFingerEvent, context: InputEventContext): void;
        pointerScrollWheel?(event: PointerScrollWheelEvent, context: InputEventContext): void;
    }

    class GestureHoldBeginEvent extends InputEvent {
        fingerCount: number;

        constructor(sender: InputDevice);
    }

    class GestureHoldEndEvent extends InputEvent {
        cancelled: boolean;

        constructor(sender: InputDevice);
    }

    class GesturePinchBeginEvent extends InputEvent {
        fingerCount: number;

        constructor(sender: InputDevice);
    }

    class GesturePinchUpdateEvent extends InputEvent {
        angleDelta: number;
        delta: Point;
        scale: number;

        constructor(sender: InputDevice);
    }

    class GesturePinchEndEvent extends InputEvent {
        cancelled: boolean;

        constructor(sender: InputDevice);
    }

    class GestureSwipeBeginEvent extends InputEvent {
        fingerCount: number;

        constructor(sender: InputDevice);
    }

    class GestureSwipeUpdateEvent extends InputEvent {
        delta: Point;
        deltaUnaccelerated: Point;

        constructor(sender: InputDevice);
    }

    class GestureSwipeEndEvent extends InputEvent {
        cancelled: boolean;

        constructor(sender: InputDevice);
    }

    class KeyboardKeyEvent extends InputEvent {
        /**
         * The symbol generated from the key, affected by the layout and modifiers. See the xkbcommon/keysyms module for the full list.
         *
         * This property is not used when emitting events.
         */
        keySym: number;
        /**
         * The physical key on the keyboard, not affected by the layout or modifiers. See the linux/input-event-codes module for the full list (KEY_ prefix).
         */
        scanCode: number;
        state: KeyboardKeyState;

        constructor(sender: InputDevice);
    }

    enum KeyboardKeyState {
        Released = 0,
        Pressed = 1,
        Repeated = 2
    }

    class Point {
        x: number;
        y: number;

        /**
         * Constructs a [0, 0] point.
         */
        constructor();
        constructor(x: number, y: number);
    }

    class PointerButtonEvent extends InputEvent {
        button: number;
        /**
         * True - pressed, false - released.
         */
        state: boolean;

        constructor(sender: InputDevice);
    }

    class PointerFrameEvent extends InputEvent {
        constructor(sender: InputDevice);
    }

    class PointerMotionAbsoluteEvent extends InputEvent {
        position: Point;

        constructor(sender: InputDevice);
    }

    class PointerMotionEvent extends InputEvent {
        delta: Point;
        deltaUnaccelerated: Point;

        constructor(sender: InputDevice);
    }

    class PointerScrollContinuousEvent extends InputEvent {
        delta: Point;

        constructor(sender: InputDevice);
    }

    class PointerScrollFingerEvent extends InputEvent {
        delta: Point;

        constructor(sender: InputDevice);
    }

    class PointerScrollWheelEvent extends InputEvent {
        delta: Point;
        deltaV120: Point;

        constructor(sender: InputDevice);
    }
}