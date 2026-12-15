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
    static QJSValue create(Input &input, Andromeda::Engine &engine);

    JsInput *input() { return &m_input; }

private:
    InputActionsModule(Input &input, Andromeda::Engine &engine);

    JsInput m_input;
};

}