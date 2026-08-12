#pragma once

#include <boost/di.hpp>
#include <nlohmann/json.hpp>
#include <optional>
#include <fstream>
#include "ClientSecurity.h"
#include "../AppCofig.h"
#include "../Logger/Logger.h"
#include "../Auth/SecurityOptionsValidator.h"

class SecurityConfigLoader {
public:
    std::optional<ns::SecurityOptions> options;

    BOOST_DI_INJECT(SecurityConfigLoader, (named = PATH{}) const std::string& path)
        : options(Load(path)) {}

    [[nodiscard]]
    static std::optional<ns::SecurityOptions> Load(const std::string& path) {
        try {
            std::ifstream file(path);
            if (!file.is_open()) {
                Logger::Info("[SecurityConfigLoader] Unable to open security configuration: ", path);
                return std::nullopt;
            }
            auto options=nlohmann::json::parse(file).get<ns::SecurityOptions>();                        
            SecurityOptionsValidator::validate(options);            
            Logger::Info("Size oprion: ",options.clients.size());
            return options;
        } catch (const std::exception& ex) {
            Logger::Info("[SecurityConfigLoader] Exception reading security configuration: ", ex.what());
            return std::nullopt;
        }
    }
};