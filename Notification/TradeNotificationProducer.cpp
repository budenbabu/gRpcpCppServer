#include "TradeNotificationProducer.h"

void TradeNotificationProducer::OnTradeOpen(const TradeEvent& trade)
{
    publish(trade);
}

void TradeNotificationProducer::publish(const TradeEvent &event)
{
    notifier::TradeNotification notification;
    notification.set_login(event.login);
    notification.set_deal(event.deal);
    notification.set_position(event.position);
    notification.set_symbol(event.symbol);
    notification.set_volume(event.volume);
    notification.set_open_price(event.openPrice);
    notification.set_action(event.action == TradeAction::Buy?"BUY":"SELL");    
    m_publisher.Publish(notification);
}

void TradeNotificationProducer::OnTradeRecieved(const TradeEvent &trade){ publish(trade); }

TradeNotificationProducer::TradeNotificationProducer(TradeSignal &signals, ITradeNotificationPublisher &publisher) : m_publisher(publisher)
{
    m_recivedConnection=signals.TradeRecieved.connect([this](const TradeEvent& trade){
        OnTradeRecieved(trade);
    });
    m_openedConnection=signals.TradeOpened.connect([this](const TradeEvent& trade){
        OnTradeOpen(trade);
    });
}
