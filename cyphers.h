#ifndef CYPHERS_H
#define CYPHERS_H

#include <vector>
#include <string>
#include <array>
#include <cstdint>

class cyphers {
private:
    const uint32_t delta = 0x9E3779B9;

    std::array<uint32_t, 4> getKeyUINT32 (const std::string& key);
    void xtea64BitsPadding (std::vector <std::byte>& buffer);
    bool xtea64BitsUnpadding (std::vector<std::byte>& buffer);
    void xteaDecomposeBuffer (std::vector<std::byte>& buffer, uint32_t& v0, uint32_t& v1, size_t& offset);
    void xteaComposeBuffer (std::vector<std::byte>& buffer, uint32_t& v0, uint32_t& v1, size_t offset);
    void xtea32RoundsCalc (uint32_t& v0, uint32_t& v1, std::array<uint32_t, 4>& keyBin);
    void xtea32RoundsReverseCalc (uint32_t& v0, uint32_t& v1, const std::array<uint32_t, 4>& keyBin);

public:
    bool xorEncryptDecrypt (std::vector<std::byte>& buffer, const std::string& key); //XOR шифрование, енкрип- декрипт = одна функция
    bool rc4EncryptDecrypt (std::vector<std::byte>& buffer, const std::string& key); //xor с перестановкой ключа
    bool xteaEncrypt (std::vector<std::byte>& buffer, const std::string& key); //xtea шифрование с 16 байтным ключом
    bool xteaDecrypt (std::vector<std::byte>& buffer, const std::string& key); //xtea дешифрование
    std::string keyGen (); // генерация ключа из 16ти символов
};

#endif // CYPHERS_H
