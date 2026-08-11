#pragma once

#include "../Signals/TradeSignals.h"
#include "../Notification/ITradeNotificationPublisher.h"

class TradeNotificationProducer{
    ITradeNotificationPublisher& m_publisher;

    boost::signals2::scoped_connection m_recivedConnection;
    void OnTradeRecieved(const TradeEvent& trade);

    boost::signals2::scoped_connection m_openedConnection;
    void OnTradeOpen(const TradeEvent&);

    
public:
    explicit TradeNotificationProducer(TradeSignal& signals,ITradeNotificationPublisher& publisher);    
    void publish(const TradeEvent& event);
};