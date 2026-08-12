#include "Authenticator.h"

Authenticator::Authenticator(SecurityConfigLoader& loader):m_loader(loader){}

std::optional<std::string> Authenticator::Authentication(const grpc::ServerContext& context) const
{
    const auto metadata = context.client_metadata();
    const auto it = metadata.find("authorization");
    if (it == metadata.end()) {
        return std::nullopt;
    }

    const std::string_view value(it->second.data(), it->second.length());
    constexpr std::string_view prefix = "Bearer ";
    if (!value.starts_with(prefix)) {
        return std::nullopt;
    }

    if (!m_loader.options) {
        return std::nullopt;
    }

    const auto key = value.substr(prefix.size());
    for (const auto& [clientId, client] : m_loader.options->clients) {
        if (client.apiKey == key) {
            Logger::Info("[AUTH] Client authenticated: ", clientId);
            return clientId;
        }
    }

    Logger::Info("[AUTH] Invalid API key");
    return std::nullopt;
}
