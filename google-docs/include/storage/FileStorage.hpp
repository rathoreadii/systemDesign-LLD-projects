#pragma once
#include "Persistance.hpp"
#include <string>

class FileStorage : public Persistance
{
private:
    std::string filePath;

public:
    explicit FileStorage(std::string filePath = "saved_document.txt");
    bool save(const std::string &data) override;
};