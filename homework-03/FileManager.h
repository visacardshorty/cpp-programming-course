#pragma once
#include <cstdio>
#include <stdexcept>
#include <string>

class FileManager {
private:
    std::FILE* file;

public:
    FileManager(const std::string& filename, const std::string& mode = "w") {
        file = std::fopen(filename.c_str(), mode.c_str());
        if (!file) {
            throw std::runtime_error("Не вдалося відкрити файл: " + filename);
        }
    }

    void write(const std::string& text) {
        if (std::fputs(text.c_str(), file) == EOF) {
            throw std::runtime_error("Помилка запису у файл");
        }
    }

    ~FileManager() {
        if (file) {
            std::fclose(file);
        }
    }

    FileManager(const FileManager&) = delete;
    FileManager& operator=(const FileManager&) = delete;
};
