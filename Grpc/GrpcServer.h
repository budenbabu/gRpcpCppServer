#pragma once

#include <cstdint>
#include <memory>
#include <string>

#include <grpcpp\grpcpp.h>

#include "../App/AppCofig.h"
#include "GrpcSession.h"
#include "GrpcSessionManager.h"
#include "../Dispatcher/GrpcNotificationDispatcher.h"
#include "../Auth/IAuthenticator.h"
#include "../Auth/IAuthorizer.h"
#include "../App/Config/SecurityConfigLoader.h"



#pragma warning(push)
#pragma warning(disable: 4251)
#pragma warning(disable: 4267)
#include "../proto/notifier.grpc.pb.h"
#pragma warning(pop)


class GrpcServer{
    std::string m_host;
    std::uint16_t m_port;
    GrpcSessionManager& m_sessionManager;
    GrpcNotificationDispatcher& m_dispatcher;
    IAuthenticator& m_auth;
    IAuthorizer& m_author;    
    notifier::NotifierService::AsyncService m_service;
    std::unique_ptr<grpc::ServerCompletionQueue> m_queue;
    std::unique_ptr<grpc::Server> m_server;
    std::atomic_bool m_stopping{false};
public:
    GrpcServer(AppCofig& config,GrpcSessionManager& manager,IAuthenticator& auth,IAuthorizer& author,GrpcNotificationDispatcher& dispatcher);
    ~GrpcServer();
    GrpcServer(const GrpcServer&)=delete;
    GrpcServer& operator=(const GrpcServer&)=delete;

    void start();
    void Run();
    void stop();
};