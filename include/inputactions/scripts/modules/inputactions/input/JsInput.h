#pragma once

#include <QJSValue>
#include <QObject>
#include <inputactions/inputactions_export.h>

namespace Andromeda
{
class Engine;
}

namespace InputActions
{

class Input;
class JsInputEvent;
class JsInputEventHandler;

class INPUTACTIONS_EXPORT JsInput : public QObject
{
    Q_OBJECT

public:
    JsInput(Input &parent, Andromeda::Engine &engine);
    ~JsInput();

    Q_INVOKABLE void installInputEventHandler(const QJSValue &handler, uint32_t position);
    Q_INVOKABLE void uninstallInputEventHandler(const QJSValue &handler);

    Q_INVOKABLE void processEvent(QJSValue event, QJSValue startObject = QJSValue::UndefinedValue, bool skipOne = false);

private:
    std::vector<std::unique_ptr<JsInputEventHandler>> m_eventHandlers;
    Input &m_parent;
    Andromeda::Engine &m_engine;
};

}