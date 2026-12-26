#include <cstdint>
#include <numeric>
#include "rc4.h"

bool rc4::encrypt (std::vector<std::byte>& buffer, const std::string& key){
    if (key.empty())
        return false;

    uint8_t shiftArray [256];
    std::iota(std::begin (shiftArray), std::end (shiftArray), 0);
    uint8_t key_byte = 0, j = 0, i = 0;

    for (int idx = 0; idx < 256; idx++){
        j += shiftArray[idx] + static_cast<uint8_t> (key [idx % key.length()]);
        std::swap (shiftArray[idx], shiftArray[j]);
    }

    j = 0;

    for (size_t idx = 0; idx < buffer.size(); idx++){
        i += 1;
        j += shiftArray[i];
        std::swap (shiftArray[i], shiftArray[j]);
        key_byte = shiftArray [(shiftArray [i] + shiftArray [j]) & 0XFF];
        buffer[idx] ^= static_cast<std::byte> (key_byte);
    }
    return true;
}

bool rc4::decrypt (std::vector<std::byte>& buffer, const std::string& key){
    return encrypt(buffer, key);
}