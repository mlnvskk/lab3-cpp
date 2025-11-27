#pragma once
#include <latch>

struct SyncPoints {
    std::latch go_bc{1};
    std::latch go_ef{1};
    std::latch go_g{1};
    std::latch go_h{2};
    std::latch go_i{3};
    std::latch go_j{2};
    std::latch go_k{1};
    std::latch finish_all{2};
};
