#include "InputActionsModule.h"
#include <QJSEngine>
#include <andromeda/type-builders/QMetaObjectBuilder.h>
#include <inputactions/scripts/modules/inputactions/JsPoint.h>
#include <inputactions/scripts/modules/inputactions/input/JsInputEvent.h>

namespace InputActions
{

InputActionsModule::InputActionsModule(Input &input, Andromeda::Engine &engine)
    : m_input(input, engine)
{
    QJSEngine::setObjectOwnership(&m_input, QJSEngine::CppOwnership);
}

QJSValue InputActionsModule::create(Input &input, Andromeda::Engine &engine)
{
    auto *self = new InputActionsModule(input, engine);
    auto jsSelf = Andromeda::QMetaObjectBuilder::create<InputActionsModule>().patchInstance(self, engine);

    jsSelf.setProperty("KeyboardKeyEvent", Andromeda::QMetaObjectBuilder::create<JsKeyboardKeyEvent>().build(engine));
    jsSelf.setProperty("PointerButtonEvent", Andromeda::QMetaObjectBuilder::create<JsPointerButtonEvent>().build(engine));
    jsSelf.setProperty("PointerMotionEvent", Andromeda::QMetaObjectBuilder::create<JsPointerMotionEvent>().build(engine));
    jsSelf.setProperty("PointerFrameEvent", Andromeda::QMetaObjectBuilder::create<JsPointerFrameEvent>().build(engine));
    jsSelf.setProperty("Point", Andromeda::QMetaObjectBuilder::create<JsPoint>().build(engine));

    return jsSelf;
}

}