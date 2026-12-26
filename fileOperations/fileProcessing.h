#ifndef FILEPROCESSING_H
#define FILEPROCESSING_H

#include <vector>
#include <string>

class fileProcessing {

private:
    std::vector<std::byte> buffer; // буфер данных с файла

public:
    bool readFile (const std::string& fileName);
    bool writeFile (const std::string& fileName);
    std::vector<std::byte>& sendBuffer(); //возвращает ссылку на вектор
};

#endif // FILEPROCESSING_H
