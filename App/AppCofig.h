#pragma once

#include <boost\di.hpp>

struct HOST{};
struct PORT{};
struct APIKEY{};
struct PATH{};

struct AppCofig{
    //std::string m_path;
    std::string m_host;
    std::uint16_t m_port;
    std::string m_apikey;
    std::string m_path;
    BOOST_DI_INJECT(AppCofig,(named=APIKEY{})std::string apikey,(named=PATH{})std::string path,(named=HOST{})std::string host,(named=PORT{}) std::uint16_t port): 
            m_apikey(apikey),m_path(path),m_host(host),m_port(port){}
};