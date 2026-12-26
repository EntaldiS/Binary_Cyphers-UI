#include "fileProcessing.h"
#include <fstream>

bool fileProcessing::readFile (const std::string& fileName){
    std::ifstream file (fileName, std::ios::binary | std::ios::ate); // открываем файл в бинарном виде, переходим в его конец
    if (!file.is_open()) // если файл не открыт
        return false; //возвращаем флаг косяка

    std::streamsize file_size = file.tellg();
    file.seekg (0, std::ios::beg);

    if (file_size > 0){ //если файл не пустой
        buffer.resize (file_size); //иницализация размера для буфера
        if (file.read(reinterpret_cast<char*> (buffer.data()), file_size))
            return true;
    }

    buffer.clear(); //очищаем вектор в случае ошибки
    return false; // флаг если косяк
}

bool fileProcessing::writeFile (const std::string& fileName){
    if (buffer.empty()) // если буфер пустой, то выходим из метода
        return false;

    std::ofstream file (fileName, std::ios::binary | std::ios::out); //открываем только на запись в бинарнике
    if (!file.is_open ())
        return false;

    if (file.write (reinterpret_cast<char*> (buffer.data()), buffer.size()))
        return true;

    return false; //в случае косяка - фолс
}

std::vector<std::byte>& fileProcessing::sendBuffer(){ //возвращает ссылку на вектор
    return buffer;
}
