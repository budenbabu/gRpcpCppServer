#include "GrpcServer.h"

// GrpcServer::GrpcServer(std::string host, std::uint16_t port, GrpcSessionManager & manager):
//     m_host(std::move(host)),m_port(port),m_sessionManager(manager){}

GrpcServer::GrpcServer(AppCofig &config, GrpcSessionManager &manager,IAuthenticator& auth,IAuthorizer& m_author,
    GrpcNotificationDispatcher& dispatcher)
    : m_host(config.m_host),
      m_port(config.m_port),
      m_sessionManager(manager),
      m_dispatcher(dispatcher),
      m_auth(auth),
      m_author(m_author){}

GrpcServer::~GrpcServer()
{
    stop();
}

void GrpcServer::start()
{
    grpc::ServerBuilder builder;
    const std::string address=m_host+":"+std::to_string(m_port);
    builder.AddListeningPort(address,grpc::InsecureServerCredentials());
    builder.RegisterService(&m_service);
    m_queue=builder.AddCompletionQueue();
    m_dispatcher.SetcompletionQueue(*m_queue);
    m_server=builder.BuildAndStart();
    if(!m_server) throw std::runtime_error("Failed to start gRPC server");
    Logger::Info("[GRPC] Listening on ", address);

    auto* session=new GrpcSession(m_service,*m_queue,m_sessionManager,m_auth,m_author);
    Logger::Info("new Session created");
    session->start();
    Logger::Info("[GRPC] Initial session create");

}

void GrpcServer::Run()
{
    Logger::Info("[GRPC] CompletionQueue running...");
    void* tag=nullptr;
    bool ok=false;

    while(m_queue->Next(&tag,&ok)){
        if(tag==nullptr){
            std::cerr,"[GRPC] Recieved null conpletion tag\n";
            continue;
        }
        auto* handler=static_cast<ICompletionHandler*>(tag);        
        //Logger::Info("[GRPC] Completion event. ok=", std::boolalpha, ok);
        handler->Proceed(ok);
        
    }
    Logger::Info("[GRPC] CompletionQueue drained");
    if (m_server)
    {
        m_server->Wait();
    }

    Logger::Info("[GRPC] Server stopped");
}

void GrpcServer::stop()
{
    bool expected =false;
    if(!m_stopping.compare_exchange_strong(expected,true)) return;

    Logger::Info("[GRP] Stopping server....");
    m_sessionManager.disconnectALL();

    if (m_server) {
        Logger::Info("[GRPC] Calling Server::Shutdown()...");
        m_server->Shutdown();    
        Logger::Info("[GRPC] Server::Shutdown() returned");
    }
    
    if (m_queue) {
        Logger::Info("[GRPC] Shutting down CompletionQueue...");        
        m_queue->Shutdown();
    }
    //m_server->Wait();
    //m_server.reset();
    //m_queue.reset();    
    Logger::Info("[GRPC] Server Shutdown request completed");
}

