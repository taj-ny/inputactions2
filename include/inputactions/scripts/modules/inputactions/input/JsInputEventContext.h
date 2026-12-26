#pragma once

#include <QJSValue>
#include <QObject>
#include <andromeda/memory/CopyOnDeleteRef.h>
#include <inputactions/input/InputEventContext.h>
#include <inputactions/inputactions_export.h>

namespace Andromeda
{
class Engine;
}

namespace InputActions
{

class JsInputEvent;

class INPUTACTIONS_EXPORT JsInputEventContext : public QObject
{
    Q_OBJECT

    Q_PROPERTY(bool block READ block WRITE setBlock)
    Q_PROPERTY(bool synthetic READ synthetic)

public:
    JsInputEventContext(Andromeda::CopyOnDeleteRef<InputEventContext> wrappee, Andromeda::Engine &engine);
    ~JsInputEventContext();

    bool block() const;
    void setBlock(bool value);

    bool synthetic() const;

    Q_INVOKABLE void processEvent(JsInputEvent *event);

private:
    Andromeda::CopyOnDeleteRef<InputEventContext> m_wrappee;
    Andromeda::Engine &m_engine;
};

}