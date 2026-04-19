CC      = gcc
CFLAGS  = $(shell pkg-config --cflags gtk+-3.0) -Iinclude -Wall -Wextra -g
LDFLAGS = $(shell pkg-config --libs gtk+-3.0)

SRC_DIR = src
OBJ_DIR = obj
TARGET  = wallet-controller

SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))

.PHONY: all clean

all: $(TARGET)

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)

clean:
	rm -rf $(OBJ_DIR) $(TARGET)
