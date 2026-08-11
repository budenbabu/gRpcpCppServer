#pragma once

#include <grpcpp\grpcpp.h>

class IAuthenticator{
public:
    virtual ~IAuthenticator()=default;
    virtual bool Authentication(const grpc::ServerContext& context)const=0;
};