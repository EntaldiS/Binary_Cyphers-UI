#pragma once

#ifndef XOR_H
#define XOR_H

#include "ICipher.h"
#include <vector>
#include <string>

class xor_h : public ICipher{
private:
    bool encrypt(std::vector<std::byte>& buffer, const std::string& key) override;
    bool decrypt(std::vector<std::byte>& buffer, const std::string& key) override;
};

#endif // XOR_H
