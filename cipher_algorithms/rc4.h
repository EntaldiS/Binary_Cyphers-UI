#pragma once

#ifndef RC4_H
#define RC4_H

#include "ICipher.h"
#include <vector>
#include <string>

class rc4 : public ICipher{
public:
    bool encrypt(std::vector<std::byte>& buffer, const std::string& key) override;
    bool decrypt(std::vector<std::byte>& buffer, const std::string& key) override;
};

#endif // RC4
