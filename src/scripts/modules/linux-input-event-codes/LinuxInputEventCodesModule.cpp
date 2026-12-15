#include "LinuxInputEventCodesModule.h"
#include "linux-input-event-codes.h"
#include <andromeda/Engine.h>

namespace InputActions
{

QJSValue LinuxInputEventCodesModule::create(Andromeda::Engine &engine)
{
    auto self = engine.qtEngine().newObject();
    for (const auto &[name, value] : LINUX_INPUT_EVENT_CODES) {
        self.setProperty(name, value);
    }
    return self;
}

}