#include <iostream>
#include <vector>
#include <string>
#include <array>

using Pair = std::pair<std::string, std::string>;

int hex_to_int(char c)
{
    if (c <= '9')
        return c - '0';
    return c - 'a' + 10;
}

void radix_sort(const std::vector<Pair>& elems,
                std::vector<int>& order)
{
    const int BASE = 16;
    const int LEN = 32;

    int n = order.size();

    std::vector<int> tmp(n);

    for (int pos = LEN - 1; pos >= 0; pos--)
    {
        std::array<int, BASE> count{};

        for (int i = 0; i < n; i++)
            count[hex_to_int(elems[order[i]].first[pos])]++;

        for (int i = 1; i < BASE; i++)
            count[i] += count[i - 1];

        for (int i = n - 1; i >= 0; i--)
        {
            int d = hex_to_int(elems[order[i]].first[pos]);
            tmp[--count[d]] = order[i];
        }

        order.swap(tmp);
    }
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::vector<Pair> elems;

    std::string line;

    while (getline(std::cin, line))
    {
        if (line.empty())
            continue;

        size_t tab = line.find('\t');

        if (tab == std::string::npos)
            continue;

        elems.emplace_back(
            line.substr(0, tab),
            line.substr(tab + 1)
        );
    }

    int n = elems.size();

    std::vector<int> order(n);

    for (int i = 0; i < n; i++)
        order[i] = i;

    radix_sort(elems, order);

    for (int i : order)
        std::cout
            << elems[i].first
            << "\t"
            << elems[i].second
            << '\n';
}