#include "GrpcTradeNotificationPublisher.h"
//#include "../Grpc/GrpcSessionManager.h"

//GrpcTradeNotificationPublisher::GrpcTradeNotificationPublisher(GrpcSessionManager &manager):m_manager(manager){}

GrpcTradeNotificationPublisher::GrpcTradeNotificationPublisher(INotificationDispatcher &dispather):m_dispather(dispather){}

void GrpcTradeNotificationPublisher::Publish(const notifier::TradeNotification &notification)
{

    notifier::ServerMessage message;
    *message.mutable_trade()=notification;
    m_dispather.Dispatch(std::move(message));
    // Logger::Info("Timer: ",m_manager.Count());
    // if(m_manager.Count() > 0){
    //     notifier::ServerMessage message;
    //     *message.mutable_trade()=notification;
    //     m_manager.Broadcast(message);
    // }
}
