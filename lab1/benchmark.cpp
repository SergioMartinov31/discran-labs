#include <iostream>
#include <chrono>
#include <algorithm>
#include <cstdint>

#include "sort.hpp"
#include "vector.hpp"

using duration_t = std::chrono::microseconds;
using benchmark_clock = std::chrono::steady_clock;
const std::string DURATION_PREFIX = "us";

int main()
{
    vector::Vector<Pair> input, input_stl, input_radix10, input_radix_bits, input_counting;
    int key;
    std::string value;
    
    while (std::cin >> key >> value)
    {
        input.push_back(Pair(key, value));
    }
    
    std::cout << "Count of lines is " << input.size() << std::endl;

    const int runs = 5;
    auto median_us = [](std::vector<uint64_t>& samples) -> uint64_t {
        std::sort(samples.begin(), samples.end());
        return samples[samples.size() / 2];
    };

    auto measure = [&](auto sorter, vector::Vector<Pair>& result_holder) -> uint64_t {
        std::vector<uint64_t> samples;
        samples.reserve(runs);
        for (int run = 0; run < runs; ++run)
        {
            vector::Vector<Pair> work = input; // копия вне таймера
            auto start_ts = benchmark_clock::now();
            sorter(work);
            auto end_ts = benchmark_clock::now();
            samples.push_back(std::chrono::duration_cast<duration_t>(end_ts - start_ts).count());
            if (run == 0)
            {
                result_holder = std::move(work);
            }
        }
        return median_us(samples);
    };

    uint64_t stl_sort_ts = measure(
        [](vector::Vector<Pair>& elems) {
            std::stable_sort(
                elems.begin(),
                elems.end(),
                [](const Pair& a, const Pair& b) {
                    return a.first < b.first;
                }
            );
        },
        input_stl
    );

    uint64_t radix10_sort_ts = measure(
        [](vector::Vector<Pair>& elems) {
            sort::radix_sort_int(elems);
        },
        input_radix10
    );

    uint64_t radix_bits_sort_ts = measure(
        [](vector::Vector<Pair>& elems) {
            sort::radix_sort_int_bitwise(elems);
        },
        input_radix_bits
    );

    uint64_t counting_sort_ts = measure(
        [](vector::Vector<Pair>& elems) {
            sort::counting_sort_int(elems);
        },
        input_counting
    );

    if (input_radix10 != input_stl)
    {
        std::cerr << "Error: sorting results mismatch between STL and radix(/10)" << std::endl;
        return 1;
    }

    if (input_radix_bits != input_stl)
    {
        std::cerr << "Error: sorting results mismatch between STL and radix(bitwise)" << std::endl;
        return 1;
    }

    if (input_counting != input_stl)
    {
        std::cerr << "Error: sorting results mismatch between STL and counting sort" << std::endl;
        return 1;
    }

    // Выводим результаты
    std::cout << "STL stable sort time: " << stl_sort_ts << DURATION_PREFIX << std::endl;
    std::cout << "Counting sort time: " << counting_sort_ts << DURATION_PREFIX << std::endl;
    std::cout << "Radix(/10) sort time: " << radix10_sort_ts << DURATION_PREFIX << std::endl;
    std::cout << "Radix(bitwise) sort time: " << radix_bits_sort_ts << DURATION_PREFIX << std::endl;

    return 0;
}
