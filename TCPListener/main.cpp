#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

 
#define NUM_SENSORS 16
#define FRAME_BYTES (NUM_SENSORS * sizeof(float))
#define BUF_SIZE 4096
#define IP_ADDRESS "10.75.15.89"

int main(int argc, char* argv[]){
    int cmd_fd = socket(AF_INET, SOCK_STREAM, 0);
    
    struct sockaddr_in server_addr_cmd;
    server_addr_cmd.sin_family = AF_INET;
    server_addr_cmd.sin_port = htons(50040);
    inet_pton(AF_INET, IP_ADDRESS, &server_addr_cmd.sin_addr);

    connect(cmd_fd, (struct sockaddr*)&server_addr_cmd, sizeof(server_addr_cmd));

    // int data_fd = socket(AF_INET, SOCK_STREAM, 0);

    // struct sockaddr_in server_addr_data;
    // server_addr_data.sin_family = AF_INET;
    // server_addr_data.sin_port = htons(50043);
    // inet_pton(AF_INET, "10.75.15.89", &server_addr_data.sin_addr);

    // connect(data_fd, (struct sockaddr*)&server_addr_data, sizeof(server_addr_data));

    char greeting_buf[BUF_SIZE];
    int bytes = recv(cmd_fd, greeting_buf, sizeof(greeting_buf), 0);
    greeting_buf[bytes] = '\0';
    printf("Server Greeting: %s\n", greeting_buf);

    send(cmd_fd, "START\r\n\r\n", 9, 0);
    printf("Sent: START\n");

    usleep(1000000);

    char start_buf[BUF_SIZE];
    int start_bytes = recv(cmd_fd, start_buf, sizeof(start_buf) - 1, 0);
    start_buf[start_bytes] = '\0';
    printf("START response: %s\n", start_buf);

    // usleep(1000000);

    // char data_buf[BUF_SIZE];
    // int data_bytes;
    // char frame_buf[FRAME_BYTES];
    // int frame_pos = 0;

    // while ((data_bytes = recv(data_fd, data_buf, sizeof(data_buf), 0)) > 0) {
    //     int consumed = 0;
    //     while(consumed < data_bytes){
    //         int needed = FRAME_BYTES - frame_pos;
    //         int available = data_bytes - consumed;
    //         int to_copy = (available < needed) ? available : needed;

    //         memcpy(frame_buf + frame_pos, data_buf + consumed, to_copy);
    //         frame_pos += to_copy;
    //         consumed += to_copy;

    //         if(frame_pos == FRAME_BYTES){
    //             float frame[NUM_SENSORS];
    //             memcpy(frame, frame_buf, FRAME_BYTES);
    //             for(int i = 0; i < NUM_SENSORS; i++){
    //                 printf("Sensor %d: %f\n", i, frame[i]);
    //             }
    //             printf("----\n");
    //             frame_pos = 0;
    //         }
    //     }
    // }

    // send(cmd_fd, "STOP\r\n\r\n", 8, 0);

    // close(cmd_fd);
    // close(data_fd);
    while(true){
        usleep(1000);
    }
}