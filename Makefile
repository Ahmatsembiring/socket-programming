CC     = gcc
CFLAGS = -Wall -Wextra

all: serverUDP clientUDP serverTCP clientTCP

serverUDP: serverUDP.c
	$(CC) $(CFLAGS) $< -o $@
clientUDP: clientUDP.c
	$(CC) $(CFLAGS) $< -o $@
serverTCP: serverTCP.c
	$(CC) $(CFLAGS) $< -o $@
clientTCP: clientTCP.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f serverUDP clientUDP serverTCP clientTCP
