#pragma once

#include <andromeda/modules/QJSValueBuiltinModule.h>

namespace InputActions
{

class LinuxInputEventCodesModule : public Andromeda::QJSValueBuiltinModule
{
public:
    LinuxInputEventCodesModule();

    void initialize(QJSValue &self) override;
};

}