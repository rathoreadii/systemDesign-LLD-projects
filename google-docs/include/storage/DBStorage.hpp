#pragma once
#include "Persistance.hpp"
#include <string>

class DBStorage : public Persistance
{
private:
    std::string connectionString;

public:
    explicit DBStorage(std::string connectionString = "default_connection_string");
    bool save(const std::string &data) override;
};