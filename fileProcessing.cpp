#include "fileProcessing.h"
#include <fstream>

bool fileProcessing::readFile (const std::string& fileName){
    std::ifstream file (fileName, std::ios::binary | std::ios::ate);
    if (!file.is_open())
        return false;

    std::streamsize file_size = file.tellg();
    file.seekg (0, std::ios::beg);

    if (file_size > 0){
        buffer.resize (file_size);
        if (file.read(reinterpret_cast<char*> (buffer.data()), file_size))
            return true;
    }

    buffer.clear();
    return false;
}

bool fileProcessing::writeFile (const std::string& fileName){
    if (buffer.empty())
        return false;

    std::ofstream file (fileName, std::ios::binary | std::ios::out);
    if (!file.is_open ())
        return false;

    if (file.write (reinterpret_cast<char*> (buffer.data()), buffer.size()))
        return true;

    return false;
}

std::vector<std::byte>& fileProcessing::sendBuffer(){
    return buffer;
}