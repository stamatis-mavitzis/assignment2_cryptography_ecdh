CC = gcc
CFLAGS = -Wall -O2
LDFLAGS = -lsodium

TARGET = ecdh_assign_2

all: $(TARGET)

$(TARGET): ecdh_assign_2.c
	$(CC) $(CFLAGS) -o $(TARGET) ecdh_assign_2.c $(LDFLAGS)

clean:
	rm -f $(TARGET) *.o *.txt