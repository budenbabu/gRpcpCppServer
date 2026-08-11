#pragma once

#include <cstdint>
#include <cstddef>
#include <iostream>
#include <shared_mutex>
#include <unordered_map>
#include <chrono>
#include "../Logger/Logger.h"
#include "ICompletionHandler.h"



#pragma warning(push)
#pragma warning(disable: 4251)
#pragma warning(disable: 4267)
#include "../proto/notifier.grpc.pb.h"
#pragma warning(pop)


class GrpcSession;

using SessionId=std::uint64_t;
 using Clock = ICompletionHandler::Clock;

class GrpcSessionManager{    
    SessionId m_nextSessionId{1};
    mutable std::shared_mutex m_mtx;
    std::jthread m_livenessThread;
    std::chrono::seconds m_heartbeatTimeout{30};
    std::unordered_map<SessionId,GrpcSession*> m_sessions;

    void LivenessLoop();
public:
   
    GrpcSessionManager()=default;
    GrpcSessionManager(const GrpcSessionManager&)=delete;
    GrpcSessionManager& operator=(const GrpcSessionManager&)=delete;
    void Broadcast(const notifier::ServerMessage& message);
    SessionId Register(GrpcSession* session);
    void Unregister(SessionId ssid);
    void disconnectALL();

    void StartLivenessMonitor();
    void StopLivenessMonitor();
    std::size_t Count()const;    
};