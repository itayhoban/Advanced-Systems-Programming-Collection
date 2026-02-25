# imports the socket and enables the creation of UDP using socket function with  address IPv4 and UDP.
from socket import socket, AF_INET, SOCK_DGRAM
# Creates a UDP socket using the IPv4 address.
s = socket(AF_INET, SOCK_DGRAM)
# Assigns an empty string to the variable.
src_ip = ''
# Assigns the port number 12345 used as the source port for network.
src_port = 12345
# Binds the UDP socket to source IP address and port number.
s.bind((src_ip, src_port))

# Infinite loop
while True:
    # Receives up to 2048 bytes of data from the socket  and stores the data.
    data, sender_info = s.recvfrom(2048)
    # Decodes the data using UTF-8 encoding and print it.
    print(data.decode('utf-8'))
    # Prints the sender's information, such as the IP address and port.
    print(sender_info)
    # Sends the uppercase version of the received data back to the sender.
    s.sendto(data.upper(), sender_info)