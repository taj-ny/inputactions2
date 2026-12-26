#include "XkbCommonKeySymsModule.h"
#include "xkbcommon-keysyms.h"
#include <andromeda/Engine.h>

namespace InputActions
{

QJSValue XkbCommonKeySymsModule::create(Andromeda::Engine &engine)
{
    auto self = engine.qtEngine().newObject();
    for (const auto &[name, value] : XKBCOMMON_KEYSYMS) {
        self.setProperty(name, value);
    }
    return self;
}

}