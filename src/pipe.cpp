#include <iostream>
#include <unistd.h>

int main() {
    int fd[2];
    pipe(fd);

    pid_t pid = fork();

    if (pid == 0) {
        close(fd[0]); 
        std::string msg = "Hello from child!";
        write(fd[1], msg.c_str(), msg.size());
        close(fd[1]);
    } else {
        close(fd[1]);
        char buffer[100];
        read(fd[0], buffer, sizeof(buffer));
        std::cout << "Parent received: " << buffer << "\n";
        close(fd[0]);
    }

    return 0;
}
