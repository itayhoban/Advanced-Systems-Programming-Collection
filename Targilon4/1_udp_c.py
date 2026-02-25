# imports the socket and enables the creation of UDP using socket function with AF_INET address (IPv4) and SOCK_DGRAM (UDP).
from socket import socket, AF_INET, SOCK_DGRAM

# Creates a UDP socket using IPv4 addressing.
s = socket(AF_INET, SOCK_DGRAM)

# Assigns the IP address (127.0.0.1), which refers to the my pc, to dst_ip.
dst_ip = '127.0.0.1'

# Assigns the port number 12345 to dst_port.
dst_port = 12345

# Send message "Hello" to IP address and port number using UDP socket.
s.sendto(b'Hello', (dst_ip,dst_port))

# Receive up to 2048 bytes of data from UDP socket and stores the data.
data, sender_info = s.recvfrom(2048)

# Decodes the received data from UTF-8 encoding and print it.
print(data.decode('utf-8'))
# 
print(sender_info)

# Print the IP address and port stored in this variable.
s.close()
