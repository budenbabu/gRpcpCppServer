#pragma once
#include <unordered_set>
#include <string>

#include <nlohmann/json.hpp>

namespace ns{

    struct StringHash {
        using is_transparent = void;
        size_t operator()(std::string_view txt) const { return std::hash<std::string_view>{}(txt); }
    };
    struct ClientSecurity
    {
        std::string apiKey;
        bool allowAll{false};
        std::unordered_set<std::uint64_t> allowedLogins;
        NLOHMANN_DEFINE_TYPE_INTRUSIVE(ClientSecurity,apiKey,allowAll,allowedLogins)
    };   

    struct SecurityOptions
    {
        std::unordered_map<std::string,ns::ClientSecurity> clients;
        NLOHMANN_DEFINE_TYPE_INTRUSIVE(SecurityOptions,clients)
    };
}
