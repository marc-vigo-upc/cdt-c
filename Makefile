# Modern portable Makefile for Constrained Delaunay Triangulation (CDT)
# Original algorithm and implementation by Marc Vigo-Anglada (UPC)

CC = gcc
CFLAGS = -O3 -Wall -Wextra -Isrc
LDFLAGS = -lm

AR = ar
ARFLAGS = rcs

SRC_DIR = src
OBJ_DIR = obj
BIN_DIR = bin

LIB_SRCS = \
	$(SRC_DIR)/delaunay.c \
	$(SRC_DIR)/llista.c \
	$(SRC_DIR)/llistav.c \
	$(SRC_DIR)/pdinscc.c \
	$(SRC_DIR)/pila.c \
	$(SRC_DIR)/poligon.c \
	$(SRC_DIR)/triangles.c \
	$(SRC_DIR)/vertexs.c

MAIN_SRC = $(SRC_DIR)/main.c

LIB_OBJS = $(LIB_SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
MAIN_OBJ = $(MAIN_SRC:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

TARGET = $(BIN_DIR)/cdt
LIB_TARGET = $(BIN_DIR)/libcdt.a

.PHONY: all clean library

all: $(TARGET)

library: $(LIB_TARGET)

$(TARGET): $(LIB_OBJS) $(MAIN_OBJ) | $(BIN_DIR)
	$(CC) $(LIB_OBJS) $(MAIN_OBJ) -o $@ $(LDFLAGS)

$(LIB_TARGET): $(LIB_OBJS) | $(BIN_DIR)
	$(AR) $(ARFLAGS) $@ $(LIB_OBJS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR) $(BIN_DIR):
	mkdir -p $@

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)
