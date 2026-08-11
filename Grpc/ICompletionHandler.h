#pragma once

#include<chrono>

class ICompletionHandler
{
public:
    using Clock = std::chrono::steady_clock;
    virtual ~ICompletionHandler() = default;

    ICompletionHandler(const ICompletionHandler&) = delete;
    ICompletionHandler& operator=(const ICompletionHandler&) = delete;

    ICompletionHandler(ICompletionHandler&&) = delete;
    ICompletionHandler& operator=(ICompletionHandler&&) = delete;

    virtual void Proceed(bool ok) = 0;    

protected:
    ICompletionHandler() = default;
};