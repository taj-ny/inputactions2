#pragma once

#include <andromeda/modules/QObjectBuiltinModule.h>
#include <inputactions/scripts/modules/inputactions/input/JsInput.h>

namespace InputActions
{

class ConfigWatcher;
class Input;

class InputActionsModule : public Andromeda::QObjectBuiltinModule
{
    Q_OBJECT

    Q_PROPERTY(JsInput *input READ input)

public:
    InputActionsModule(Input &input, Andromeda::Engine &engine);

    JsInput *input() { return &m_input; }

    void initialize(QJSValue &self) override;

private:
    JsInput m_input;
    Andromeda::Engine &m_engine;
};

}