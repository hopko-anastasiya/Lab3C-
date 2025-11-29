#include <iostream>
#include <vector>
#include <string>
#include <thread>
#include <syncstream>
#include <latch>

const int NT = 5;

std::latch stage_1_completion(11);

std::latch stage_2_completion(30);

std::latch stage_3_completion(15);

std::latch stage_4_completion(8);

std::latch start_latch(1);

void f(char setName, int actionIndex) {
    std::osyncstream(std::cout)
        << "From the set " << setName << " action  " << actionIndex << " performed (Thread ID: " << std::this_thread::get_id() << ")\n";
}

void worker_thread_func(int thread_id) {
    start_latch.wait();

    switch (thread_id) {
    case 1: for (int i = 1; i <= 3; ++i) { f('a', i); stage_1_completion.count_down(); } break;
    case 2: for (int i = 4; i <= 6; ++i) { f('a', i); stage_1_completion.count_down(); } break;
    case 3: for (int i = 1; i <= 3; ++i) { f('b', i); stage_1_completion.count_down(); } break;
    case 4: for (int i = 4; i <= 5; ++i) { f('b', i); stage_1_completion.count_down(); } break;
    case 5: break;
    }
    stage_1_completion.wait();

    switch (thread_id) {
    case 1: for (int i = 1; i <= 6; ++i) { f('c', i); stage_2_completion.count_down(); } break;
    case 2: for (int i = 1; i <= 5; ++i) { f('d', i); stage_2_completion.count_down(); } break;
    case 3: for (int i = 1; i <= 6; ++i) { f('e', i); stage_2_completion.count_down(); } break;
    case 4: for (int i = 1; i <= 6; ++i) { f('f', i); stage_2_completion.count_down(); } break;
    case 5:
        for (int i = 7; i <= 8; ++i) { f('c', i); stage_2_completion.count_down(); }
        for (int i = 7; i <= 8; ++i) { f('e', i); stage_2_completion.count_down(); }
        for (int i = 7; i <= 9; ++i) { f('f', i); stage_2_completion.count_down(); }
        break;
    }
    stage_2_completion.wait();

    switch (thread_id) {
    case 1: for (int i = 1; i <= 4; ++i) { f('g', i); stage_3_completion.count_down(); } break;
    case 2: for (int i = 1; i <= 5; ++i) { f('h', i); stage_3_completion.count_down(); } break;
    case 3: for (int i = 1; i <= 3; ++i) { f('i', i); stage_3_completion.count_down(); } break;
    case 4: for (int i = 4; i <= 6; ++i) { f('i', i); stage_3_completion.count_down(); } break;
    case 5: break;
    }
    stage_3_completion.wait();

    switch (thread_id) {
    case 1: for (int i = 1; i <= 2; ++i) { f('j', i); stage_4_completion.count_down(); } break;
    case 2: for (int i = 3; i <= 4; ++i) { f('j', i); stage_4_completion.count_down(); } break;
    case 3: for (int i = 5; i <= 6; ++i) { f('j', i); stage_4_completion.count_down(); } break;
    case 4: for (int i = 7; i <= 8; ++i) { f('j', i); stage_4_completion.count_down(); } break;
    case 5: break;
    }
}

int main() {
    std::cout << "Calculation started\n";

    std::vector<std::jthread> workers;

    for (int i = 1; i <= NT; ++i) {
        workers.emplace_back(worker_thread_func, i);
    }

    start_latch.count_down();
    stage_4_completion.wait();
    std::cout << "Calculation completed\n";

    return 0;
}