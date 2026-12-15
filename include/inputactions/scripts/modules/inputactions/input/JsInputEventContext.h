#pragma once

#include <QObject>
#include <inputactions/inputactions_export.h>

namespace Andromeda
{
class Engine;
}

namespace InputActions
{

class InputEventContext;

class INPUTACTIONS_EXPORT JsInputEventContext : public QObject
{
    Q_OBJECT

    Q_PROPERTY(bool block READ block WRITE setBlock)
    Q_PROPERTY(bool synthetic READ synthetic)

public:
    JsInputEventContext(InputEventContext &wrappee, Andromeda::Engine &engine);
    ~JsInputEventContext();

    bool block() const;
    void setBlock(bool value);

    bool synthetic() const;

    void invalidate();

private:
    bool ensureObjectIsValid() const;

    InputEventContext *m_wrappee;
    Andromeda::Engine &m_engine;
};

}