.PHONY: run
main.o: src/main.c
	gcc -c src/main.c
polynomial.o: src/polynomial.c
	gcc -c src/polynomial.c
int_poly.o: src/int_poly.c
	gcc -c src/int_poly.c
float_poly.o: src/float_poly.c
	gcc -c src/float_poly.c
run: main.o polynomial.o int_poly.o float_poly.o
	gcc -o run main.o polynomial.o int_poly.o float_poly.o