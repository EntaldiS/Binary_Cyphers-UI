#include "cyphers.h"
#include <numeric>
#include <array>
#include <cstdint>
#include <random>

void cyphers::xtea64BitsPadding (std::vector <std::byte>& buffer){
    uint32_t padLen = 8 - buffer.size() % 8;
    buffer.resize(padLen + buffer.size(), static_cast <std::byte> (padLen));
}

bool cyphers::xtea64BitsUnpadding (std::vector<std::byte>& buffer){
    if ((buffer.empty()))
        return false;

    uint32_t padLen = static_cast<uint32_t> (buffer.back());

    if (padLen > 8 || padLen == 0) //минимальный паддинг в PKCS#7 1 байт
        return false;

    uint32_t buffSize = buffer.size();

    for (size_t i = buffSize - padLen; i < buffSize; i++)
        if (static_cast<uint32_t> (buffer[i]) != padLen)
            return false;

    buffer.resize(buffer.size() - padLen);
    return true;
}

void cyphers::xteaDecomposeBuffer (std::vector<std::byte>& buffer, uint32_t& v0, uint32_t& v1, size_t& offset){
    v0 = 0, v1 = 0;
    for (uint32_t i = 0; i < 8; i++)
        if (i < 4)
            v0 |= static_cast<uint32_t> (buffer[offset + i]) << (i * 8);
        else
            v1 |= static_cast<uint32_t> (buffer[offset + i]) << (i - 4) * 8;
}

void cyphers::xteaComposeBuffer(std::vector<std::byte>& buffer, uint32_t& v0, uint32_t& v1, size_t offset){

    for (uint32_t i = 0; i < 8; i++)
        if (i < 4)
        buffer[offset + i] = static_cast<std::byte> (v0 >> i * 8 & 0xFF);
    else
        buffer[offset + i] = static_cast<std::byte> (v1 >> (i - 4) * 8 & 0xFF);
}

std::array<uint32_t, 4> cyphers::getKeyUINT32 (const std::string& key){
    std::array <uint32_t, 4> binKey {};

    for (uint32_t i = 0; i < 4; i++)
        for (uint32_t j = 0; j < 4; j++)
            binKey[i] |= static_cast<uint32_t> (static_cast <uint32_t>(key[4 * i + j] & 0xFF) << j * 8 ); //пишет в юинт32 побитово ключ
    return binKey;
}

void cyphers::xtea32RoundsCalc (uint32_t& v0, uint32_t& v1, std::array <uint32_t, 4>& keyBin){
    uint32_t sum = 0;

    for (uint32_t i = 0; i < 32; i++){ //создание таблицы фейсталя на 32 раунда
        v0 += (((v1 << 4) ^ (v1 >> 5)) + v1) ^ (sum + keyBin[sum & 3]);
        sum += delta;
        v1 += (((v0 << 4) ^ (v0 >> 5)) + v0) ^ (sum + keyBin[(sum >> 11) & 3]);
    }
}

void  cyphers::xtea32RoundsReverseCalc (uint32_t& v0, uint32_t& v1, const std::array<uint32_t, 4>& keyBin){
    uint32_t sum = delta * 32;

    for (uint32_t i = 0; i < 32; i++){ //создание таблицы фейсталя на 32 раунда
        v1 -= (((v0 << 4) ^ (v0 >> 5)) + v0) ^ (sum + keyBin[(sum >> 11) & 3]);
        sum -= delta;
        v0 -= (((v1 << 4) ^ (v1 >> 5)) + v1) ^ (sum + keyBin[sum & 3]);
    }
}

//=============================КОНЕЦ хелперов XTEA=========================================

bool cyphers::xteaEncrypt (std::vector<std::byte>& buffer, const std::string& key){
    uint32_t v0 = 0, v1 = 0;
    size_t offset = 0;
    std::array<uint32_t, 4> keyBin = getKeyUINT32 (key);
    xtea64BitsPadding (buffer);

    while ((buffer.size() - offset) >= 8){
        xteaDecomposeBuffer (buffer, v0, v1, offset);
        xtea32RoundsCalc (v0, v1, keyBin);
        xteaComposeBuffer (buffer, v0, v1, offset);
        offset += 8;
        }
    return true;
}

bool cyphers::xteaDecrypt (std::vector<std::byte>& buffer, const std::string& key){
    if (key.size() != 16)
        return false;

    if ((buffer.size() % 8 != 0) || (buffer.empty()))
        return false;

    uint32_t v0 = 0, v1 = 0;
    size_t offset = 0;
    std::array<uint32_t, 4> keyBin = getKeyUINT32 (key);

    while (offset < buffer.size()){
        xteaDecomposeBuffer (buffer, v0, v1, offset);
        xtea32RoundsReverseCalc (v0, v1, keyBin);
        xteaComposeBuffer (buffer, v0, v1, offset);
        offset += 8;
    }
    return xtea64BitsUnpadding (buffer);
}

bool cyphers::xorEncryptDecrypt (std::vector<std::byte>& buffer, const std::string& key){
    if (key.empty())
        return false;

    for (size_t i = 0; i < buffer.size(); i++)
        buffer[i] ^= static_cast<std::byte> (key [i % key.length()]);

    return true;
}

bool cyphers::rc4EncryptDecrypt (std::vector<std::byte>& buffer, const std::string& key){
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

std::string cyphers::keyGen (){
    std::string dictionary = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*()-_=+[]{}<>?",
                key = "";
    uint32_t keyLength = 16;

    std::random_device rand;
    std::mt19937 generator (rand ());
    std::uniform_int_distribution<> distribution (0, dictionary.size() - 1);

    for (uint32_t i = 0; i < keyLength; i++)
        key += dictionary [distribution (generator)];
    return key;
}