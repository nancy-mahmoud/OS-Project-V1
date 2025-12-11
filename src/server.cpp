#include <iostream>
#include <string>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int server_socket, client_socket;
    char buffer[1024];
    sockaddr_in server_addr{}, client_addr{};
    socklen_t client_len = sizeof(client_addr);

    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    bind(server_socket, (sockaddr*)&server_addr, sizeof(server_addr));

    listen(server_socket, 1);
    std::cout << "Server running... Waiting for connection\n";

    client_socket = accept(server_socket, (sockaddr*)&client_addr, &client_len);
    std::cout << "Client connected!\n";

    while (true) {
        memset(buffer, 0, sizeof(buffer));

        int bytes = recv(client_socket, buffer, sizeof(buffer), 0);
        if (bytes <= 0) {
            std::cout << "Client disconnected\n";
            break;
        }

        std::cout << "Client: " << buffer;

        std::cout << "You: ";
        std::string reply;
        std::getline(std::cin, reply);

        send(client_socket, reply.c_str(), reply.size(), 0);
    }

    close(client_socket);
    close(server_socket);
    return 0;
}
