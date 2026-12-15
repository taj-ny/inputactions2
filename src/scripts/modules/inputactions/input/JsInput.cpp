#include <inputactions/input/Input.h>
#include <inputactions/scripts/modules/inputactions/input/JsInput.h>
#include <inputactions/scripts/modules/inputactions/input/JsInputEvent.h>
#include <inputactions/scripts/modules/inputactions/input/JsInputEventHandler.h>

namespace InputActions
{

JsInput::JsInput(Input &wrappee, Andromeda::Engine &engine)
    : m_wrappee(wrappee)
    , m_engine(engine)
{
}

JsInput::~JsInput() = default;

void JsInput::installInputEventHandler(const QJSValue &handler, uint32_t position)
{
    auto eventHandler = std::make_unique<JsInputEventHandler>(handler, m_engine);
    eventHandler->initialize();
    m_wrappee.installInputEventHandler(*eventHandler, position);
    m_eventHandlers.push_back(std::move(eventHandler));
}

void JsInput::uninstallInputEventHandler(const QJSValue &handler)
{
    std::erase_if(m_eventHandlers, [this, handler](const auto &eventHandler) {
        if (eventHandler->object().strictlyEquals(handler)) {
            m_wrappee.uninstallInputEventHandler(*eventHandler);
            return true;
        }
        return false;
    });
}

void JsInput::processEvent(QJSValue event, QJSValue startObject, bool skipOne)
{
    InputEventHandler *start{};
    if (!startObject.isUndefined()) {
        for (const auto &handler : m_eventHandlers) {
            if (handler->object().strictlyEquals(startObject)) {
                start = handler.get();
            }
        }
    }

    const auto variant = event.toVariant();
    const auto &actualEvent = *static_cast<const JsInputEvent *>(variant.data());
    m_wrappee.processEvent(actualEvent.wrappee(), start, skipOne);
}

}