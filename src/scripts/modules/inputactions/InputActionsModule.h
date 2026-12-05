#pragma once

#include "input/JsInputBackend.h"
#include <andromeda/modules/QObjectBuiltinModule.h>

namespace InputActions
{

class ConfigWatcher;
class InputBackend;

class InputActionsModule : public Andromeda::QObjectBuiltinModule
{
    Q_OBJECT

    Q_PROPERTY(JsInputBackend *inputBackend READ inputBackend)

public:
    InputActionsModule(InputBackend &inputBackend, Andromeda::Engine &engine);

    JsInputBackend *inputBackend() { return &m_inputBackend; }

private:
    JsInputBackend m_inputBackend;
};

}