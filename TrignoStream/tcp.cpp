#include "tcp.h"
#include <stdlib.h>
#include <string>
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <netinet/in.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUF_SIZE 10000

static std::string unescape(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '\\' && i + 1 < s.size()) {
            switch (s[i + 1]) {
                case 'n':  out += '\n'; ++i; break;
                case 'r':  out += '\r'; ++i; break;
                case '0':  out += '\0'; ++i; break;
                case 't':  out += '\t'; ++i; break;
                case '\\': out += '\\'; ++i; break;
                default:   out += s[i]; break;
            }
        } else {
            out += s[i];
        }
    }
    return out;
}

void establishConnection(int& cmd_fd, std::string ip_address, int64_t port, bool greeting){
    cmd_fd = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in server_addr_cmd;
    server_addr_cmd.sin_family = AF_INET;
    server_addr_cmd.sin_port = htons(port);
    inet_pton(AF_INET, ip_address.c_str(), &server_addr_cmd.sin_addr);

    connect(cmd_fd, (struct sockaddr*)&server_addr_cmd, sizeof(server_addr_cmd));

    if(greeting == true){
        usleep(2000000);

        char greeting_buf[BUF_SIZE];
        int bytes = recv(cmd_fd, greeting_buf, sizeof(greeting_buf), 0);
        greeting_buf[bytes] = '\0';
        printf("Server Greeting: %s\n", greeting_buf);   
    }
}

void sendStringCommand(int& cmd_fd, const std::string& cmd, const std::string& terminator){
    if (cmd_fd < 0) return;

    std::string full_cmd = cmd + unescape(terminator);
    send(cmd_fd, full_cmd.c_str(), full_cmd.size(), 0);
    printf("Sent Command\n");

    usleep(1000000);

    char start_buf[BUF_SIZE];
    int start_bytes = recv(cmd_fd, start_buf, sizeof(start_buf) - 1, 0);
    start_buf[start_bytes] = '\0';
    printf("Response: %s\n", start_buf);
}
