#pragma once

#include <boost\di.hpp>

struct HOST{};
struct PORT{};
struct APIKEY{};

struct AppCofig{
    //std::string m_path;
    std::string m_host;
    std::uint16_t m_port;
    std::string m_apikey;
    BOOST_DI_INJECT(AppCofig,(named=APIKEY{})std::string apikey,(named=HOST{})std::string host,(named=PORT{}) std::uint16_t port):
        m_apikey(apikey),m_host(host),m_port(port){}
};