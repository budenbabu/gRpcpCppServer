#pragma once

#include "IAuthorizer.h"
#include "../App/Config/SecurityConfigLoader.h"

class ConfigAuthorizer final: public IAuthorizer{
    //AuthorizationOptions& m_option;
    SecurityConfigLoader& m_loader;
public:
    explicit ConfigAuthorizer(SecurityConfigLoader& loader);
    bool CanSubscribe(std::string_view clientid,uint64_t login)const override;
    bool CanSubscribeAll(std::string_view clientID)const override;
};