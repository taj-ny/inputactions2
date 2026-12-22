#include "InputActionsModule.h"
#include <QJSEngine>
#include <andromeda/EmbeddedScript.h>
#include <andromeda/meta-types/MetaQEnum.h>
#include <inputactions/enums.h>
#include <inputactions/input/InputEventHandler.h>
#include <inputactions/scripts/modules/inputactions/JsPoint.h>
#include <inputactions/scripts/modules/inputactions/input/JsInputEvent.h>

namespace InputActions
{

InputActionsModule::InputActionsModule(Input &input, Andromeda::Engine &engine)
    : m_input(input, engine)
{
}

QJSValue InputActionsModule::create(Input &input, Andromeda::Engine &engine)
{
    auto self = engine.metaQObject<InputActionsModule>().createJsInstance(input, engine);

    self.setProperty("GestureHoldBeginEvent", engine.metaQGadget<JsGestureHoldBeginEvent>()->jsValue());
    self.setProperty("GestureHoldEndEvent", engine.metaQGadget<JsGestureHoldEndEvent>()->jsValue());
    self.setProperty("GestureSwipeBeginEvent", engine.metaQGadget<JsGestureSwipeBeginEvent>()->jsValue());
    self.setProperty("GestureSwipeEndEvent", engine.metaQGadget<JsGestureSwipeEndEvent>()->jsValue());
    self.setProperty("GestureSwipeUpdateEvent", engine.metaQGadget<JsGestureSwipeUpdateEvent>()->jsValue());
    self.setProperty("KeyboardKeyEvent", engine.metaQGadget<JsKeyboardKeyEvent>()->jsValue());
    self.setProperty("KeyboardKeyEvent", engine.metaQGadget<JsKeyboardKeyEvent>()->jsValue());
    self.setProperty("PointerButtonEvent", engine.metaQGadget<JsPointerButtonEvent>()->jsValue());
    self.setProperty("PointerMotionEvent", engine.metaQGadget<JsPointerMotionEvent>()->jsValue());
    self.setProperty("PointerFrameEvent", engine.metaQGadget<JsPointerFrameEvent>()->jsValue());
    self.setProperty("Point", engine.metaQGadget<JsPoint>()->jsValue());

    self.setProperty("KeyboardKeyState", engine.metaQEnum<KeyboardKeyState>().jsValue());

    const auto inputEventHandlerFunc = engine.evaluate(ANDROMEDA_EMBEDDED_SCRIPT(R"(
        defaultPosition => {
            return class {
                constructor() {
                    this.position = defaultPosition;
                }
            };
        }
    )"));
    self.setProperty("InputEventHandler", engine.call(inputEventHandlerFunc, {INPUT_EVENT_HANDLER_DEFAULT_POSITION}));

    return self;
}

}