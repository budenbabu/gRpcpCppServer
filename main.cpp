#define _WIN32_WINNT 0x0601

#include <boost\asio.hpp>
#include <boost\signals2.hpp>
#include <iostream>
#include "../DI/ApplicationModule.h"


#pragma comment(lib, "grpc.lib")
#pragma comment(lib, "abseil_dll.lib")
#pragma comment(lib, "cares.lib")
#pragma comment(lib, "libcrypto.lib")
#pragma comment(lib, "libprotobuf.lib")
#pragma comment(lib, "libprotobuf-lite.lib")
#pragma comment(lib, "libssl.lib")
#pragma comment(lib, "re2.lib")
#pragma comment(lib, "zlib.lib")

namespace net=boost::asio;

int main(int, char**){
    try{
        boost::asio::io_context ioc;
        // GrpcSessionManager manager;
        // Application app("localhost",50051,manager);
        // app.Run();
        auto injector=ApplicationModule();
        auto& app=injector.create<Application&>();
        app.Run();
                        
        net::steady_timer timer(ioc,std::chrono::seconds(1));
        std::function<void(boost::system::error_code)> onTimere;
        onTimere=[&](boost::system::error_code ec){
            if(ec==net::error::operation_aborted) return;
            app.send();            
            timer.expires_at(timer.expiry()+std::chrono::seconds(1));
            timer.async_wait(onTimere);    
        };
        timer.async_wait(onTimere);
        net::signal_set signals(ioc, SIGINT, SIGTERM);
        signals.async_wait([&](const boost::system::error_code& ec, int signal_number) {
            if (!ec) {
                Logger::Info("[SIGNAL] Received signal (" , signal_number , "). Shutting down...");
                app.stop();
                ioc.stop();
            } else if (ec != net::error::operation_aborted) {
                Logger::Info("[ERROR] Signal handling error: ",ec.message());
            }
        });       
        
        ioc.run();
    }catch(const std::exception& ex){
        Logger::Info("Exception: ",ex.what());
    }
    Logger::Info("Done");
    return EXIT_SUCCESS;
}
