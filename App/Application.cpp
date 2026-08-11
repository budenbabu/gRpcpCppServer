#include "Application.h"

std::uint64_t Application::getLoginid()
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<uint32_t> distib(2096572080,2096572090);    
    return static_cast<uint64_t>(distib(gen));
}

Application::Application(GrpcServer &server, GrpcNotificationDispatcher &dispatcher,GrpcSessionManager& manager, TradeSignal &signals,TradeNotificationProducer &produces)
    : m_server(server), m_dispatcher(dispatcher),m_manager(manager) ,m_signals(signals) {}

Application::~Application()
{
    stop();
}

void Application::Run()
{
     Logger::Info(
         "========================================\n",
         " Trade Notification Service\n",
         "========================================\n");
    

        if (m_servrThread.joinable()) {
           Logger::Info("[HOST] Application is already running");
           return;
        }
         m_stopping.store(false,std::memory_order_release);
        Logger::Info("[APP] starting application.....");        
    try{    
        m_manager.StartLivenessMonitor();
        m_servrThread=std::jthread([this](std::stop_token token){            
            try{
                m_server.start();
                if (token.stop_requested())
                    {
                        return;
                    }
                m_server.Run();
            }catch(const std::exception& ex){
                Logger::Info("[APP] Server thread exception: ",ex.what());
            }
        }); 
        
    }catch(const std::exception& ex){
        Logger::Info("[APP] Exception: ",ex.what());
        stop();        
    }
}

void Application::send()
{
    TradeEvent event;
    event.login = getLoginid();
    event.deal = 457456;
    event.position = 478541;
    event.symbol = "XAUUSD_";
    event.volume = 1.0;
    event.openPrice = 3345.25;
    event.action = TradeAction::Sell;
    m_signals.TradeOpened(event);    

    // try{
    //     notifier::ClientMessage msg;
    //     const std::string json = R"({
    //         "subscribe": {
    //             "login": "2096572082",
    //             "type": "SUBSCRIPTION_LOGIN"
    //         }
    //     })";
    //     auto result=google::protobuf::util::JsonStringToMessage(json,&msg);
    //     Logger::Info("Msg:",msg.DebugString()," status: ",result.code());
    // }catch(const std::exception& ex){
    //     Logger::Info("Exception: ",ex.what());
    // }

}

void Application::stop()
{
    if (m_stopping.exchange(true,std::memory_order_acq_rel)) {
        return;
    }    
    
    Logger::Info("[APP] Stopping...");
    m_dispatcher.stop();
    m_manager.StopLivenessMonitor();
    m_server.stop();
    
    if (m_servrThread.joinable()) {        
        m_servrThread.join();
    }
    Logger::Info("[APP] Stopped");
}
