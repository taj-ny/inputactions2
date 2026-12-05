#pragma once

#include <QObject>
#include <inputactions/inputactions_export.h>

namespace InputActions
{

class Config;
class InputBackend;

class INPUTACTIONS_EXPORT InputActionsHost
{
    using InputBackendFactory = std::function<std::unique_ptr<InputBackend>()>;

public:
    InputActionsHost(InputBackendFactory inputBackendFactory);
    ~InputActionsHost();

    static InputActionsHost &instance() { return *s_instance; }

    std::unique_ptr<InputBackend> createInputBackend();

private:
    InputBackendFactory m_inputBackendFactory;

    inline static InputActionsHost *s_instance;
};

}