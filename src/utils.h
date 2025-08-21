#ifndef UTILS_H
#define UTILS_H
#include <string>
#include <vector>

const std::string newl = "\033[B\r"; 

std::string repeat(int n, std::string c);
bool find_value(const std::vector<int>& data, int value);

#endif
