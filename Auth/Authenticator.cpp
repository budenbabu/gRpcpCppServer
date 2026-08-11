#include "Authenticator.h"

Authenticator::Authenticator(AppCofig &config):m_expectedKey(config.m_apikey){}

bool Authenticator::Authentication(const grpc::ServerContext &context) const
{
    const auto metadata=context.client_metadata();
    const auto it=metadata.find("authorization");
    if(it==metadata.end()) return false;

    const std::string value(it->second.data(),it->second.length());
    constexpr std::string_view perfix="Bearer ";
    if(!value.starts_with(perfix)) return false;
    const auto key=std::string_view(value).substr(perfix.size());    
    return key==m_expectedKey;
}
