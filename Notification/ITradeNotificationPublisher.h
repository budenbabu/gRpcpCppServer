#pragma once

#pragma warning(push)
#pragma warning(disable: 4251)
#pragma warning(disable: 4267)
#include "../proto/notifier.grpc.pb.h"
#pragma warning(pop)


class ITradeNotificationPublisher{
public:
    virtual ~ITradeNotificationPublisher()=default;
    virtual void Publish(const notifier::TradeNotification& notification)=0;
};