#include "GrpcSessionManager.h"
#include "GrpcSession.h"

#include <vector>

void GrpcSessionManager::LivenessLoop()
{   
    std::vector<GrpcSession*> stateSessions;
    {
        std::lock_guard lock(m_mtx);
        for(auto& [id,ss]: m_sessions)
            if(!ss->IsAlive(m_heartbeatTimeout)){
                Logger::Info("[SESSION] Session timed out. Id=",id);
                stateSessions.push_back(ss);
            }
    }
    for(auto* ss: stateSessions) ss->Shutdown();
}

void GrpcSessionManager::Broadcast(const notifier::ServerMessage &message)
{
    std::lock_guard lock(m_mtx);   
    if(!message.has_trade()) return;
    const auto& trade=message.trade();
    for(auto& [id,ss]: m_sessions){        
        if(ss==nullptr) continue;
        
        if(!ss->IsSubscriber(trade.login())){
            continue;
        }
        ss->Send(message);
    }    
}

SessionId GrpcSessionManager::Register(GrpcSession *session)
{
    if(session==nullptr)
        throw std::invalid_argument("Canot register null GrpSession");
    std::unique_lock lock(m_mtx);
    const SessionId id=m_nextSessionId++;
    m_sessions.emplace(id,session);
    Logger::Info("[Session] Registered ID: ",id," Active= ",m_sessions.size());
    return id;
}

void GrpcSessionManager::Unregister(SessionId id){
    std::unique_lock lock(m_mtx);
    if(auto it=m_sessions.find(id);it==m_sessions.end()){
        return;
    }else{
        m_sessions.erase(it);
        Logger::Info("[SESSION] Unregistered. Id=",id," Active=",m_sessions.size());
    }
}

void GrpcSessionManager::disconnectALL()
{

    std::vector<GrpcSession*> sessions;
    {
        std::shared_lock lock(m_mtx);
        sessions.reserve(m_sessions.size());
        for (const auto& [id, session] : m_sessions) {
            (void)id;
            sessions.push_back(session);
        }
        m_sessions.clear();
    }
    Logger::Info("[SESSION] Disconnecting ",sessions.size()," sessions...");
    for (auto* session : sessions) {
        if (session == nullptr) {
            continue;
        }        
        session->Shutdown();
    }
}

void GrpcSessionManager::StartLivenessMonitor()
{
    if(m_livenessThread.joinable()) return;

    m_livenessThread=std::jthread([this](std::stop_token token){
        while (!token.stop_requested())
        {
            std::this_thread::sleep_for(std::chrono::seconds(5));
            if(token.stop_requested()) break;
        }
        LivenessLoop();
    });
}

void GrpcSessionManager::StopLivenessMonitor()
{
    if(!m_livenessThread.joinable()) return;
    m_livenessThread.request_stop();
    m_livenessThread.join();
    Logger::Info("[SESSION] Liveness monitor stopped");
}

std::size_t GrpcSessionManager::Count()const{
    std::shared_lock lock(m_mtx);
    return m_sessions.size();
}