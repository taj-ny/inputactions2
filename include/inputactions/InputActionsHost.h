#pragma once

#include <QObject>
#include <inputactions/inputactions_export.h>

namespace InputActions
{

class Config;
class Input;

class INPUTACTIONS_EXPORT InputActionsHost
{
    using InputFactory = std::function<std::unique_ptr<Input>()>;

public:
    InputActionsHost(InputFactory inputFactory);
    ~InputActionsHost();

    static InputActionsHost &instance() { return *s_instance; }

    std::unique_ptr<Input> createInput();

private:
    InputFactory m_inputFactory;

    inline static InputActionsHost *s_instance;
};

}