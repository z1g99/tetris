#include "utils.h"
#include <vector>
#include <algorithm>

std::string repeat(int n, std::string c) {
    std::string str;
    for (int i = 0; i < n; i++) {
        str += c;
    }
    return str;
}

template<typename T>
bool find_value(const std::vector<int>& data, T value) {
    auto result = std::find(begin(data), end(data), value);
    return result != end(data);
}
