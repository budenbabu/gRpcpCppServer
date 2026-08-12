#pragma once

#include <grpcpp\grpcpp.h>
#include <deque>
#include "ICompletionHandler.h"
#include "GrpcSessionManager.h"
#include "../Auth/IAuthenticator.h"
#include "../Auth/IAuthorizer.h"
#include "../App/Config/SecurityConfigLoader.h"

#pragma warning(push)
#pragma warning(disable: 4251)
#pragma warning(disable: 4267)
#include "../proto/notifier.grpc.pb.h"
#pragma warning(pop)

using Stream=grpc::ServerAsyncReaderWriter<notifier::ServerMessage,notifier::ClientMessage>;

 enum class State{Create,Conneted ,Finish};
 enum class Subscription{None,Login,All};

class GrpcSession final : public ICompletionHandler{

    std::string m_clientId;
    notifier::NotifierService::AsyncService& m_service;
    grpc::ServerCompletionQueue& m_completionQueue;
    grpc::ServerContext m_context;
    Stream m_stream;
    GrpcSessionManager& m_manager;
    IAuthenticator& m_auth;
    IAuthorizer& m_author;    
    notifier::ClientMessage m_request;
    std::deque<notifier::ServerMessage> m_writeMessages;
    State m_state{State::Create};
    SessionId m_sessionId{0};
    bool m_register{false};
    bool m_authenticated{false};
    std::atomic_bool m_serverShuttingDown{false};
    
    bool m_readPending{false};
    bool m_writePending{false};    
    Clock::time_point m_lastActivity{Clock::now()};
    
    void CreateRequest();
    void StartReading();
    
    void HandleRead(bool ok);
    void HandleWrite(bool ok);
    void HandleMessage();
    void Finished();
    void HandleFinish(bool ok);
    void FinishSession();
    
    void StartNextWrite();




    class OperationTag{
        protected:
            GrpcSession& m_session;
        public:
            explicit OperationTag(GrpcSession& session):m_session(session){}
            virtual ~OperationTag()=default;
            virtual void Proceed(bool ok)=0;
    };
    
    
    class ReadTag final : public OperationTag
    {
    public:
        using OperationTag::OperationTag;

        void Proceed(bool ok) override;
    };

    class WriteTag final : public OperationTag
    {
    public:
        using OperationTag::OperationTag;

        void Proceed(bool ok) override;
    };

    class FinishTag final : public OperationTag
    {
    public:
        using OperationTag::OperationTag;

        void Proceed(bool ok) override;
    };    
    ReadTag m_readTag;
    WriteTag m_writeTag;
    FinishTag m_finishTag;

    Subscription m_subscription{Subscription::None};
    std::unordered_set<std::uint64_t> m_subscribedLogins;
    void SendSubscriptionResponse(bool,std::uint64_t,std::string);

public:

    GrpcSession(notifier::NotifierService::AsyncService& serverice,grpc::ServerCompletionQueue& compltionQueue,
        GrpcSessionManager& sessionManager,IAuthenticator& auth,IAuthorizer& author);
    ~GrpcSession()override=default;
    GrpcSession(const GrpcSession&)=delete;
    GrpcSession* operator=(const GrpcSession&)=delete;

    void start();
    void Send(notifier::ServerMessage message);    
    void Proceed(bool ok)override;
    void Shutdown();

    void HandleHeartbeat();
    void TouchActivity() noexcept;
    [[nodiscard]]
    bool IsAlive(Clock::duration timeout) const noexcept;

    [[nodiscard]]
    SessionId Id()const noexcept;
    void Subscribe(std::uint64_t login);
    void SubscribAll();
    void UnSubscibe();
    [[nodiscard]]
    bool IsSubscriber(std::uint64_t loginid)const noexcept;

};