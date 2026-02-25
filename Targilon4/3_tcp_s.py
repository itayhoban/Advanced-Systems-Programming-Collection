# Imports the socket, enabling network.
import socket
# Creates a TCP socket using the IPv4 address.
server = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
# Initializes an empty string variable.
server_ip = ''
# Sets the destination port number to 12345.
server_port = 12345
# Binds the server socket to the specified IP address and port.
server.bind((server_ip, server_port))
# Makes the server socket listen for incoming connections, with a maximum queue of 5 pending connections.
server.listen(5)
# Starts a loop that continues forever.
while True:
    # Accepts an incoming client connection and returns a new socket object and the client's address.
    client_socket, client_address = server.accept()
    # Prints the address of the connected client.
    print('Connection from: ', client_address)
    # Receives up to 1024 bytes of data from the client.
    data = client_socket.recv(1024)
    # This line checks if the received data is not an empty string.
    while not data.decode('utf-8') == '':
        # Prints the received data, sends back the uppercase version, and waits for the client.
        print('Received: ', data.decode('utf-8'))
        client_socket.send(data.upper())
        data = client_socket.recv(1024)
    # Prints a message when the client disconnects and closes the client socket.
    print('Client disconnected')
    client_socket.close()