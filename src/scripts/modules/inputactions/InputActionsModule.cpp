#include "InputActionsModule.h"
#include <QJSEngine>
#include <andromeda/Engine.h>
#include <inputactions/scripts/modules/inputactions/JsPoint.h>
#include <inputactions/scripts/modules/inputactions/input/JsInputEvent.h>

namespace InputActions
{

InputActionsModule::InputActionsModule(InputBackend &inputBackend, Andromeda::Engine &engine)
    : Andromeda::QObjectBuiltinModule("inputactions")
    , m_inputBackend(inputBackend, engine)
    , m_engine(engine)
{
    QJSEngine::setObjectOwnership(&m_inputBackend, QJSEngine::CppOwnership);
}

void InputActionsModule::initialize(QJSValue &self)
{
    Andromeda::QObjectBuiltinModule::initialize(self);

    self.setProperty("KeyboardKeyEvent", m_engine.qtEngine().newQMetaObject(&JsKeyboardKeyEvent::staticMetaObject));
    self.setProperty("PointerButtonEvent", m_engine.qtEngine().newQMetaObject(&JsPointerButtonEvent::staticMetaObject));
    self.setProperty("PointerMotionEvent", m_engine.qtEngine().newQMetaObject(&JsPointerMotionEvent::staticMetaObject));
    self.setProperty("PointerFrameEvent", m_engine.qtEngine().newQMetaObject(&JsPointerFrameEvent::staticMetaObject));
    self.setProperty("Point", m_engine.qtEngine().newQMetaObject(&JsPoint::staticMetaObject));
}

}