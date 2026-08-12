cmake_minimum_required(VERSION 3.10.0)
project(multipleTradeService VERSION 0.1.0 LANGUAGES C CXX)


set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(BOOST_ROOT "E:\\boost_1_91_0")
set(NLOHMANN "E:\\json-develop\\include")
set(BOOST_DI_ROOT "E:\\local\\di-cpp14\\di-cpp14")
set(VCPKG_ROOT "E:\\vcpkg\\installed\\x64-windows")

include_directories(${BOOST_DI_ROOT}\\include)
include_directories(${BOOST_DI_ROOT}\\extension\\include)
include_directories(${VCPKG_ROOT}\\include)
include_directories("./proto")
include_directories(${BOOST_ROOT})
include_directories(${NLOHMANN})

link_directories(${VCPKG_ROOT}\\lib)
link_directories(${BOOST_ROOT}\\lib64-msvc-14.3)

if(MSVC)
    add_compile_options(/wd4251)
    add_compile_options(/wd4267)
endif()

add_executable(multipleTradeService main.cpp
    proto/notifier.grpc.pb.cc
    proto/notifier.pb.cc
    Grpc/ICompletionHandler.h
    Grpc/GrpcSessionManager.h
    Grpc/GrpcSessionManager.cpp
    Grpc/GrpcSession.h
    Grpc/GrpcSession.cpp
    Grpc/GrpcServer.h
    Grpc/GrpcServer.cpp
    App/Application.h
    App/Application.cpp
    Logger/Logger.h
    DI/ApplicationModule.h
    App/AppCofig.h
    Notification/ITradeNotificationPublisher.h
    Notification/GrpcTradeNotificationPublisher.h
    Notification/GrpcTradeNotificationPublisher.cpp
    Domain/TradeEvent.h
    Notification/TradeNotificationProducer.h
    Notification/TradeNotificationProducer.cpp
    Trade/ITradeEventSource.h
    Trade/TestTradeEventSource.h
    Trade/TestTradeEventSource.cpp
    Signals/TradeSignals.h
    Dispatcher/INotificationDispatcher.h
    Dispatcher/GrpcNotificationDispatcher.cpp
    Dispatcher/GrpcNotificationDispatcher.h
    Auth/IAuthenticator.h
    Auth/Authenticator.h
    Auth/Authenticator.cpp
    #Auth/AuthorizationOptions.h
    Auth/AuthorizationOptions.cpp
    Auth/IAuthorizer.h
    Auth/ConfigAuthorizer.h
    Auth/ConfigAuthorizer.cpp
    App/Config/ClientSecurity.h
    App/Config/SecurityConfigLoader.h
    Auth/SecurityOptionsValidator.h
    Auth/SecurityOptionsValidator.cpp)

