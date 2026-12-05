#include "LinuxInputEventCodesModule.h"
#include "linux-input-event-codes.h"

namespace InputActions
{

LinuxInputEventCodesModule::LinuxInputEventCodesModule()
    : QJSValueBuiltinModule("linux/input-event-codes")
{
}

void LinuxInputEventCodesModule::initialize(QJSValue &self)
{
    for (const auto &[name, value] : LINUX_INPUT_EVENT_CODES) {
        self.setProperty(name, value);
    }
}

}