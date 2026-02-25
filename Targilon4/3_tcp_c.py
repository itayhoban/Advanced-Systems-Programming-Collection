# Imports the socket, enabling network.
import socket
# Creates a TCP socket using the IPv4 address.
s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
# Sets the destination IP address to the local address.
dest_ip = '127.0.0.1'
# Sets the destination port number to 12345.
dest_port = 12345
# Establishes a connection to the server at the specified IP address and port.
s.connect((dest_ip, dest_port))
# Prompts the user to input a message to send.
msg = input("Message to send: ")
# Starts a loop that continues until the user types "quit".
while not msg == 'quit':
    # Sends the user-inputted message as a byte-encoded string to the server.
    s.send(bytes(msg, 'utf-8'))
    # This line receives up to 4096 bytes of data from the server.
    data = s.recv(4096)
    # Prints the message received from the server, decoded from bytes to a string.
    print("Server sent: ", data.decode('utf-8'))
    # Prompts the user to input a message and stores it.
    msg = input("Message to send: ")
# Closes the socket connection.
s.close()