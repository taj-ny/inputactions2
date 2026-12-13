#include "InputActionsModule.h"
#include <QJSEngine>
#include <andromeda/Engine.h>
#include <andromeda/type-builders/QMetaObjectBuilder.h>
#include <inputactions/scripts/modules/inputactions/JsPoint.h>
#include <inputactions/scripts/modules/inputactions/input/JsInputEvent.h>

namespace InputActions
{

InputActionsModule::InputActionsModule(Input &input, Andromeda::Engine &engine)
    : Andromeda::QObjectBuiltinModule("inputactions")
    , m_input(input, engine)
    , m_engine(engine)
{
    QJSEngine::setObjectOwnership(&m_input, QJSEngine::CppOwnership);
}

void InputActionsModule::initialize(QJSValue &self)
{
    Andromeda::QObjectBuiltinModule::initialize(self);

    // clang-format off
    Andromeda::QMetaObjectBuilder::create<JsKeyboardKeyEvent>()
        .setName("KeyboardKeyEvent")
        .buildAndSetOn(self, m_engine);

    Andromeda::QMetaObjectBuilder::create<JsPointerButtonEvent>()
        .setName("PointerButtonEvent")
        .buildAndSetOn(self, m_engine);

    Andromeda::QMetaObjectBuilder::create<JsPointerMotionEvent>()
        .setName("PointerMotionEvent")
        .buildAndSetOn(self, m_engine);

    Andromeda::QMetaObjectBuilder::create<JsPointerFrameEvent>()
        .setName("PointerFrameEvent")
        .buildAndSetOn(self, m_engine);

    Andromeda::QMetaObjectBuilder::create<JsPoint>()
        .setName("Point")
        .buildAndSetOn(self, m_engine);
    // clang-format on
}

}