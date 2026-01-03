#ifndef UTILS_H
#define UTILS_H

#include <vector>
#include <string>
#include <sstream>

inline std::vector<std::string> split(const std::string& s, char delim) {
    std::vector<std::string> out;
    std::stringstream ss(s);
    std::string item;
    while (getline(ss, item, delim))
        out.push_back(item);
    return out;
}

#endif

