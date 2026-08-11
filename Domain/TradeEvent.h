#pragma once

#include<string>


enum class TradeAction{Buy,Sell};

enum class TradeEntry{In,Out};

struct TradeEvent
{
    std::uint64_t login{};
    std::uint64_t deal{};
    std::uint64_t position{};
    std::string symbol;
    double volume{};
    double openPrice{};
    TradeAction action{};
    TradeEntry entry{};
};