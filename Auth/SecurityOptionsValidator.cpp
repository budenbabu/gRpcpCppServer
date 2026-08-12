#include "SecurityOptionsValidator.h"

void SecurityOptionsValidator::ValidateClient(const std::string &clientID, const ns::ClientSecurity &client, std::unordered_set<std::string> &apiKey)
{
    if(clientID.empty()) throw std::runtime_error("Security configuration contains an empty client ID");
    if(client.apiKey.empty()) throw std::runtime_error( "Missing API key for client: " + clientID);

    const auto [_,inserted]=apiKey.insert(client.apiKey);

    if(!inserted) throw std::runtime_error("Duplicate API key detected for client: " +clientID);

    for(const auto login: client.allowedLogins)
        if(login==0) throw std::runtime_error( "Invalid login ID 0 for client: " +clientID);
}

void SecurityOptionsValidator::validate(const ns::SecurityOptions &option)
{
    if(option.clients.empty()) throw std::runtime_error("Security configuration contains no clients");
    std::unordered_set<std::string> apiKey;

    for(const auto& [ClientId,client]: option.clients) 
    try{
        ValidateClient(ClientId,client,apiKey);
    }catch(const std::exception& ex){
        Logger::Info("Client",ClientId,"Exception: ",ex.what());
    }
}
