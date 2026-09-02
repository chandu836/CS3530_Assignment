<!-- # CS3530 Computer Networks Assignment

## 1. Question 1 — getaddrinfo()

The client accepts the server hostname and port from the command line.

### Compile

```bash
gcc client.c -o client -lssl -lcrypto
gcc server.c -o server -lssl -lcrypto
```

### Run

Start the server:

```bash
./server 12345
```

Run the client:

```bash
./client <hostname> 12345
```

Example:

```bash
./client localhost 12345
```

For IPv4 loopback:

```bash
./client 127.0.0.1 12345
```

For IPv6 loopback:

```bash
./client ::1 12345
```

### DNS Capture

In another terminal:

```bash
sudo tcpdump -i any -n -A 'port 53'
```

Then run the client using a hostname that is resolved through DNS.

> `localhost` may be resolved using `/etc/hosts`, so it may not generate a DNS query. Use a hostname that causes an actual DNS lookup for the DNS demonstration.

---

## 2. Question 2 — Additional Features

The following features are included:

1. Timestamp
2. IPv6
3. SSL/TLS
4. IPv6 Multicast

### 2.1 Timestamp

Timestamps are displayed when messages are sent and received by the client and server.

No additional compilation options are required.

Run the client and server normally:

```bash
./server 12345
```

```bash
./client localhost 12345
```

---

### 2.2 IPv6

The client and server support IPv6 communication.

Start the server:

```bash
./server 12345
```

Run the client using IPv6 loopback:

```bash
./client ::1 12345
```

IPv4 can also be tested using:

```bash
./client 127.0.0.1 12345
```

---

### 2.3 SSL/TLS

OpenSSL is used to provide encrypted communication and server certificate verification.

Install the required packages on Ubuntu/WSL:

```bash
sudo apt update
sudo apt install gcc libssl-dev tcpdump
```

Compile:

```bash
gcc server.c -o server -lssl -lcrypto
gcc client.c -o client -lssl -lcrypto
```

Run the server:

```bash
./server 12345
```

Run the client:

```bash
./client 127.0.0.1 12345
```

IPv6 can also be tested:

```bash
./client ::1 12345
```

The client verifies the server certificate using the CA certificate.

Required certificate files:

```text
ca.crt
server.crt
server.key
```

`ca.key` is used to create/sign the test certificates and should be kept private.

### TLS Packet Capture

In another terminal:

```bash
sudo tcpdump -i any -n -A 'port 12345'
```

Then run the TLS client and exchange messages.

The captured application data should not appear as ordinary plaintext because the communication is protected by TLS.

---

### 2.4 IPv6 Multicast

The multicast group used for testing is:

```text
ff02::1234
```

The multicast implementation allows a sender to transmit a message to an IPv6 multicast group so that multiple clients can receive the same message.

The exact multicast programs and commands will be added here after the final multicast implementation is completed.

---

## 3. Files

Main source files:

```text
client.c
server.c
```

Multicast source files:

```text
mclient.c
mserver.c
```

TLS certificate files:

```text
ca.crt
server.crt
server.key
```

---

## 4. Requirements

- Linux / WSL
- GCC
- OpenSSL development libraries
- tcpdump
- Wireshark (optional)

---

## 5. Useful Commands

### Compile

```bash
gcc server.c -o server -lssl -lcrypto
gcc client.c -o client -lssl -lcrypto
```

### Start Server

```bash
./server 12345
```

### Start Client

```bash
./client localhost 12345
```

### IPv4 Client

```bash
./client 127.0.0.1 12345
```

### IPv6 Client

```bash
./client ::1 12345
```

### DNS Capture

```bash
sudo tcpdump -i any -n -A 'port 53'
```

### TLS/Echo Traffic Capture

```bash
sudo tcpdump -i any -n -A 'port 12345'
```

### Check Listening Port

```bash
sudo ss -lntp | grep 12345
``` -->
# CS3530 Computer Networks Assignment

## 1. Question 1 — getaddrinfo()

The client accepts the server hostname and port from the command line.

### Compile

```bash
gcc client.c -o client -lssl -lcrypto
gcc server.c -o server -lssl -lcrypto
```

### Run

Start the server:

```bash
./server 12345
```

Run the client:

```bash
./client <hostname> 12345
```

Example:

```bash
./client localhost 12345
```

For IPv4 loopback:

```bash
./client 127.0.0.1 12345
```

For IPv6 loopback:

```bash
./client ::1 12345
```

### DNS Capture

In another terminal:

```bash
sudo tcpdump -i any -n -A 'port 53'
```

Then run the client using a hostname that is resolved through DNS.

> `localhost` may be resolved using `/etc/hosts`, so it may not generate a DNS query. Use a hostname that causes an actual DNS lookup for the DNS demonstration.

---

## 2. Question 2 — Additional Features

The following features are included:

1. Timestamp
2. IPv6
3. SSL/TLS
4. IPv6 Multicast

### 2.1 Timestamp

Timestamps are displayed when messages are sent and received by the client and server.

No additional compilation options are required.

Run the client and server normally:

```bash
./server 12345
```

```bash
./client localhost 12345
```

---

### 2.2 IPv6

The client and server support IPv6 communication.

Start the server:

```bash
./server 12345
```

Run the client using IPv6 loopback:

```bash
./client ::1 12345
```

IPv4 can also be tested using:

```bash
./client 127.0.0.1 12345
```

---

### 2.3 SSL/TLS

OpenSSL is used to provide encrypted communication and server certificate verification.

Install the required packages on Ubuntu/WSL:

```bash
sudo apt update
sudo apt install gcc libssl-dev tcpdump
```

Compile:

```bash
gcc server.c -o server -lssl -lcrypto
gcc client.c -o client -lssl -lcrypto
```

Run the server:

```bash
./server 12345
```

Run the client:

```bash
./client 127.0.0.1 12345
```

IPv6 can also be tested:

```bash
./client ::1 12345
```

The client verifies the server certificate using the CA certificate.

Required certificate files:

```text
ca.crt
server.crt
server.key
```

`ca.key` is used to create/sign the test certificates and should be kept private.

### TLS Packet Capture

In another terminal:

```bash
sudo tcpdump -i any -n -A 'port 12345'
```

Then run the TLS client and exchange messages.

The captured application data should not appear as ordinary plaintext because the communication is protected by TLS.

---

### 2.4 IPv6 Multicast

The multicast group used for testing is:

```text
ff02::1234
```

The multicast implementation allows a sender (`mserver.c`) to transmit a message to an IPv6 multicast group so that multiple clients (`mclient.c`) using `select()` can receive the same message.

#### Compile

```bash
gcc mserver.c -o mserver
gcc mclient.c -o mclient
```

#### Run Multicast Receiver

Start the receiver first to join the group and listen for incoming data via `select()`:

```bash
./mclient 12345
```

#### Run Multicast Sender

In another terminal window, send a message to the group:

```bash
./mserver 12345 "Testing multicast with select"
```

---

## 3. Files

Main source files:

```text
client.c
server.c
```

Multicast source files:

```text
mclient.c
mserver.c
```

TLS certificate files:

```text
ca.crt
server.crt
server.key
```

---

## 4. Requirements

- Linux / WSL
- GCC
- OpenSSL development libraries
- tcpdump
- Wireshark (optional)

---

## 5. Useful Commands

### Compile

```bash
gcc server.c -o server -lssl -lcrypto
gcc client.c -o client -lssl -lcrypto
```

### Start Server

```bash
./server 12345
```

### Start Client

```bash
./client localhost 12345
```

### IPv4 Client

```bash
./client 127.0.0.1 12345
```

### IPv6 Client

```bash
./client ::1 12345
```

### DNS Capture

```bash
sudo tcpdump -i any -n -A 'port 53'
```

### TLS/Echo Traffic Capture

```bash
sudo tcpdump -i any -n -A 'port 12345'
```

### Check Listening Port

```bash
sudo ss -lntp | grep 12345
```
