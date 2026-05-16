#pragma once
#include <stdio.h>
#include <stdlib.h>

#define POLY_INT 1
#define POLY_FLOAT 2

typedef struct Typeinfo Typeinfo;
typedef struct polynomial polynom;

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
	void **coeffs;
	Typeinfo *type;
	size_t size;
	size_t capacity;
};

int len_poly(void *head);
int free_poly(polynom *head);

polynom *create_polynomial(Typeinfo *type);
int polynomial_append(polynom *p, void *coeff);
void *polynomial_get(polynom *p, size_t index);

const Typeinfo *get_typeinfo_int(void);
const Typeinfo *get_typeinfo_float(void);