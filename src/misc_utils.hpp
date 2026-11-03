#include <algorithm>
#include <cctype>
#include <string>
#include <iostream>

std::string toLowerCase(std::string raw) {
    std::transform(raw.begin(), raw.end(), raw.begin(),
                [](unsigned char c) {return tolower(c); });
    return raw;
}
