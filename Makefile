CC:= clang
OUT:= main

$(OUT): main.c
	$(CC) -std=c89 -Wall -Wextra -pedantic -x c main.c -o $(OUT)

clean:
	@rm -fr $(OUT)

PHONY: clean
