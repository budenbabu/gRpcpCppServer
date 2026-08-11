#pragma once

#pragma warning(push)
#pragma warning(disable: 4251)
#pragma warning(disable: 4267)
#include "../proto/notifier.grpc.pb.h"
#pragma warning(pop)

class INotificationDispatcher{
public:
    virtual ~INotificationDispatcher()=default;
    virtual void Dispatch(notifier::ServerMessage msg)=0;
};