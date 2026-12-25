#ifndef FILEPROCESSING_H
#define FILEPROCESSING_H

#include <vector>
#include <string>

class fileProcessing {

private:
    std::vector<std::byte> buffer;

public:
    bool readFile (const std::string& fileName);
    bool writeFile (const std::string& fileName);
    std::vector<std::byte>& sendBuffer();
};

#endif