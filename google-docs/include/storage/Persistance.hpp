#pragma once
#include <string>

class Persistance
{
public:
    virtual ~Persistance() = default;
    virtual bool save(const std::string &data) = 0;
};