#pragma once

#include <QJSValue>

namespace Andromeda
{
class Engine;
}

namespace InputActions
{

class XkbCommonKeySymsModule
{
public:
    static QJSValue create(Andromeda::Engine &engine);

private:
    XkbCommonKeySymsModule() = default;
};

}