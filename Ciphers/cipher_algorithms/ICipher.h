#pragma once

#include <vector>
#include <string>
#include <cstddef>

class ICipher {
public:
    virtual ~ICipher () = default;
    virtual bool encrypt (std::vector<std::byte>& buffer, const std::string& key) = 0;
    virtual bool decrypt (std::vector<std::byte>& buffer, const std::string& key) = 0;

static std::string generateKey ();
};