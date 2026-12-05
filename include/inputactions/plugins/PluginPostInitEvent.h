#pragma once

#include <QtClassHelperMacros>
#include <inputactions/inputactions_export.h>

namespace InputActions
{

class INPUTACTIONS_EXPORT PluginPostInitEvent
{
public:
    PluginPostInitEvent() = default;

private:
    Q_DISABLE_COPY_MOVE(PluginPostInitEvent)
};

}