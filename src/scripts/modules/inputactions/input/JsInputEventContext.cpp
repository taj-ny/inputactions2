#include <andromeda/Engine.h>
#include <inputactions/input/InputEventContext.h>
#include <inputactions/scripts/modules/inputactions/input/JsInputEventContext.h>

namespace InputActions
{

JsInputEventContext::JsInputEventContext(InputEventContext &wrappee, Andromeda::Engine &engine)
    : m_wrappee(&wrappee)
    , m_engine(engine)
{
}

JsInputEventContext::~JsInputEventContext() = default;

bool JsInputEventContext::block() const
{
    if (!ensureObjectIsValid()) {
        return false;
    }
    return m_wrappee->block();
}

void JsInputEventContext::setBlock(bool value)
{
    if (!ensureObjectIsValid()) {
        return;
    }
    m_wrappee->setBlock(value);
}

bool JsInputEventContext::synthetic() const
{
    if (!ensureObjectIsValid()) {
        return false;
    }
    return m_wrappee->synthetic();
}

void JsInputEventContext::invalidate()
{
    m_wrappee = {};
}

bool JsInputEventContext::ensureObjectIsValid() const
{
    if (!m_wrappee) {
        m_engine.qtEngine().throwError(QString("This C++ object referenced by this wrapper has been deleted and can no longer be used."));
        return false;
    }

    return true;
}

}