#pragma once

#include <grpcpp\grpcpp.h>

class IAuthenticator{
public:
    virtual ~IAuthenticator()=default;
    virtual std::optional<std::string> Authentication(const grpc::ServerContext& context)const=0;
};