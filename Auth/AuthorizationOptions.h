#pragma once

#include <unordered_map>
#include <unordered_set>
#include <string>

struct StringHash {
    using is_transparent = void;
    size_t operator()(std::string_view txt) const { return std::hash<std::string_view>{}(txt); }
};

struct AuthorizationOptions{
    std::unordered_map<std::string_view,std::unordered_set<uint64_t>,StringHash,std::equal_to<>> allowedLogins;
    std::unordered_set<std::string_view,StringHash,std::equal_to<>> allowall;

    AuthorizationOptions();
};