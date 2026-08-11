#include "GrpcNotificationDispatcher.h"
#include "../Grpc/GrpcSessionManager.h"
#include "../Logger/Logger.h"

GrpcNotificationDispatcher::GrpcNotificationDispatcher(GrpcSessionManager &manager):m_manager(manager){
    Logger::Info("[DISPATCCHER] Created");
}

GrpcNotificationDispatcher::~GrpcNotificationDispatcher()
{
    stop();
    Logger::Info("[DISPATCHER] Destroyed");
}

void GrpcNotificationDispatcher::SetcompletionQueue(grpc::ServerCompletionQueue &completionQueue)
{
    std::lock_guard lock(m_mtx);
    if(m_stopping.load(std::memory_order_acquire)){
        Logger::Info("[DISPATCHER] Cannot configure CompletionQueue. Dispatcher is stopping");
        return;
    }
    m_complitionQueue=&completionQueue;
    Logger::Info("[DISPATCHER] CompletionQueue configured");
}

void GrpcNotificationDispatcher::Dispatch(notifier::ServerMessage message)
{
    grpc::ServerCompletionQueue* queue=nullptr;
    {
         std::lock_guard lock(m_mtx);

        if (m_stopping.load(std::memory_order_acquire))
        {
            Logger::Info(
                "[DISPATCHER] Ignoring notification. "
                "Dispatcher is stopping");

            return;
        }

        if (m_complitionQueue == nullptr)
        {
            Logger::Info(
                "[DISPATCHER] CompletionQueue is not initialized");

            return;
        }

        queue = m_complitionQueue;
    }
    auto* tag=new DispatachTag(m_manager,std::move(message));
    tag->Schedule(*queue);
}

void GrpcNotificationDispatcher::stop()
{
    bool expected=false;
    if(!m_stopping.compare_exchange_strong(expected,true,std::memory_order_acq_rel)) return;

    Logger::Info("[DISPATCHER] Stopping...");
}

bool GrpcNotificationDispatcher::IsStoppping() const noexcept
{
    return m_stopping.load(std::memory_order_acquire);
}

GrpcNotificationDispatcher::DispatachTag::DispatachTag(GrpcSessionManager &manager, notifier::ServerMessage message)
    :m_manager(manager),m_message(std::move(message)){}

void GrpcNotificationDispatcher::DispatachTag::Schedule(grpc::ServerCompletionQueue &comletionQueue)
{
    m_alarm.Set(&comletionQueue,std::chrono::system_clock::now(),this);
}

void GrpcNotificationDispatcher::DispatachTag::Proceed(bool ok)
{
    if(!ok){
        Logger::Info("[DISPATHCER] Dispatch cancelled");
        delete this;
        return;
    }
    //Logger::Info("[DISPATCHER] Dispatching notification");
    m_manager.Broadcast(m_message);
    delete this;    
}
