#pragma once

#include <QFuture>
#include <inputactions/inputactions_export.h>

namespace InputActions
{

class PluginInitEvent;
class PluginPostEvent;

class INPUTACTIONS_EXPORT Plugin
{
public:
    virtual ~Plugin() = default;

    virtual QFuture<void> inputActionsInit(PluginInitEvent &event) { return QtFuture::makeReadyVoidFuture(); }
    virtual QFuture<void> inputActionsPostInit(PluginInitEvent &event) { return QtFuture::makeReadyVoidFuture(); }

protected:
    Plugin() = default;
};

}