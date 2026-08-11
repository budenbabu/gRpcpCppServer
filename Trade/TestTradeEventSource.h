#pragma once

#include<thread>
#include "../Logger/Logger.h"
#include "ITradeEventSource.h"
#include "../Notification/TradeNotificationProducer.h"

class TestTradeEventSource final: public ITradeEventSource{
    TradeNotificationProducer& m_producer;
    std::jthread m_thread;
    void Run(std::stop_token);
public:
    explicit TestTradeEventSource(TradeNotificationProducer& producer);
    void start()override;
    void stop()override;
};