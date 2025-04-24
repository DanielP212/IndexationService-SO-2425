
CC = gcc
CFLAGS = -Wall -g -Iinclude `pkg-config --cflags glib-2.0`
LDFLAGS = `pkg-config --libs glib-2.0`

SRC = $(wildcard src/*.c)
TESTS = src/testsfile.c src/filecontenttest.c

SERVER_SRC = $(filter-out src/dclient.c $(TESTS), $(SRC))
CLIENT_SRC = $(filter-out src/dserver.c $(TESTS), $(SRC))
SERVER_OBJ = $(patsubst src/%.c, obj/%.o, $(SERVER_SRC))
CLIENT_OBJ = $(patsubst src/%.c, obj/%.o, $(CLIENT_SRC))

TESTS_SRC = $(filter-out src/dclient.c src/dserver.c, $(SRC))
TESTS_OBJ = $(patsubst src/%.c, obj/%.o, $(TESTS_SRC))


all: folders dserver dclient

test: all testsfile
testsfile: bin/testsfile

objects: $(OBJ)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

dserver: bin/dserver

dclient: bin/dclient

folders:
	@mkdir -p src include obj bin tmp
	@echo "Created Folders!"

bin/dserver: $(SERVER_OBJ)
	$(CC) $(CFLAGS) $(LDFLAGS) $^ -o $@

bin/dclient: $(CLIENT_OBJ)
	$(CC) $(CFLAGS)  $(LDFLAGS) $^ -o $@

bin/testsfile: $(TESTS_OBJ)
	$(CC) $(CFLAGS)  $(LDFLAGS) $^ -o $@

obj/%.o: src/%.c | obj
	$(CC) $(CFLAGS) -c $< -o $@




clean:
	rm -f obj/* bin/*
	find ./tmp -name "*" -print0 | xargs -0 rm
	@echo "Everything Cleaned!" 
