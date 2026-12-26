#include "xtea.h"
#include <array>
#include <cstdint>

void xtea::xtea64BitsPadding (std::vector <std::byte>& buffer){ //выравнивание буфера для xtea. стандарт PKCS#7
    uint32_t padLen = 8 - buffer.size() % 8; // количество недостающих бит до 8 бит
    buffer.resize(padLen + buffer.size(), static_cast <std::byte> (padLen)); //расширение ветора до 8 бит снизу и выравнивание по стандарту PKCS#7
}

bool xtea::xtea64BitsUnpadding (std::vector<std::byte>& buffer){ //удаление лишних битов для получения исходного буфера
    if ((buffer.empty())) //если буфер пуст или филлеры вне 0..8
        return false;

    uint32_t padLen = static_cast<uint32_t> (buffer.back()); //получаем количество добавочных бит от функции Padding

    if (padLen > 8 || padLen == 0) //минимальный паддинг в PKCS#7 1 байт
        return false;

    uint32_t buffSize = buffer.size();

    for (size_t i = buffSize - padLen; i < buffSize; i++)
        if (static_cast<uint32_t> (buffer[i]) != padLen)
            return false;

    buffer.resize(buffer.size() - padLen);
    return true;
}

void xtea::xteaDecomposeBuffer (std::vector<std::byte>& buffer, uint32_t& v0, uint32_t& v1, size_t& offset){ //разделение буфера на левую и правую части
    v0 = 0, v1 = 0; //инициализация левого и правого блока для шифрования
    for (uint32_t i = 0; i < 8; i++) //длина буфера 32 байта
        if (i < 4)
            v0 |= static_cast<uint32_t> (buffer[offset + i]) << (i * 8);
        else
            v1 |= static_cast<uint32_t> (buffer[offset + i]) << (i - 4) * 8;
}

void xtea::xteaComposeBuffer(std::vector<std::byte>& buffer, uint32_t& v0, uint32_t& v1, size_t offset){ //создание буфера из левой и правой частей

    for (uint32_t i = 0; i < 8; i++)
        if (i < 4)
        buffer[offset + i] = static_cast<std::byte> (v0 >> i * 8 & 0xFF);
    else
        buffer[offset + i] = static_cast<std::byte> (v1 >> (i - 4) * 8 & 0xFF);
}

std::array<uint32_t, 4> xtea::getKeyUINT32 (const std::string& key){
    std::array <uint32_t, 4> binKey {}; //ключ 16 байт, инициализирован нулями

    for (uint32_t i = 0; i < 4; i++) //идет по 4м массивам по 4 байта каждый
        for (uint32_t j = 0; j < 4; j++) //перебирает 4 байта
            binKey[i] |= static_cast<uint32_t> (static_cast <uint32_t>(key[4 * i + j] & 0xFF) << j * 8 ); //пишет в юинт32 побитово ключ

    return binKey;
}

void xtea::xtea32RoundsCalc (uint32_t& v0, uint32_t& v1, std::array <uint32_t, 4>& keyBin){
    uint32_t sum = 0;

    for (uint32_t i = 0; i < 32; i++){ //создание таблицы фейсталя на 32 раунда
        v0 += (((v1 << 4) ^ (v1 >> 5)) + v1) ^ (sum + keyBin[sum & 3]);
        sum += delta;
        v1 += (((v0 << 4) ^ (v0 >> 5)) + v0) ^ (sum + keyBin[(sum >> 11) & 3]);
    }
}

void  xtea::xtea32RoundsReverseCalc (uint32_t& v0, uint32_t& v1, const std::array<uint32_t, 4>& keyBin){
    uint32_t sum = delta * 32;

    for (uint32_t i = 0; i < 32; i++){ //создание таблицы фейсталя на 32 раунда
        v1 -= (((v0 << 4) ^ (v0 >> 5)) + v0) ^ (sum + keyBin[(sum >> 11) & 3]);
        sum -= delta;
        v0 -= (((v1 << 4) ^ (v1 >> 5)) + v1) ^ (sum + keyBin[sum & 3]);
    }
}

bool xtea::encrypt (std::vector<std::byte>& buffer, const std::string& key){ //little endian, ключ 16 байт
    if (key.size() != 16) //если размер ключа не ровно 16 байт
        return false;

    uint32_t v0 = 0, v1 = 0; //левый правый блок из буфера по чанкам
    size_t offset = 0; //смещение курсора чтения буфера
    std::array<uint32_t, 4> keyBin = getKeyUINT32 (key); //16 байтный ключ в бинарнике
    xtea64BitsPadding (buffer); //выравнивание буфера до 8 байт снизу

    while ((buffer.size() - offset) >= 8){
        xteaDecomposeBuffer (buffer, v0, v1, offset); //разбитие данных на 2 блока
        xtea32RoundsCalc (v0, v1, keyBin); //создание таблицы фейсталя 32 раунда
        xteaComposeBuffer (buffer, v0, v1, offset); //сбор зашифрованной левой правой части в буфер по чанку
        offset += 8; //итерируем для следующего чанка
        }
    return true;
}

bool xtea::decrypt (std::vector<std::byte>& buffer, const std::string& key){ //xtea дешифрование
    if (key.size() != 16) //если размер ключа не ровно 16 байт
        return false;

    if ((buffer.size() % 8 != 0) || (buffer.empty())) //если буфер пустой либо не кратен 8ми байтам
        return false;

    uint32_t v0 = 0, v1 = 0; //левый правый блок из буфера по чанкам
    size_t offset = 0; //смещение курсора чтения буфера
    std::array<uint32_t, 4> keyBin = getKeyUINT32 (key); //16 байтный ключ в бинарнике

    while (offset < buffer.size()){
        xteaDecomposeBuffer (buffer, v0, v1, offset); //разбитие данных на 2 блока
        xtea32RoundsReverseCalc (v0, v1, keyBin); //обратный проход 32 раунда по таблице фейсталя
        xteaComposeBuffer (buffer, v0, v1, offset); //сбор зашифрованной левой правой части в буфер по чанку
        offset += 8; //итерируем для следующего чанка
    }
    return xtea64BitsUnpadding (buffer);
}
