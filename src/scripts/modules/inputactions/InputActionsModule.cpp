#include "InputActionsModule.h"
#include <QJSEngine>
#include <andromeda/meta-types/MetaQEnum.h>
#include <inputactions/enums.h>
#include <inputactions/scripts/modules/inputactions/JsPoint.h>
#include <inputactions/scripts/modules/inputactions/input/JsInputEvent.h>
#include <map>

namespace InputActions
{

InputActionsModule::InputActionsModule(Input &input, Andromeda::Engine &engine)
    : m_input(input, engine)
{
}

QJSValue InputActionsModule::create(Input &input, Andromeda::Engine &engine)
{
    auto self = engine.metaQObject<InputActionsModule>().createJsInstance(input, engine);

    self.setProperty("KeyboardKeyEvent", engine.metaQGadget<JsKeyboardKeyEvent>()->jsValue());
    self.setProperty("PointerButtonEvent", engine.metaQGadget<JsPointerButtonEvent>()->jsValue());
    self.setProperty("PointerMotionEvent", engine.metaQGadget<JsPointerMotionEvent>()->jsValue());
    self.setProperty("PointerFrameEvent", engine.metaQGadget<JsPointerFrameEvent>()->jsValue());
    self.setProperty("Point", engine.metaQGadget<JsPoint>()->jsValue());

    self.setProperty("KeyboardKeyState", engine.metaQEnum<KeyboardKeyState>().jsValue());

    return self;
}

}