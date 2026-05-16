#include "polynomial.h"
#include <string.h>

#define INITIAL_CAPACITY 4
#define CAPACITY_MULTIPLIER 2

polynom *create_polynomial(Typeinfo *type)
{
	polynom *p = (polynom *)malloc(sizeof(struct polynomial));
	if (!p)
		return NULL;

	p->type = (Typeinfo *)type;
	p->size = 0;
	p->capacity = INITIAL_CAPACITY;
	p->coeffs = (void **)malloc(p->capacity * sizeof(void *));

	if (!p->coeffs) {
		free(p);
		return NULL;
	}

	return p;
}

int len_poly(void *poly)
{
	if (!poly)
		return -1;
	polynom *p = (polynom *)poly;
	return (int)p->size;
}

int free_poly(polynom *poly)
{
	if (!poly)
		return 0;

	for (size_t i = 0; i < poly->size; i++) {
		if (poly->coeffs[i]) {
			free(poly->coeffs[i]);
		}
	}

	free(poly->coeffs);
	free(poly);

	return 0;
}

int polynomial_append(polynom *p, void *coeff)
{
	if (!p || !coeff)
		return 1;

	if (p->size >= p->capacity) {
		p->capacity *= CAPACITY_MULTIPLIER;
		void **new_coeffs =
			(void **)realloc(p->coeffs, p->capacity * sizeof(void *));
		if (!new_coeffs)
			return 1;
		p->coeffs = new_coeffs;
	}

	p->coeffs[p->size] = coeff;
	p->size++;

	return 0;
}

void *polynomial_get(polynom *p, size_t index)
{
	if (!p || index >= p->size)
		return NULL;
	return p->coeffs[index];
}