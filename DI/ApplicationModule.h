#include <boost\di.hpp>
#include "../Grpc/GrpcServer.h"
#include "../App/Application.h"
#include "../Notification/GrpcTradeNotificationPublisher.h"
#include "../Notification/TradeNotificationProducer.h"
#include "../Signals/TradeSignals.h"
#include "../Dispatcher/GrpcNotificationDispatcher.h"
#include "../Auth/Authenticator.h"
#include "../Auth/AuthorizationOptions.h"
#include "../Auth/ConfigAuthorizer.h"
#include "../app/Config/SecurityConfigLoader.h"

namespace di=boost::di;

inline auto ApplicationModule(){
    return di::make_injector(
        di::bind<std::string>().named<APIKEY>().to(static_cast<std::string>("f03058e0-6483-4293-b4df-41bd7b957f78")),
        di::bind<std::string>().named<HOST>().to(static_cast<std::string>("localhost")),
        di::bind<std::uint16_t>().named<PORT>().to(static_cast<std::uint16_t>(50051)),
        di::bind<std::string>().named<PATH>().to(static_cast<std::string>(".\\App\\Config\\security.json")),
        di::bind<SecurityConfigLoader>().in(di::singleton),
        di::bind<AppCofig>().in(di::singleton),
       // di::bind<AuthorizationOptions>().in(di::singleton),
        di::bind<IAuthenticator>().to<Authenticator>().in(di::singleton),
        di::bind<IAuthorizer>().to<ConfigAuthorizer>().in(di::singleton),
        di::bind<GrpcSessionManager>().in(di::singleton),        
        di::bind<GrpcNotificationDispatcher>().in(di::singleton),       
        di::bind<ITradeNotificationPublisher>().to<GrpcTradeNotificationPublisher>().in(di::singleton),
        di::bind<INotificationDispatcher>().to<GrpcNotificationDispatcher>().in(di::singleton),         
        di::bind<TradeSignal>().in(di::singleton),
        di::bind<TradeNotificationProducer>().in(di::singleton),                
        di::bind<GrpcServer>().in(di::singleton),
        di::bind<Application>().in(di::singleton)
    );
}