#include "RuntimePlugin.h"
#include "scripts/modules/inputactions/InputActionsModule.h"
#include "scripts/modules/linux-input-event-codes/LinuxInputEventCodesModule.h"
#include <andromeda/Engine.h>
#include <andromeda/extensions/ExtensionMetadata.h>
#include <andromeda/plugins/runtime/RuntimePluginInitEvent.h>

namespace InputActions
{

RuntimePlugin::RuntimePlugin(InputBackend &inputBackend)
    : m_inputBackend(inputBackend)
{
}

QFuture<void> RuntimePlugin::runtimeInit(Andromeda::RuntimePluginInitEvent &event)
{
    event.builtinModulesRef().push_back(std::make_unique<InputActionsModule>(m_inputBackend, event.engine()));
    event.builtinModulesRef().push_back(std::make_unique<LinuxInputEventCodesModule>());
    return QtFuture::makeReadyVoidFuture();
}

Andromeda::ExtensionMetadata RuntimePlugin::metadata()
{
    return {"org.inputactions.runtime-plugin"};
}

}