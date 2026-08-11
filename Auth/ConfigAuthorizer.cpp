#include "ConfigAuthorizer.h"

ConfigAuthorizer::ConfigAuthorizer(AuthorizationOptions &option):m_option(option){}

bool ConfigAuthorizer::CanSubscribe(std::string_view clientid, uint64_t login) const
{
    if(const auto it=m_option.allowedLogins.find(clientid); it!=m_option.allowedLogins.end()) 
        return it->second.contains(login);    
    return false;
}

bool ConfigAuthorizer::CanSubscribeAll(std::string_view clientID) const
{
    return m_option.allowall.contains(clientID);
}
