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
    // The code initializes the Winsock library for network and ensure that the system is ready for socket operations.
    WSADATA wsaData;
    int wsaResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (wsaResult != 0) {
        perror("WSAStartup failed");
        return 1;
    }

    // Defines the server's IP address as 127.0.0.1 (localhost) and the port number as 5555.
    const char* ip_address = "127.0.0.1";
    const int port_no = 5555;

    // Creates a UDP socket and checks for errors. if the socket creation fails, it reports the error, clean and exits.
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        perror("Error creating socket");
        WSACleanup(); // Cleanup Winsock before exiting
        return 1;
    }

    // Initializes a structure to specify the server's address and port, setting it for IPv4 and converting the IP address and port number.
    struct sockaddr_in sin;
    memset(&sin, 0, sizeof(sin));
    sin.sin_family = AF_INET;
    sin.sin_addr.s_addr = inet_addr(ip_address);
    sin.sin_port = htons(port_no);

    // Defines a string "hello" and calculate length and stores it.
    char data[] = "hello";
    int data_len = sizeof(data);

    // Sends the data to the specified address, and checks for errors, closing the socket and clean if there is an error.
    int sent_bytes = sendto(sock, data, data_len, 0, (struct sockaddr *) &sin, sizeof(sin));
    if (sent_bytes < 0) {
        perror("Error writing to socket");
        closesocket(sock);
        WSACleanup(); 
        return 1;
    }

    // Defines a structure to store incoming address information, initializes its size, and creates a buffer to store the data.
    struct sockaddr_in from;
    int from_len = sizeof(struct sockaddr_in);
    char buffer[4096];

    // Receive response from the server
    int bytes = recvfrom(sock, buffer, sizeof(buffer), 0, (struct sockaddr *) &from, &from_len);
    if (bytes < 0) {
        perror("Error reading from socket");
        closesocket(sock);
        WSACleanup(); // Cleanup Winsock before exiting
        return 1;
    }

    cout << "The server sent: " << buffer << endl;

    // Close the socket
    closesocket(sock);

    // Cleanup Winsock
    WSACleanup();

    return 0;
}