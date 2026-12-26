#include <andromeda/Engine.h>
#include <inputactions/input/InputEventContext.h>
#include <inputactions/scripts/modules/inputactions/input/JsInputEvent.h>
#include <inputactions/scripts/modules/inputactions/input/JsInputEventContext.h>

namespace InputActions
{

JsInputEventContext::JsInputEventContext(Andromeda::CopyOnDeleteRef<InputEventContext> wrappee, Andromeda::Engine &engine)
    : m_wrappee(wrappee)
    , m_engine(engine)
{
}

JsInputEventContext::~JsInputEventContext() = default;

void JsInputEventContext::processEvent(JsInputEvent *event)
{
    m_wrappee->processEvent(event->wrappee());
}

bool JsInputEventContext::block() const
{
    return m_wrappee->block();
}

void JsInputEventContext::setBlock(bool value)
{
    m_wrappee->setBlock(value);
}

bool JsInputEventContext::synthetic() const
{
    return m_wrappee->synthetic();
}

}