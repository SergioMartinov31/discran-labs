#pragma once

#include <iostream>
#include <vector>
#include <algorithm>

#include "vector.hpp"

using Pair = std::pair<int, std::string>;

namespace sort
{

void counting_sort_for_radix(vector::Vector<Pair>& elems, int exp);
void radix_sort_int(vector::Vector<Pair>& elems);
void counting_sort_for_radix_bitwise(vector::Vector<Pair>& elems, int shift);
void radix_sort_int_bitwise(vector::Vector<Pair>& elems);
void counting_sort_int(vector::Vector<Pair>& elems);

} // namespace sort
