#include "sort.hpp"
#include <array>

namespace sort
{

void counting_sort_for_radix(vector::Vector<Pair>& elems, int exp)
{
    const int base = 10;
    const int n = static_cast<int>(elems.size());

    std::vector<int> count(base, 0);
    vector::Vector<Pair> result(n);

    for (int i = 0; i < n; ++i)
    {
        const int digit = (elems[i].first / exp) % base;
        ++count[digit];
    }

    for (int i = 1; i < base; ++i)
    {
        count[i] += count[i - 1];
    }

    for (int i = n - 1; i >= 0; --i)
    {
        const int digit = (elems[i].first / exp) % base;
        result[--count[digit]] = elems[i];
    }

    elems = std::move(result);
}

void radix_sort_int(vector::Vector<Pair>& elems)
{
    if (elems.size() <= 1)
    {
        return;
    }

    int max_key = elems[0].first;
    for (size_t i = 1; i < elems.size(); ++i)
    {
        if (elems[i].first > max_key)
        {
            max_key = elems[i].first;
        }
    }

    for (int exp = 1; max_key / exp > 0; exp *= 10)
    {
        counting_sort_for_radix(elems, exp);
    }
}

void counting_sort_for_radix_bitwise(vector::Vector<Pair>& elems, int shift)
{
    const int base = 256;
    const int n = static_cast<int>(elems.size());

    std::vector<int> count(base, 0);
    vector::Vector<Pair> result(n);

    for (int i = 0; i < n; ++i)
    {
        const unsigned int key = static_cast<unsigned int>(elems[i].first);
        const int bucket = static_cast<int>((key >> shift) & 0xFFu);
        ++count[bucket];
    }

    for (int i = 1; i < base; ++i)
    {
        count[i] += count[i - 1];
    }

    for (int i = n - 1; i >= 0; --i)
    {
        const unsigned int key = static_cast<unsigned int>(elems[i].first);
        const int bucket = static_cast<int>((key >> shift) & 0xFFu);
        result[--count[bucket]] = elems[i];
    }

    elems = std::move(result);
}

void radix_sort_int_bitwise(vector::Vector<Pair>& elems)
{
    if (elems.size() <= 1)
    {
        return;
    }

    for (int shift = 0; shift < 32; shift += 8)
    {
        counting_sort_for_radix_bitwise(elems, shift);
    }
}

void counting_sort_int(vector::Vector<Pair>& elems)
{
    if (elems.size() <= 1)
    {
        return;
    }

    constexpr int key_range = 65536;
    std::array<size_t, key_range> count{};

    for (const auto& elem : elems)
    {
        if (elem.first < 0 || elem.first >= key_range)
        {
            // Fallback for keys outside fixed counting range.
            std::stable_sort(
                elems.begin(),
                elems.end(),
                [](const Pair& a, const Pair& b) {
                    return a.first < b.first;
                }
            );
            return;
        }
        ++count[static_cast<size_t>(elem.first)];
    }

    for (int i = 1; i < key_range; ++i)
    {
        count[static_cast<size_t>(i)] += count[static_cast<size_t>(i - 1)];
    }

    vector::Vector<Pair> result(elems.size());
    for (size_t i = elems.size(); i > 0; --i)
    {
        const auto& elem = elems[i - 1];
        const size_t key_idx = static_cast<size_t>(elem.first);
        const size_t pos = --count[key_idx];
        result[pos] = elem;
    }

    elems.swap(result);
}


} // namespace sort
