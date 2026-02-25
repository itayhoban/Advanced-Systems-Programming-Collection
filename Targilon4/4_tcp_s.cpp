#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <cstring>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

int main() {
    // Initializes the for network communication and checks for initialization errors.
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        cerr << "WSAStartup failed: " << WSAGetLastError() << endl;
        return 1;
    }

    const int server_port = 5555;

    // Creates a TCP socket for the server and checks if the socket creation was successful, cleaning if it fails.
    SOCKET server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock == INVALID_SOCKET) {
        cerr << "Error creating socket: " << WSAGetLastError() << endl;
        WSACleanup();
        return 1;
    }

    // The code initializes a structure to store server address information, setting it to accept
    // connections on any available network interface and the specified port.
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(server_port);

    // Binds the server socket to the specified IP address and port, and if it fails, it prints an error message and clean resources.
    if (bind(server_sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) {
        cerr << "Error binding socket: " << WSAGetLastError() << endl;
        WSACleanup();
        return 1;
    }

    // Listen for incoming connections
    if (listen(server_sock, 5) == SOCKET_ERROR) {
        cerr << "Error listening on socket: " << WSAGetLastError() << endl;
        WSACleanup();
        return 1;
    }

    cout << "Server is listening on port " << server_port << endl;

    while (true) {
        // Accepts an incoming client connection, retrieves the client's address, and if the connection fails
        // it prints an error message and waits for the next client.
        struct sockaddr_in client_addr;
        int client_addr_len = sizeof(client_addr);
        SOCKET client_sock = accept(server_sock, (struct sockaddr*)&client_addr, &client_addr_len);
        if (client_sock == INVALID_SOCKET) {
            cerr << "Error accepting client: " << WSAGetLastError() << endl;
            continue; // Wait for the next client
        }

        // Prints a message indicating that a client has connected and initializes a buffer to store incoming data.
        cout << "Client connected." << endl;
        char buffer[4096] = {0};

        // Continuously receives data from the client, prints it, and echoes the message back.
        // it stops if an error occurs or the client disconnects.
        while (true) {
            int bytes_received = recv(client_sock, buffer, sizeof(buffer) - 1, 0);
            if (bytes_received > 0) {
                buffer[bytes_received] = '\0';
                cout << "Received: " << buffer << endl;

                // Echo the message back to the client
                if (send(client_sock, buffer, bytes_received, 0) == SOCKET_ERROR) {
                    cerr << "Error sending data: " << WSAGetLastError() << endl;
                    break; // Stop serving this client
                }
            } else if (bytes_received == 0) {
                cout << "Client disconnected." << endl;
                break; // Stop serving this client
            } else {
                cerr << "Error receiving data: " << WSAGetLastError() << endl;
                break; // Stop serving this client
            }
        }

        // Close client socket after communication ends
        closesocket(client_sock);
        cout << "Client socket closed. Waiting for the next client..." << endl;
    }

    // Clean up resources
    WSACleanup();
    return 0;
}
