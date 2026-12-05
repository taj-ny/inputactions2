#include "config/ConfigLoader.h"
#include <inputactions/InputActionsHost.h>
#include <inputactions/input/InputBackend.h>

namespace InputActions
{

InputActionsHost::InputActionsHost(InputBackendFactory inputBackendFactory)
    : m_inputBackendFactory(std::move(inputBackendFactory))
{
    s_instance = this;
    ConfigLoader::instance().load();
}

InputActionsHost::~InputActionsHost()
{
    ConfigLoader::destroyInstance();
}

std::unique_ptr<InputBackend> InputActionsHost::createInputBackend()
{
    return m_inputBackendFactory();
}

}