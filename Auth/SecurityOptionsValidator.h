#pragma once

#include <stdexcept>
#include <string>
#include <unordered_set>
#include "../App/Config/ClientSecurity.h"
#include "../Logger/Logger.h"

class SecurityOptionsValidator{
    static void ValidateClient(const std::string& clientID,const ns::ClientSecurity& client,std::unordered_set<std::string>& apiKey);
public:
    static void validate(const ns::SecurityOptions& option);
};