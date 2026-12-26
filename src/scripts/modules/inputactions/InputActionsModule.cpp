#include "InputActionsModule.h"
#include "config/ConfigLoader.h"
#include <QAbstractEventDispatcher>
#include <QCoreApplication>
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

    self.setProperty("GestureHoldBeginEvent", engine.metaQObject<JsGestureHoldBeginEvent>()->jsValue());
    self.setProperty("GestureHoldEndEvent", engine.metaQObject<JsGestureHoldEndEvent>()->jsValue());
    self.setProperty("GesturePinchBeginEvent", engine.metaQObject<JsGesturePinchBeginEvent>()->jsValue());
    self.setProperty("GesturePinchEndEvent", engine.metaQObject<JsGesturePinchEndEvent>()->jsValue());
    self.setProperty("GesturePinchUpdateEvent", engine.metaQObject<JsGesturePinchUpdateEvent>()->jsValue());
    self.setProperty("GestureSwipeBeginEvent", engine.metaQObject<JsGestureSwipeBeginEvent>()->jsValue());
    self.setProperty("GestureSwipeEndEvent", engine.metaQObject<JsGestureSwipeEndEvent>()->jsValue());
    self.setProperty("GestureSwipeUpdateEvent", engine.metaQObject<JsGestureSwipeUpdateEvent>()->jsValue());
    self.setProperty("KeyboardKeyEvent", engine.metaQObject<JsKeyboardKeyEvent>()->jsValue());
    self.setProperty("Point", engine.metaQGadget<JsPoint>()->jsValue());
    self.setProperty("PointerButtonEvent", engine.metaQObject<JsPointerButtonEvent>()->jsValue());
    self.setProperty("PointerMotionAbsoluteEvent", engine.metaQObject<JsPointerMotionAbsoluteEvent>()->jsValue());
    self.setProperty("PointerMotionEvent", engine.metaQObject<JsPointerMotionEvent>()->jsValue());
    self.setProperty("PointerFrameEvent", engine.metaQObject<JsPointerFrameEvent>()->jsValue());
    self.setProperty("PointerScrollContinuousEvent", engine.metaQObject<JsPointerScrollContinuousEvent>()->jsValue());
    self.setProperty("PointerScrollFingerEvent", engine.metaQObject<JsPointerScrollFingerEvent>()->jsValue());
    self.setProperty("PointerScrollWheelEvent", engine.metaQObject<JsPointerScrollWheelEvent>()->jsValue());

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

void InputActionsModule::reload()
{
    ConfigLoader::instance().load();
}

}