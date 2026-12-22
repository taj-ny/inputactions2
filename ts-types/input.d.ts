declare module "inputactions" {
    import { Signal } from "andromeda";

    const input: Input;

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

        processEvent(event: InputEvent, start: InputEventHandler | undefined, skipOne: boolean | undefined): void;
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
         * Whether to block this event from being processed by further handlers in the chain as well as the compositor.
         */
        block: boolean;
        /**
         * Whether this is an artificially-created input event that did not originate from an input device. Synthetic event processing slightly differs from normal
         * event processing, see {@link InputEventHandler} for more information.
         */
        readonly synthetic: boolean;

        /**
         * Emits a synthetic input event starting from the next InputEventHandler in the chain. Synthetic event processing slightly differs from normal event
         * processing, see {@link InputEventHandler} for more information.
         */
        emit(event: InputEvent): void;
    }

    /**
     * Processes, filters and emits input events.
     *
     * Events are provided to handlers by value, any changes to their properties have no effect and will not be visible to further handlers. To modify an event,
     * block it by setting {@link InputEventContext.block} to true, change its properties (or create a new event) then emit it with {@link InputEventContext.emit}.
     *
     * Normal input event processing:
     *     - [Compositor] initial processing, usually without side effects
     *     - [InputActions²] send the event through the InputEventHandler chain and optionally block the event here
     *     - [Compositor] further processing (e.g. global shortcuts), the event may be blocked here as well
     *     - [Compositor] forward the event to the focused application
     *
     * Synthetic input event processing:
     *     - [InputActions²] send the event through the InputEventHandler chain (not necessarily starting from the first handler) and optionally block the event
     *                       here
     *     - [InputActions²] convert the synthetic event to a compositor event and emit it
     *     - [Compositor] initial processing, usually without side effects
     *     - [Compositor] further processing (e.g. global shortcuts), the event may be blocked here as well
     *     - [Compositor] forward the event to the focused application
     */
    class InputEventHandler {
        /**
         * Where to install the handler in the chain. Lower positions come first.
         */
        get position(): number;
        protected set position(value: number);

        protected constructor();

        gestureHoldBegin?(event: GestureHoldBeginEvent, context: InputEventContext): void;
        gestureHoldEnd?(event: GestureHoldEndEvent, context: InputEventContext): void;

        gestureSwipeBegin?(event: GestureSwipeBeginEvent, context: InputEventContext): void;
        gestureSwipeUpdate?(event: GestureSwipeUpdateEvent, context: InputEventContext): void;
        gestureSwipeEnd?(event: GestureSwipeEndEvent, context: InputEventContext): void;

        keyboardKey?(event: KeyboardKeyEvent, context: InputEventContext): void;

        pointerButton?(event: PointerButtonEvent, context: InputEventContext): void;
        pointerFrame?(event: PointerFrameEvent, context: InputEventContext): void;
        pointerMotion?(event: PointerMotionEvent, context: InputEventContext): void;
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
        key: number;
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

    class PointerMotionEvent extends InputEvent {
        /**
         * This property always returns the same object instance. Assigning a new value will not replace the instance, but only update its properties.
         */
        delta: Point;
        /**
         * This property always returns the same object instance. Assigning a new value will not replace the instance, but only update its properties.
         */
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