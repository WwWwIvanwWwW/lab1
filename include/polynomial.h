// polynomial.h
#pragma once
#include <stdio.h>
#include <stdlib.h>

#define MAXLENCOEF 20
#define POLY_INT 1
#define POLY_FLOAT 2

typedef struct polynomial polynom;
typedef struct Typeinfo Typeinfo;

int len_poly(void *head);
int free_poly(polynom *head);

struct Typeinfo {
	int (*len_poly)(void *head);
	int (*multiplication)(polynom *head, void *multiplier, polynom **head_res);
	int (*fold_polynoms)(polynom *head1, polynom *head2, polynom **head_result);
	int (*calculate_value)(polynom *head, void *value, void *result);
	int (*multiply_polynoms)(polynom *head1, polynom *head2,
							 polynom **head_result);
	int (*composition_polynoms)(polynom *head1, polynom *head2,
								polynom **head_result);
};

struct polynomial {
	void *coef;
	polynom *next;
	Typeinfo *type;
};

const Typeinfo *get_typeinfo_int(void);
const Typeinfo *get_typeinfo_float(void);