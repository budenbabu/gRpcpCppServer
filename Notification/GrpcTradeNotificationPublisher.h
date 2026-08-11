#pragma once

#include "ITradeNotificationPublisher.h"
#include "../Dispatcher/GrpcNotificationDispatcher.h"

//class GrpcSessionManager;

class GrpcTradeNotificationPublisher final: public ITradeNotificationPublisher{
    //GrpcSessionManager& m_manager;
    INotificationDispatcher& m_dispather;
public:
    explicit GrpcTradeNotificationPublisher(INotificationDispatcher& dispather);
    void Publish(const notifier::TradeNotification& notification)override;
};