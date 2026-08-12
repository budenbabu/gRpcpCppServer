#include "ConfigAuthorizer.h"

ConfigAuthorizer::ConfigAuthorizer(SecurityConfigLoader& loader):m_loader(loader){}

bool ConfigAuthorizer::CanSubscribe(std::string_view clientid, uint64_t login) const
{
    if (!m_loader.options) return false;
    const auto& clients = m_loader.options->clients;
    const auto it = clients.find(std::string(clientid));
    if (it == clients.end()) return false;
    const auto& cfg = it->second;
    return cfg.allowAll || cfg.allowedLogins.contains(login);
}

bool ConfigAuthorizer::CanSubscribeAll(std::string_view clientID) const
{
    if (!m_loader.options) return false;
    const auto& clients = m_loader.options->clients;
    const auto it = clients.find(std::string(clientID));
    if (it == clients.end()) return false;
    return it->second.allowAll;
}
