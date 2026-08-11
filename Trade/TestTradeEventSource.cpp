#include "TestTradeEventSource.h"

void TestTradeEventSource::Run(std::stop_token token)
{
    std::uint64_t deal=1000;
    while(!token.stop_requested()){
        TradeEvent event;
        event.login = 2096572082;
        event.deal = deal++;
        event.position = 478541;
        event.symbol = "XAUUSD_";
        event.volume = 1.0;
        event.openPrice = 3345.25;
        event.action = TradeAction::Sell;
        m_producer.publish(event);
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}

TestTradeEventSource::TestTradeEventSource(TradeNotificationProducer &producer) : m_producer(producer) {}

void TestTradeEventSource::start()
{
    if(m_thread.joinable()) return;
    Logger::Info("[Trade SOURCE] Starting test trade source...");
    m_thread=std::jthread([this](std::stop_token token){Run(token);});
}

void TestTradeEventSource::stop()
{
    if(!m_thread.joinable()) return;

    Logger::Info("[TRADE SOURCE] Stopping test trade source...");
    m_thread.request_stop();
    m_thread.join();
    Logger::Info("[TRADE SOURCE] Test trade source stopped");
}
