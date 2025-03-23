
CC = gcc
CFLAGS = -Wall -g -Iinclude `pkg-config --cflags glib-2.0`
LDFLAGS = `pkg-config --libs glib-2.0`

SRC = $(wildcard src/*.c)
SERVER_SRC = $(filter-out src/dclient.c, $(SRC))
CLIENT_SRC = $(filter-out src/dserver.c, $(SRC))
SERVER_OBJ = $(patsubst src/%.c, obj/%.o, $(SERVER_SRC))
CLIENT_OBJ = $(patsubst src/%.c, obj/%.o, $(CLIENT_SRC))

all: folders dserver dclient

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

obj/%.o: src/%.c | obj
	$(CC) $(CFLAGS) -c $< -o $@


clean:
	rm -f obj/* tmp/* bin/*
	@echo "Everything Cleaned!" 
