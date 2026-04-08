.PHONY: run clean

main.o: src/main.c
	gcc -c src/main.c -o obj/main.o
polynomial.o: src/polynomial.c
	gcc -c src/polynomial.c -o obj/polynomial.o
int_poly.o: src/int_poly.c
	gcc -c src/int_poly.c -o obj/int_poly.o
float_poly.o: src/float_poly.c
	gcc -c src/float_poly.c -o obj/float_poly.o
run: main.o polynomial.o int_poly.o float_poly.o
	gcc -o run obj/main.o obj/polynomial.o obj/int_poly.o obj/float_poly.o
clean:
	rm -rf run a.out *.o