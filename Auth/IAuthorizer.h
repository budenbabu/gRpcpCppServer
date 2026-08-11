#pragma once

#include <string>

class IAuthorizer{
public:
    virtual ~IAuthorizer()=default;
    virtual bool CanSubscribe(std::string_view clientID,std::uint64_t login)const =0;
    virtual bool CanSubscribeAll(std::string_view clientid)const=0;
};