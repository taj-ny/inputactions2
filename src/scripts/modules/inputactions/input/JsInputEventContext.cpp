#include <andromeda/Engine.h>
#include <inputactions/input/InputEventContext.h>
#include <inputactions/scripts/modules/inputactions/input/JsInputEventContext.h>

namespace InputActions
{

JsInputEventContext::JsInputEventContext(InputEventContext &parent, Andromeda::Engine &engine)
    : m_parent(&parent)
    , m_engine(engine)
{
}

JsInputEventContext::~JsInputEventContext() = default;

bool JsInputEventContext::block() const
{
    if (!ensureObjectIsValid()) {
        return false;
    }
    return m_parent->block();
}

void JsInputEventContext::setBlock(bool value)
{
    if (!ensureObjectIsValid()) {
        return;
    }
    m_parent->setBlock(value);
}

bool JsInputEventContext::synthetic() const
{
    if (!ensureObjectIsValid()) {
        return false;
    }
    return m_parent->synthetic();
}

void JsInputEventContext::invalidate()
{
    m_parent = {};
}

bool JsInputEventContext::ensureObjectIsValid() const
{
    if (!m_parent) {
        m_engine.qtEngine().throwError(QString("This C++ object referenced by this wrapper has been deleted and can no longer be used."));
        return false;
    }

    return true;
}

}