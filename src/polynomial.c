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
	p->len = 0;
	p->coeffs = (void **)malloc(p->len * sizeof(void *));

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
	return (int)p->len;
}

int free_poly(polynom *poly)
{
	if (!poly)
		return 0;

	for (size_t i = 0; i < poly->len; i++) {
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

	p->len++;
	void **new_coeffs = (void **)realloc(p->coeffs, p->len * sizeof(void *));
	if (!new_coeffs)
		return 1;
	p->coeffs = new_coeffs;
	p->coeffs[p->len - 1] = coeff;

	return 0;
}

void *polynomial_get(polynom *p, size_t index)
{
	if (!p || index >= p->len)
		return NULL;
	return p->coeffs[index];
}