.PHONY: run clean test test-run
CC = gcc
CFLAGS =  -Iinclude #-Wall -Wextra
OBJ_DIR = obj
TARGET = run
TEST_OBJ_DIR = obj_test
TEST_TARGET = test_run

GREEN = \033[0;32m
RED = \033[0;31m
YELLOW = \033[1;33m
NC = \033[0m



OBJS = $(OBJ_DIR)/main.o \
       $(OBJ_DIR)/polynomial.o \
       $(OBJ_DIR)/int_poly.o \
       $(OBJ_DIR)/float_poly.o
TEST_OBJS = $(TEST_OBJ_DIR)/test_int_poly.o \
            $(TEST_OBJ_DIR)/polynomial.o \
            $(TEST_OBJ_DIR)/int_poly.o

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)
$(TEST_OBJ_DIR):
	mkdir -p $(TEST_OBJ_DIR)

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


$(TEST_OBJ_DIR)/test_int_poly.o: tests/test_int_poly.c include/polynomial.h | $(TEST_OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(TEST_OBJ_DIR)/polynomial.o: src/polynomial.c include/polynomial.h | $(TEST_OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(TEST_OBJ_DIR)/int_poly.o: src/int_poly.c include/polynomial.h | $(TEST_OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@




test: $(TEST_TARGET)
# 	@./$(TEST_TARGET); \
# 	RESULT=$$?; \
# 	if [ $$RESULT -eq 0 ]; then \
# 		echo "$(GREEN)Все тесты пройдены успешно!$(NC)"; \
# 	else \
# 		echo "$(RED)Некоторые тесты провалены!$(NC)"; \
# 	fi
test-run:
	@if [ -f ./$(TEST_TARGET) ]; then \
		./$(TEST_TARGET); \
	else \
		echo "Тесты еще не скомпилированы. Выполните 'make test'"; \
	fi

clean:
	rm -f $(TARGET) $(TEST_TARGET)
	rm -rf $(OBJ_DIR) $(TEST_OBJ_DIR)