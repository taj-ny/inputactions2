# InputActions²
Embeddable C++ Linux input event handler with C++/JavaScript extension support. A fork of [InputActions](https://github.com/InputActions) but without
declarative configuration. For personal use, not intended to be used by others.

Features:
- input handling can be done in C++ or JavaScript
- input events are sent through a chain of custom input event handlers installed at requested positions
- each handler can block an event, preventing further handlers and the compositor from processing it
- each handler can emit a synthetic event starting from the next handler in the chain
- emit synthetic events without sending them through the handler chain

# Dependencies
- [Andromeda](https://github.com/taj-ny/andromeda)
- Qt 6
    - Core
    - DBus
- xkbcommon

# Hosts
InputActions² does not source and generate input events on its own, it requires a host that will load the library, implement synthetic event emission and
provide input events. The following hosts are available:
- [InputActions² KWin Host](https://github.com/taj-ny/inputactions-kwin-host) - For KDE Plasma

# Example
```ts
import { GestureSwipeUpdateEvent, input, InputEventContext, InputEventHandler, KeyboardKeyEvent, KeyboardKeyState, PointerButtonEvent } from "inputactions";
import { BTN_LEFT, BTN_MIDDLE, BTN_RIGHT, KEY_MINUS } from "linux/input-event-codes";

class ExampleHandler extends InputEventHandler {
    constructor() {
        super();
    }

    // Remap minus keyboard key to left mouse button
    keyboardKey(event: KeyboardKeyEvent, context: InputEventContext): void {
        if (event.state == KeyboardKeyState.Repeated || event.scanCode != KEY_MINUS) {
            return;
        }

        const buttonEvent = new PointerButtonEvent(event.sender); // the sender should be an actual pointer device but it works for now
        buttonEvent.button = BTN_LEFT;
        buttonEvent.state = event.state == KeyboardKeyState.Pressed;
        context.processEvent(buttonEvent);
        context.block = true;
    }

    // Increase speed of swipe gestures
    gestureSwipeUpdate(event: GestureSwipeUpdateEvent, context: InputEventContext): void {
        event.deltaUnaccelerated.x *= 2;
        event.deltaUnaccelerated.y *= 2;
    }

    // Remap middle mouse button to right
    pointerButton(event: PointerButtonEvent, context: InputEventContext): void {
        if (event.button == BTN_MIDDLE && !event.sender.touchpad) {
            event.button = BTN_RIGHT;
        }
    }
}
input.installInputEventHandler(new ExampleHandler());
```