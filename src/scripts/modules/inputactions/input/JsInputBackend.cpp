#include <inputactions/input/InputBackend.h>
#include <inputactions/scripts/modules/inputactions/input/JsInputBackend.h>
#include <inputactions/scripts/modules/inputactions/input/JsInputEvent.h>
#include <inputactions/scripts/modules/inputactions/input/JsInputEventHandler.h>

namespace InputActions
{

JsInputBackend::JsInputBackend(InputBackend &parent, Andromeda::Engine &engine)
    : m_parent(parent)
    , m_engine(engine)
{
}

JsInputBackend::~JsInputBackend() = default;

void JsInputBackend::installInputEventHandler(const QJSValue &handler, uint32_t position)
{
    auto eventHandler = std::make_unique<JsInputEventHandler>(handler, m_engine);
    eventHandler->initialize();
    m_parent.installInputEventHandler(*eventHandler, position);
    m_eventHandlers.push_back(std::move(eventHandler));
}

void JsInputBackend::uninstallInputEventHandler(const QJSValue &handler)
{
    std::erase_if(m_eventHandlers, [this, handler](const auto &eventHandler) {
        if (eventHandler->object().strictlyEquals(handler)) {
            m_parent.uninstallInputEventHandler(*eventHandler);
            return true;
        }
        return false;
    });
}

void JsInputBackend::processEvent(QJSValue event, QJSValue startObject, bool skipOne)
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
    m_parent.processEvent(actualEvent.parent(), start, skipOne);
}

}