CC = clang
CFLAGS = -Wall -Wextra -Werror -Iinclude
SRC = src/*.c
OUT = bin/minish

all:
	mkdir -p bin
	$(CC) $(CFLAGS) $(SRC) -o $(OUT)
	chmod +x $(OUT)

clean:
	rm -rf bin