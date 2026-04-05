#pragma once
#include <stdio.h>
#include <stdlib.h>
#define MAXLENCOEF 20
#define POLY_INT 1
#define POLY_FLOAT 2

typedef struct polynomial polynom;
typedef struct Typeinfo Typeinfo;

int len_poly(void *head);
// int multiplication(polynom *head, void *multiplier);
// int fold_polynoms(polynom *head1, polynom *head2, polynom *head_result);
struct Typeinfo {
	int (*len_poly)(void *head);
	int (*multiplication)(polynom *head, void *multiplier);
	int (*fold_polynoms)(polynom *head1, polynom *head2, polynom **head_result);
};

struct polynomial {
	void *coef;
	polynom *next;
	Typeinfo *type;
};
int free_poly(polynom *head);
extern Typeinfo typeinfo_int;
extern Typeinfo typeinfo_float;
