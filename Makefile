.PHONY: run clean test
CFLAGS = -Iinclude -lm -w #-Wall -Wextra
TARGET = run
TEST_TARGET = test_run


OBJS = obj/main.o \
       obj/polynomial.o \
       obj/int_poly.o \
       obj/float_poly.o \
	   obj/scan_int.o \
	   obj/scan_float.o

TEST_OBJS = obj/test_run.o \
            obj/test_int_poly.o \
            obj/test_float_poly.o \
            obj/polynomial.o \
            obj/int_poly.o \
            obj/float_poly.o

obj:
	mkdir -p obj

$(TARGET): $(OBJS)
	gcc $(CFLAGS) $^ -o $@

$(TEST_TARGET): $(TEST_OBJS)
	gcc $(CFLAGS) $^ -o $@

obj/main.o: src/main.c | obj
	gcc $(CFLAGS) -c $< -o $@

obj/polynomial.o: src/polynomial.c include/polynomial.h | obj
	gcc $(CFLAGS) -c $< -o $@

obj/int_poly.o: src/int_poly.c include/polynomial.h | obj
	gcc $(CFLAGS) -c $< -o $@

obj/float_poly.o: src/float_poly.c include/polynomial.h | obj
	gcc $(CFLAGS) -c $< -o $@

obj/scan_float.o: src/scan_float.c | obj
	gcc $(CFLAGS) -c $< -o $@

obj/scan_int.o: src/scan_int.c | obj
	gcc $(CFLAGS) -c $< -o $@

obj/test_run.o: tests/test_run.c | obj
	gcc $(CFLAGS) -c $< -o $@

obj/test_int_poly.o: tests/test_int_poly.c include/polynomial.h | obj
	gcc $(CFLAGS) -c $< -o $@

obj/test_float_poly.o: tests/test_float_poly.c include/polynomial.h | obj
	gcc $(CFLAGS) -c $< -o $@

test: $(TEST_TARGET)
	-./$(TEST_TARGET)

clean:
	rm -f $(TARGET) $(TEST_TARGET)
	rm -rf obj