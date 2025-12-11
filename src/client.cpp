#include <iostream>
#include <string>
#include <cstring>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    int sock;
    sockaddr_in server{};
    std::string message;
    char server_reply[2000];

    sock = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_addr.s_addr = inet_addr("127.0.0.1");
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);

    connect(sock, (sockaddr*)&server, sizeof(server));

    while (true) {
        std::cout << "You: ";
        std::getline(std::cin, message);

        send(sock, message.c_str(), message.size(), 0);

        memset(server_reply, 0, sizeof(server_reply));
        recv(sock, server_reply, sizeof(server_reply), 0);

        std::cout << "Server: " << server_reply << std::endl;
    }

    close(sock);
    return 0;
}
