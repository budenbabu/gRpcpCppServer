#include "GrpcSession.h"

void GrpcSession::CreateRequest()
{
    //m_service.RequestStream(&m_context,&m_stream,&m_completionQueue,&m_completionQueue,this);
    m_service.RequestStream(&m_context,&m_stream,&m_completionQueue,&m_completionQueue,this);
}

void GrpcSession::StartReading()
{
    if(m_readPending){
        Logger::Info("[SESSION] ERROR: Read already pending. Id=", m_sessionId);
        return;
    }
    m_readPending=true;    
    Logger::Info("[SESSION] StartRead. Id=", m_sessionId);
    m_stream.Read(&m_request,&m_readTag);
}



void GrpcSession::HandleRead(bool ok)
{
    m_readPending = false;    
    if(!ok){
        Logger::Info("[SESSION] Read completed with ok=false. Id=", m_sessionId);

        if (m_serverShuttingDown)
        {
            FinishSession();
            return;
        }

        Finished();
        return;
    }
    TouchActivity();
    Logger::Info("[SESSION] Client message received. Id=", m_sessionId);
    Logger::Info("[SESSION] Message:\n", m_request.DebugString());
    HandleMessage();
    m_request.Clear();
    StartReading();
}

void GrpcSession::HandleWrite(bool ok)
{
    m_writePending=false;    
    if(!ok){
        Logger::Info("[SESSION] Write completed with ok=false. Id=", m_sessionId);
        m_writeMessages.clear();
        if (m_serverShuttingDown)
        {
            FinishSession();
            return;
        }

        Finished();
        return;
    }
    Logger::Info("[SESSION] Write completed. Id=", m_sessionId);
    m_writeMessages.pop_front();
    StartNextWrite();
    //StartReading();

}


void GrpcSession::HandleMessage()
{
    // Logger::Info("[SESSION] payload_case = ",static_cast<int>(m_request.payload_case()));
    // Logger::Info("[SESSION] has_subscribe = ",m_request.has_subscribe());
    // Logger::Info("[SESSION] request size = ",m_request.ByteSizeLong());    
    // Logger::Info("[SESSION] DebugString:\n",m_request.DebugString());

    if (m_request.has_subscribe())
    {
        const auto& request = m_request.subscribe();

        Logger::Info("[SESSION] Subscription request. Login=",request.login()," Type=",request.type());

        switch (request.type())
        {
            using enum notifier::SubscriptionType;

            case SUBSCRIPTION_ALL:{
                if(!m_author.CanSubscribeAll(m_clientId)){
                    Logger::Info("[AUTHZ] Subscribe-all denied. Client=",m_clientId);                            
                    SendSubscriptionResponse(false,0,"Not authorized for all logins");                    
                    break;
                }
                SubscribAll();
                SendSubscriptionResponse(true,0,"Subcribed to all logins");
                break;
            }
            case SUBSCRIPTION_LOGIN:{
                if(request.login()==0){
                    SendSubscriptionResponse(false,0,"Login ID is invaild");
                    break;
                }                
                if(!m_author.CanSubscribe(m_clientId,request.login())){
                    Logger::Info("[AUTHZ] Subscription denied. Client=",m_clientId," Login=",request.login());
                    SendSubscriptionResponse(false,request.login(),"Not authorized for this login");                    
                    break;
                }
                Subscribe(request.login());
                SendSubscriptionResponse(true,request.login(),"Subcribed successfully");
                break;
            }
            case SUBSCRIPTION_NONE:{
                UnSubscibe();
                SendSubscriptionResponse(true,0,"Unsubscribed successfully");
                break;
            }

            default:{
                SendSubscriptionResponse(false,request.login(),"Invaild subscription type");
                Logger::Info("[SESSION] Invalid subscription type. Id=",m_sessionId);
                break;
            }
        }
        return;
    }
    if(m_request.has_heartbeat()){
        HandleHeartbeat();
        return;
    }
      Logger::Info("[SESSION] Unknown client message. Id=",m_sessionId);
}

void GrpcSession::Finished()
{
    if(m_state==State::Finish) return;
    m_state=State::Finish;
    Logger::Info("[SESSION] Finishing. Id=", m_sessionId);
    m_stream.Finish(grpc::Status::OK,&m_finishTag);
}

void GrpcSession::HandleFinish(bool ok)
{    
    Logger::Info("[SESSION] Finished. Id=", m_sessionId, " ok=", std::boolalpha, ok);    
    FinishSession();
}

void GrpcSession::FinishSession()
{
    //if(!m_serverShuttingDown) return;
    
    if (m_register)
    {
        Logger::Info("GrpcSession::FinishSession: ",std::boolalpha," ",m_register);
        m_manager.Unregister(m_sessionId);
        m_register = false;
    }
    Logger::Info("[SESSION] Cleaning up. Id=", m_sessionId," size: ",m_manager.Count());
    delete this;
}

void GrpcSession::Send(notifier::ServerMessage message)
{
    if(!m_authenticated || m_state!=State::Conneted){
        Logger::Info("[SESSION] Cannot send. Invalid state. Id=", m_sessionId);
        return;
    }
    m_writeMessages.push_back(std::move(message));       
    Logger::Info("[SESSION] Message queued. Id=", m_sessionId, " QueueSize=", m_writeMessages.size());
    if(m_writeMessages.size()==1 && !m_writePending){        
        StartNextWrite();        
    }
}

void GrpcSession::StartNextWrite()
{
    if(m_state!=State::Conneted) return;
    if(m_writePending){ 
        Logger::Info("[SESSION] Write already pending. Id=", m_sessionId);
        return;
    }
    if(m_writeMessages.empty()) return;
    
    m_writePending=true;
    Logger::Info("[SESSION] StartWrite. Id=", m_sessionId, " Remaining=", m_writeMessages.size());
    m_stream.Write(m_writeMessages.front(),&m_writeTag);
}

void GrpcSession::SendSubscriptionResponse(bool success, std::uint64_t login, std::string msg)
{
    notifier::ServerMessage response;
    auto* subscription=response.mutable_subscription();
    subscription->set_success(success);
    subscription->set_login(login);
    subscription->set_message(std::move(msg));
    Send(std::move(response));
}

GrpcSession::GrpcSession(notifier::NotifierService::AsyncService &service, grpc::ServerCompletionQueue &queue,
    GrpcSessionManager &sessionManager,IAuthenticator& auth,IAuthorizer& author) : m_completionQueue(queue), m_service(service), 
    m_manager(sessionManager),m_auth(auth),m_stream(&m_context),m_author(author), m_readTag(*this), m_writeTag(*this), m_finishTag(*this)
{
    Logger::Info("[SESSION Created");
}

void GrpcSession::start()
{
    CreateRequest();     
}

SessionId GrpcSession::Id() const noexcept
{
    return m_sessionId;
}

void GrpcSession::Subscribe(std::uint64_t login)
{
    const auto[it,inserted]=m_subscribedLogins.insert(login);
    m_subscription=Subscription::Login;
    if (inserted)
    {
        Logger::Info("[SESSION] Login subscribed. Id=",m_sessionId," Login=",login);
    }
    else
    {
        Logger::Info("[SESSION] Login already subscribed. Id=",m_sessionId," Login=",login);
    }
}

void GrpcSession::SubscribAll()
{
    m_subscribedLogins.clear();
    m_subscription=Subscription::All;
    Logger::Info("[SESSION] Subscribed to ALL. Id=",m_sessionId);
}

void GrpcSession::UnSubscibe()
{
    m_subscribedLogins.clear();
    m_subscription=Subscription::None;    
    Logger::Info("[SESSION] Unsubscribed. Id=",m_sessionId);
}

bool GrpcSession::IsSubscriber(uint64_t loginid)const noexcept
{
    if(m_subscription==Subscription::All) return true;
    return m_subscribedLogins.contains(loginid);
}

void GrpcSession::Shutdown()
{
    if(m_serverShuttingDown.exchange(true)) return;
    m_subscribedLogins.clear();    
    Logger::Info("[SESSION] Shutdown requested. Id=", m_sessionId);
    m_context.TryCancel();
}

void GrpcSession::HandleHeartbeat()
{
    TouchActivity();
    Logger::Info("[SESSION] Heartbeat received. Id=",m_sessionId);
    notifier::ServerMessage response;
    auto* hearbeat=response.mutable_heartbeat();
    hearbeat->set_success(true);
    hearbeat->set_timestamp(std::chrono::duration_cast<std::chrono::seconds>(
        std::chrono::system_clock::now().time_since_epoch()).count());
    Send(std::move(response));
}

void GrpcSession::TouchActivity() noexcept
{
    m_lastActivity=Clock::now();
}

bool GrpcSession::IsAlive(Clock::duration timeout) const noexcept
{
    return Clock::now()-m_lastActivity<timeout;
}

void GrpcSession::Proceed(bool ok)
{
    if(!ok)
    {
        Logger::Info("[Session] Initial Request cancelled");
        delete this;
        return;
    }

    if(auto clientid=m_auth.Authentication(m_context); !clientid){
         Logger::Info("[AUTH] Authentication failed");

        m_context.TryCancel();
        m_stream.Finish(grpc::Status(grpc::StatusCode::UNAUTHENTICATED,"Authentication required"),&m_finishTag);
        return;
    }else m_clientId=*clientid;
    m_authenticated=true;
    auto* next=new GrpcSession(m_service,m_completionQueue,m_manager,m_auth,m_author);
    next->start();
    m_sessionId=m_manager.Register(this);
    m_state=State::Conneted;
    m_register=true;
    Logger::Info("[SESSION] Client connected. Id=", m_sessionId, " Active=", m_manager.Count()," clientid: ",m_clientId);
    StartReading();   
}

void GrpcSession::ReadTag::Proceed(bool ok)
{
    m_session.HandleRead(ok);
}

void GrpcSession::WriteTag::Proceed(bool ok)
{
    m_session.HandleWrite(ok);
}

void GrpcSession::FinishTag::Proceed(bool ok)
{    
    m_session.HandleFinish(ok);
}

