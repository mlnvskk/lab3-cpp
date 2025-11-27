#include <iostream>
#include <syncstream>
#include <thread>

#include "sync.h"
#include "threads.h"

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif

    std::osyncstream(std::cout) << "Обчислення розпочато." << std::endl;

    SyncPoints sync;

    std::jthread t1(thread_1, std::ref(sync));
    std::jthread t2(thread_2, std::ref(sync));
    std::jthread t3(thread_3, std::ref(sync));

    sync.finish_all.wait();

    std::osyncstream(std::cout) << "Обчислення завершено." << std::endl;

    return 0;
}
