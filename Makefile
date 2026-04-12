.PHONY: run clean test
CC = gcc
CFLAGS =  -Iinclude #-Wall -Wextra
OBJ_DIR = obj
TARGET = run
TEST_TARGET = test_run


OBJS = $(OBJ_DIR)/main.o \
       $(OBJ_DIR)/polynomial.o \
       $(OBJ_DIR)/int_poly.o \
       $(OBJ_DIR)/float_poly.o
TEST_OBJS = $(OBJ_DIR)/test_int_poly.o \
            $(OBJ_DIR)/polynomial.o \
            $(OBJ_DIR)/int_poly.o

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@

$(TEST_TARGET): $(TEST_OBJS)
	$(CC) $(CFLAGS) $^ -o $@

$(OBJ_DIR)/main.o: src/main.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/polynomial.o: src/polynomial.c include/polynomial.h | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/int_poly.o: src/int_poly.c include/polynomial.h | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/float_poly.o: src/float_poly.c include/polynomial.h | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@


$(OBJ_DIR)/test_int_poly.o: tests/test_int_poly.c include/polynomial.h | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@


test: $(TEST_TARGET)

clean:
	rm -f $(TARGET) $(TEST_TARGET)
	rm -rf $(OBJ_DIR)