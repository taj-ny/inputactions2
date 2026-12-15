#pragma once

#include <QJSValue>

namespace Andromeda
{
class Engine;
}

namespace InputActions
{

class LinuxInputEventCodesModule
{
public:
    static QJSValue create(Andromeda::Engine &engine);

private:
    LinuxInputEventCodesModule() = default;
};

}