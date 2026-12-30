CC=gcc
EXEC=rpg.out
GRUPO=1
NTAR=3

SRC_DIR=src
OBJ_DIR=obj
SRC_FILES=$(wildcard $(SRC_DIR)/*.c)
OBJ_FILES=$(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRC_FILES))
INCLUDE=-I./inc/

CFLAGS=-std=c11 -Wall -Wextra -Wpedantic -O3

all: folders $(OBJ_FILES)
	$(CC) $(CFLAGS) -o build/$(EXEC) $(OBJ_FILES)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c -o $@ $^ $(INCLUDE)

.PHONY: clean folders run send

clean:
	rm -f $(OBJ_FILES)
	rm -rf build/*

folders:
	mkdir -p src obj inc build

run: all
	@./build/$(EXEC)

send:
	tar czf $(GRUPO)-$(NTAR).tgz --transform 's,^,$(GRUPO)-$(NTAR)/,' Makefile src inc mazmorra.txt README.md