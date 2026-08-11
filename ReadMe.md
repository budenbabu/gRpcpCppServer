protoc --cpp_out=. --grpc_out=. --plugin=protoc-gen-grpc=E:\\vcpkg\\packages\\grpc_x64-windows\\tools\\grpc\\grpc_cpp_plugin.exe notifier.proto
f03058e0-6483-4293-b4df-41bd7b957f78
src/
│
├── App/
│   ├── Application.h
│   ├── Application.cpp
│   ├── ApplicationHost.h
│   └── ApplicationHost.cpp
│
├── Grpc/
│   ├── GrpcServer.h
│   ├── GrpcServer.cpp
│   ├── GrpcSession.h
│   ├── GrpcSession.cpp
│   ├── GrpcSessionManager.h
│   ├── GrpcSessionManager.cpp
│   ├── ICompletionHandler.h
│   └── ICompletionHandler.cpp (optional)
│
├── Proto/
│
├── Services/
│
├── Domain/
│
└── Infrastructure/


                     GrpcServer
                        │
                        ▼
                CompletionQueue
                        │
             ┌──────────┴──────────┐
             │                     │
        GrpcSession 1         GrpcSession 2
             │                     │
       ┌─────┴─────┐         ┌─────┴─────┐
       │           │         │           │
    ReadTag     WriteTag   ReadTag     WriteTag
       │           │         │           │
       ▼           ▼         ▼           ▼
   Client Msg   Trade      Client Msg   Trade

TradeNotificationService/
│
├── CMakeLists.txt
├── vcpkg.json
├── README.md
│
├── proto/
│   └── notifier.proto
│
├── generated/
│   ├── notifier.pb.h
│   ├── notifier.pb.cc
│   ├── notifier.grpc.pb.h
│   └── notifier.grpc.pb.cc
│
├── include/
│   │
│   ├── Application/
│   │   ├── Application.h
│   │   └── ApplicationHost.h
│   │
│   ├── DI/
│   │   └── ApplicationModule.h
│   │
│   ├── Config/
│   │   └── ServerConfig.h
│   │
│   ├── Logging/
│   │   └── Logger.h
│   │
│   ├── Grpc/
│   │   ├── GrpcServer.h
│   │   ├── GrpcSession.h
│   │   ├── GrpcSessionManager.h
│   │   ├── NotifierService.h
│   │   └── Tags/
│   │       ├── AcceptTag.h
│   │       ├── ReadTag.h
│   │       ├── WriteTag.h
│   │       └── FinishTag.h
│   │
│   ├── Notification/
│   │   ├── ITradeNotificationPublisher.h
│   │   └── GrpcTradeNotificationPublisher.h
│   │
│   └── Trade/
│       └── TradeNotificationProducer.h
│
├── src/
│   │
│   ├── Application/
│   │   ├── Application.cpp
│   │   └── ApplicationHost.cpp
│   │
│   ├── DI/
│   │   └── ApplicationModule.cpp
│   │
│   ├── Logging/
│   │   └── Logger.cpp
│   │
│   ├── Grpc/
│   │   ├── GrpcServer.cpp
│   │   ├── GrpcSession.cpp
│   │   ├── GrpcSessionManager.cpp
│   │   └── NotifierService.cpp
│   │
│   ├── Notification/
│   │   └── GrpcTradeNotificationPublisher.cpp
│   │
│   └── Trade/
│       └── TradeNotificationProducer.cpp
│
├── tests/
│   ├── GrpcSessionManagerTests/
│   ├── GrpcSessionTests/
│   └── NotificationTests/
│
└── main.cpp

We now have a clean pipeline

TestTradeEventSource
        │
        │ TradeEvent
        ▼
TradeNotificationProducer
        │
        │ TradeNotification
        ▼
ITradeNotificationPublisher
        │
        ▼
GrpcTradeNotificationPublisher
        │
        │ ServerMessage
        ▼
GrpcSessionManager
        │
        │ Broadcast
        ▼
┌────────┼────────┐
▼        ▼        ▼
S1       S2       S3
│        │        │
Queue    Queue    Queue
│        │        │
▼        ▼        ▼
Client   Client   Client


lifecycle is now
Application.Start
       │
       ├── GrpcServer.Start
       │
       └── TradeEventSource.Start
                    │
                    ▼
              Trade events
                    │
                    ▼
                 Clients


Application.Stop
       │
       ├── TradeEventSource.Stop
       │
       └── GrpcServer.Stop
                    │
                    ▼
             Sessions cleanup
                    │
                    ▼
             CompletionQueue drain

{
  "login": 2096572082,
  "type": "SUBSCRIPTION_LOGIN"
}

{
  "cover_price": {
    "position": 478541,
    "cover_price": 3345.25,
    "lp_name": "LP1",
    "timestamp": 1786191649
  }
}