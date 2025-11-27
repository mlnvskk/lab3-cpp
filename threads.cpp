#include "threads.h"

#include <iostream>
#include <syncstream>

void f(char group, int step_id) {
    std::osyncstream(std::cout)
        << "З набору " << group
        << " виконано дію " << step_id << "." << std::endl;
}

void thread_1(SyncPoints& sync) {
    f('a', 1);
    f('a', 3);

    sync.go_bc.wait();

    f('b', 1); f('b', 2); f('b', 3);
    f('b', 4); f('b', 5); f('b', 6);
    sync.go_i.count_down();

    sync.go_ef.wait();

    f('e', 4); f('e', 6); f('e', 8);
    sync.go_h.count_down();
    sync.go_i.count_down();

    sync.go_i.wait();

    f('i', 1); f('i', 2); f('i', 3); f('i', 4);
    sync.go_j.count_down();

    sync.go_h.wait();

    f('h', 5); f('h', 7);
    sync.go_j.count_down();

    sync.go_j.wait();

    f('j', 1); f('j', 3); f('j', 5);
    sync.finish_all.count_down();

    sync.go_k.wait();

    f('k', 5); f('k', 8);
    sync.finish_all.count_down();
}

void thread_2(SyncPoints& sync) {
    f('d', 1); f('d', 2); f('d', 3); f('d', 4); f('d', 5);
    sync.go_ef.count_down();

    f('e', 1); f('e', 2); f('e', 3); f('e', 5); f('e', 7);

    f('f', 5); f('f', 7); f('f', 8);
    sync.go_g.count_down();

    sync.go_g.wait();

    f('g', 1); f('g', 2); f('g', 3); f('g', 4);

    sync.go_k.wait();

    f('k', 1); f('k', 2); f('k', 3); f('k', 6);
}

void thread_3(SyncPoints& sync) {
    f('a', 2); f('a', 4);
    sync.go_bc.count_down();

    f('c', 1); f('c', 2); f('c', 3); f('c', 4);
    sync.go_h.count_down();
    sync.go_i.count_down();

    sync.go_ef.wait();

    f('f', 1); f('f', 2); f('f', 3); f('f', 4); f('f', 6);

    sync.go_h.wait();

    f('h', 1); f('h', 2); f('h', 3); f('h', 4); f('h', 6);

    sync.go_g.wait();

    f('g', 5);
    sync.go_k.count_down();

    sync.go_j.wait();

    f('j', 2); f('j', 4);

    sync.go_k.wait();

    f('k', 4); f('k', 7);
}
