#include <chrono>
using namespace chrono;

auto start = system_clock::now();
    //Dij(mn); Code
auto finish = system_clock::now();
auto duration = duration_cast<microseconds>(finish - start);
auto cost = double(duration.count()) * microseconds::period::num / microseconds::period::den;

cout << "cost: " << cost << "s" << endl;