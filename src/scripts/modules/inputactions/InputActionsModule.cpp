#include "InputActionsModule.h"
#include <QJSEngine>

namespace InputActions
{

InputActionsModule::InputActionsModule(InputBackend &inputBackend, Andromeda::Engine &engine)
    : Andromeda::QObjectBuiltinModule("inputactions")
    , m_inputBackend(inputBackend, engine)
{
    QJSEngine::setObjectOwnership(&m_inputBackend, QJSEngine::CppOwnership);
}

}