#pragma once
#include <string>
#include "../App/Config/SecurityConfigLoader.h"
#include "../Logger/Logger.h"
#include "IAuthenticator.h"

class Authenticator final: public IAuthenticator{
    SecurityConfigLoader& m_loader;
public:
    explicit Authenticator(SecurityConfigLoader& loader);
    std::optional<std::string> Authentication(const grpc::ServerContext& context)const override;
};

//*PLeZ@8Vv8HjSsN