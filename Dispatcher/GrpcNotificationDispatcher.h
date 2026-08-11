#pragma once

#include <shared_mutex>
#include <grpcpp\alarm.h>
#include "INotificationDispatcher.h"
#include "../Grpc/ICompletionHandler.h"

class GrpcSessionManager;

class GrpcNotificationDispatcher final: public INotificationDispatcher{
    grpc::ServerCompletionQueue* m_complitionQueue{nullptr};
    GrpcSessionManager& m_manager;
    std::atomic_bool m_stopping{false};
    mutable std::shared_mutex m_mtx;

    class DispatachTag final: public ICompletionHandler{
        GrpcSessionManager& m_manager;
        notifier::ServerMessage m_message;
        grpc::Alarm m_alarm;
    public:
        DispatachTag(GrpcSessionManager& manager,notifier::ServerMessage message);
        void Schedule(grpc::ServerCompletionQueue& comletionQueue);
        void Proceed(bool ok) override;
    };


public:
    GrpcNotificationDispatcher(GrpcSessionManager& manager);
    ~GrpcNotificationDispatcher();
    void SetcompletionQueue(grpc::ServerCompletionQueue& completionQueue);
    void Dispatch(notifier::ServerMessage message);
    void stop();
    [[nodiscard]]
    bool IsStoppping()const noexcept;
};