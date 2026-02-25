#include <iostream>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <cstring>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

int main() {
    // Initializes the Winsock library, if it fails, an error message is printed and exit from server.
    WSADATA wsaData;
    int wsaResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (wsaResult != 0) {
        perror("WSAStartup failed");
        return 1;
    }

    // Sets the port number to 5555
    const int server_port = 5555;

    // Create a UDP socket
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        perror("Error creating socket");
        return 1;
    }

    // Initializes the structure to zero, ensuring it is cleared before use in socket.
    struct sockaddr_in sin;
    memset(&sin, 0, sizeof(sin));

    // Sets up the structure for an IPv4 address, binds to all available network interfaces,
    // and specifies the server's port number.
    sin.sin_family = AF_INET;
    sin.sin_addr.s_addr = INADDR_ANY;
    sin.sin_port = htons(server_port);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr*)&sin, sizeof(sin)) < 0) {
        perror("Error binding to socket");
        return 1;
    }

    // Declares a structure to store  address of the sender, defines its size, and creates a buffer to store the data.
    struct sockaddr_in from;
    int from_len = sizeof(struct sockaddr_in);
    char buffer[4096];

    // Receive data from the client
    while (true) {
        int bytes = recvfrom(sock, buffer, sizeof(buffer), 0, (struct sockaddr*)&from, &from_len);
    if (bytes < 0) {
        perror("Error reading from socket");
        return 1;
    }

    // Print the received message
    cout << "The client sent: " << buffer << endl;

    // Sends data from the buffer to the address specified, and checks if the sending operation succeeded.
    int sent_bytes = sendto(sock, buffer, bytes, 0, (struct sockaddr*)&from, sizeof(from));
    if (sent_bytes < 0) {
        perror("Error writing to socket");
        return 1;
    }
    }
    
    // Cleanup Winsock
    WSACleanup();

    return 0;
}