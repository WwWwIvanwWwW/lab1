.PHONY: run clean
CC = gcc
CFLAGS =  -Iinclude #-Wall -Wextra
OBJ_DIR = obj
TARGET = run

OBJS = $(OBJ_DIR)/main.o \
       $(OBJ_DIR)/polynomial.o \
       $(OBJ_DIR)/int_poly.o \
       $(OBJ_DIR)/float_poly.o

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@

$(OBJ_DIR)/main.o: src/main.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/polynomial.o: src/polynomial.c include/polynomial.h | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/int_poly.o: src/int_poly.c include/int_poly.h include/polynomial.h | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/float_poly.o: src/float_poly.c include/float_poly.h include/polynomial.h | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET)
	rm -rf $(OBJ_DIR)