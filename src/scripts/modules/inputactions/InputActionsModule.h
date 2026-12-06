#pragma once

#include <andromeda/modules/QObjectBuiltinModule.h>
#include <inputactions/scripts/modules/inputactions/input/JsInputBackend.h>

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

    void initialize(QJSValue &self) override;

private:
    JsInputBackend m_inputBackend;
    Andromeda::Engine &m_engine;
};

}