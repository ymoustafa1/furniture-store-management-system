#pragma once
#include <chrono>
#include <cstdio>
#include <fstream>
#include <stdexcept>
#include <string>
#include <system_error>
#include <filesystem>

class SafeFile {
    std::string target;
    std::string temporary;
    std::ofstream stream;
public:
    explicit SafeFile(const std::string& path)
        : target(path), temporary(path + ".tmp." +
              std::to_string(std::chrono::high_resolution_clock::now().time_since_epoch().count())),
          stream(temporary, std::ios::out | std::ios::trunc)
    {
        if (!stream.is_open())
            throw std::runtime_error("Could not open " + path + " for writing");
    }
    ~SafeFile() { stream.close(); std::remove(temporary.c_str()); }
    std::ofstream& output() { return stream; }
    void commit()
    {
        stream.close();
        if (!stream)
            throw std::runtime_error("Could not write " + target);
        std::error_code ec;
        std::filesystem::rename(temporary, target, ec);
        if (ec)
            throw std::runtime_error("Could not replace " + target);
    }
};
