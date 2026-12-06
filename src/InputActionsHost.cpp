#include "config/ConfigLoader.h"
#include <inputactions/InputActionsHost.h>
#include <inputactions/input/Input.h>

namespace InputActions
{

InputActionsHost::InputActionsHost(InputFactory inputFactory)
    : m_inputFactory(inputFactory)
{
    s_instance = this;
    ConfigLoader::instance().load();
}

InputActionsHost::~InputActionsHost()
{
    ConfigLoader::destroyInstance();
}

std::unique_ptr<Input> InputActionsHost::createInput()
{
    return m_inputFactory();
}

}