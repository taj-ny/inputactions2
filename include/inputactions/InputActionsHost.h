#pragma once

#include <QObject>
#include <inputactions/inputactions_export.h>

namespace InputActions
{

class Config;
class Input;

class INPUTACTIONS_EXPORT InputActionsHost
{
    using InputFactory = std::function<Input *()>;

public:
    InputActionsHost(QString id, InputFactory inputFactory);
    ~InputActionsHost();

    static InputActionsHost &instance() { return *s_instance; }

    QString id() const { return m_id; }

    Input *createInput();

private:
    QString m_id;
    InputFactory m_inputFactory;

    inline static InputActionsHost *s_instance;
};

}