#pragma once

#include <QJSValue>
#include <QObject>
#include <inputactions/scripts/modules/inputactions/input/JsInput.h>

namespace Andromeda
{
class Engine;
}

namespace InputActions
{

class InputActionsModule : public QObject
{
    Q_OBJECT

    Q_PROPERTY(JsInput *input READ input)

public:
    InputActionsModule(Input &input, Andromeda::Engine &engine);

    static QJSValue create(Input &input, Andromeda::Engine &engine);

    JsInput *input() { return &m_input; }

    Q_INVOKABLE void reload();

private:
    JsInput m_input;
};

}