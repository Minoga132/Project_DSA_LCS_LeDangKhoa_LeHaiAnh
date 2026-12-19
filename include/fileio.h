#ifndef FILEIO_H
#define FILEIO_H

#include <cstdint>
#include <string>
#include <vector>

// lúc nào cũng phải có lines.size() == hashes.size()
struct FileLines {
    std::vector<std::string> lines;
    std::vector<uint32_t> hashes;
};

// nó sẽ đọc file theo dòng rồi nó out và sẽ trả về false nếu ko mở đc file và về true nếu cái file đó mở đc mà nó rỗng, với cả là cái dòng cúi ko có \n thì vẫn tính 1 dòng nha mày
bool read_lines(const std::string &path, FileLines &out);
// sài djb2 nha cha
uint32_t hash_djb2(const std::string &s);

#endif