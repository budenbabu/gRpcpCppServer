#pragma once
#include <string>
#include "../App/AppCofig.h"
#include "IAuthenticator.h"

class Authenticator final: public IAuthenticator{
    std::string m_expectedKey;    
public:
    explicit Authenticator(AppCofig& config);
    bool Authentication(const grpc::ServerContext& context)const override;
};

//*PLeZ@8Vv8HjSsN