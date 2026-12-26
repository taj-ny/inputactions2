#include "config/ConfigLoader.h"
#include <inputactions/InputActionsHost.h>
#include <inputactions/input/Input.h>

namespace InputActions
{

InputActionsHost::InputActionsHost(QString id, InputFactory inputFactory)
    : m_id(id)
    , m_inputFactory(inputFactory)
{
    s_instance = this;
    ConfigLoader::instance().load();
}

InputActionsHost::~InputActionsHost()
{
    ConfigLoader::destroyInstance();
}

Input *InputActionsHost::createInput()
{
    return m_inputFactory();
}

}