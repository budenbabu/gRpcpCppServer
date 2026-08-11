#pragma once

#include <boost\signals2.hpp>
#include "../Domain/TradeEvent.h"

class TradeSignal{
public:
    boost::signals2::signal<void(const TradeEvent&)> TradeRecieved;
    boost::signals2::signal<void(const TradeEvent&)> TradeOpened;
    boost::signals2::signal<void(const TradeEvent&)> TradeUpdaed;
    boost::signals2::signal<void(const TradeEvent&)> TradeClosed;
};