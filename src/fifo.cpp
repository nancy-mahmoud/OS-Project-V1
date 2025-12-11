#include <iostream>
#include <sys/stat.h>

int main() {
    const char* path = "/tmp/myfifo";

    mkfifo(path, 0666);
    std::cout << "FIFO created at: " << path << "\n";

    return 0;
}
