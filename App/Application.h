#pragma once

#include <boost\di.hpp>
#include <atomic>
#include <cstdint>
#include <memory>
#include <string>
#include <thread>
#include <random>
#include "../Signals/TradeSignals.h"
#include "../Dispatcher/GrpcNotificationDispatcher.h"
#include "../Notification/TradeNotificationProducer.h"
#include "../Grpc/GrpcServer.h"


namespace di=boost::di;

class Application{
    GrpcServer& m_server;       
    TradeSignal& m_signals;
    GrpcSessionManager& m_manager;
    std::atomic_bool m_stopping{false};
    std::jthread m_servrThread;
    GrpcNotificationDispatcher& m_dispatcher;
    std::uint64_t getLoginid();
public:
    Application(GrpcServer& server,GrpcNotificationDispatcher& dispatcher,GrpcSessionManager& manager,TradeSignal& signals,TradeNotificationProducer& produces);    
    ~Application();

    Application(const Application&)=delete;
    Application& operator=(const Application&)=delete;

    void Run();
    void send();
    void stop();
};