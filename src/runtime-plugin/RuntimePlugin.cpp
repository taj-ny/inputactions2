#include "RuntimePlugin.h"
#include "scripts/modules/inputactions/InputActionsModule.h"
#include "scripts/modules/linux-input-event-codes/LinuxInputEventCodesModule.h"
#include "scripts/modules/xkbcommon/XkbCommonKeySymsModule.h"
#include <andromeda/Engine.h>
#include <andromeda/extensions/ExtensionMetadata.h>
#include <andromeda/plugins/runtime/RuntimePluginInitEvent.h>

namespace InputActions
{

RuntimePlugin::RuntimePlugin(Input &input)
    : m_input(input)
{
}

QFuture<void> RuntimePlugin::runtimeInit(Andromeda::RuntimePluginInitEvent &event)
{
    event.registerBuiltinModule("inputactions", InputActionsModule::create(m_input, event.engine()));
    event.registerBuiltinModule("linux/input-event-codes", LinuxInputEventCodesModule::create(event.engine()));
    event.registerBuiltinModule("xkbcommon/keysyms", XkbCommonKeySymsModule::create(event.engine()));
    return QtFuture::makeReadyVoidFuture();
}

Andromeda::ExtensionMetadata RuntimePlugin::metadata()
{
    return {"org.inputactions.runtime-plugin"};
}

}