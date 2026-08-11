#pragma once

#include "IAuthorizer.h"
#include "AuthorizationOptions.h"

class ConfigAuthorizer final: public IAuthorizer{
    AuthorizationOptions& m_option;
public:
    explicit ConfigAuthorizer(AuthorizationOptions& option);
    bool CanSubscribe(std::string_view clientid,uint64_t login)const override;
    bool CanSubscribeAll(std::string_view clientID)const override;
};