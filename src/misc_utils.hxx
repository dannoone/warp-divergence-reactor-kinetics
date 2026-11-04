#pragma once
#include <algorithm>
#include <cctype>
#include <string>
#include <iostream>
#include <sstream>
#include <fstream>
#include <iomanip>

inline std::string toLowerCase(std::string raw) {
    std::transform(raw.begin(), raw.end(), raw.begin(),
                [](unsigned char c) {return tolower(c); });
    return raw;
}

inline long get_run_id(std::string log_path) {
    long lines = 0; // getting run id
    {
        std::ifstream in(log_path);
        std::string line;
        while (std::getline(in, line)) lines++;
    }
    long run_id = std::max(1L, lines);
    return run_id;
}

inline std::string get_output_filename(long run_id) {
    std::ostringstream name; // string builder
    name << "output/run_" << std::setw(3) << std::setfill('0') << run_id << ".csv"; // padding for 3 digits, filling w/ 0s and putting last as run_id
    std::string output_file = name.str();

    return output_file;
}