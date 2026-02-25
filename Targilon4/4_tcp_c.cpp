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
    // Initializes the Winsock for socket and checks if the initialization is successful. printing an error message if it fails.
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        cerr << "WSAStartup failed: " << WSAGetLastError() << endl;
        return 1;
    }

    // Server IP & Server port
    const char* server_ip = "127.0.0.1";
    const int server_port = 5555;

    // Creates a TCP socket for the client and checks if the socket creation is successful
    // printing an error message and clean if it fails.
    SOCKET client_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (client_sock == INVALID_SOCKET) {
        cerr << "Socket creation failed: " << WSAGetLastError() << endl;
        WSACleanup();
        return 1;
    }

    // Initializes a structure for the server, setting it to zero
    // defining the address to IPv4, and specifying the server's port number.
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(server_port);

    // Convert IP address to binary form
    if (inet_pton(AF_INET, server_ip, &server_addr.sin_addr) <= 0) {
        cerr << "Invalid IP address format: " << WSAGetLastError() << endl;
        closesocket(client_sock);
        WSACleanup();
        return 1;
    }

    // Attempts to establish a connection to the server and if it fails, it outputs an error message and closes the socket.
    if (connect(client_sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) {
        cerr << "Failed to connect to server: " << WSAGetLastError() << endl;
        closesocket(client_sock);
        WSACleanup();
        return 1;
    }

    cout << "Connected to server " << server_ip << " on port " << server_port << endl;

    // Defines a message string and calculates its length, storing it.
    const char* message = "Hello from client!";
    int message_len = strlen(message);

    // Attempts to send a message to the server through the socket, and if it fails, it prints an error, closes the socket.
    if (send(client_sock, message, message_len, 0) == SOCKET_ERROR) {
        cerr << "Failed to send message: " << WSAGetLastError() << endl;
        closesocket(client_sock);
        WSACleanup();
        return 1;
    }

    cout << "Message sent to server: " << message << endl;

    // Receive server's response
    char buffer[4096] = {0};
    int bytes_received = recv(client_sock, buffer, sizeof(buffer) - 1, 0);

    // Checks if data received from the server, prints it if successful, or reports an error.
    if (bytes_received > 0) {
        buffer[bytes_received] = '\0'; // Null-terminate received string
        cout << "Received from server: " << buffer << endl;
    } else if (bytes_received == 0) {
        cout << "Connection closed by the server." << endl;
    } else {
        cerr << "Error receiving data: " << WSAGetLastError() << endl;
    }

    // Clean up and close socket
    closesocket(client_sock);
    WSACleanup();

    return 0;
}
