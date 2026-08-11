#pragma once
#include <iostream>
#include <shared_mutex>
#include <string>

class Logger
{
public:
    template<typename... Args>
    static void Info(Args&&... args)
    {
        std::lock_guard lock(Mutex());

        (std::cout << ... << std::forward<Args>(args));

        std::cout << '\n';
    }

private:
    static std::mutex& Mutex()
    {
        static std::mutex mutex;
        return mutex;
    }
};