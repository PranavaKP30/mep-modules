#include "tcp.h"
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

void establishConnection(int& fd, const std::string& ip_address, int64_t port){
    fd = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port   = htons(static_cast<uint16_t>(port));
    inet_pton(AF_INET, ip_address.c_str(), &server_addr.sin_addr);

    connect(fd, (struct sockaddr*)&server_addr, sizeof(server_addr));
}
