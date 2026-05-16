#include "polynomial.h"

int multiplication_float(polynom *head, void *multiplier, polynom **head_res);
int fold_polynoms_float(polynom *head1, polynom *head2, polynom **head_result);
int calculate_value_float(polynom *head, void *value, void *result);
int multiply_polynoms_float(polynom *head1, polynom *head2,
							polynom **head_result);
int composition_polynoms_float(polynom *head1, polynom *head2,
							   polynom **head_result);

const Typeinfo *get_typeinfo_float(void)
{
	static const Typeinfo typeinfo_float = {
		.len_poly = len_poly,
		.multiplication = multiplication_float,
		.fold_polynoms = fold_polynoms_float,
		.calculate_value = calculate_value_float,
		.multiply_polynoms = multiply_polynoms_float,
		.composition_polynoms = composition_polynoms_float};
	return &typeinfo_float;
}

int multiplication_float(polynom *head, void *multiplier, polynom **head_res)
{
	if (!head || !head_res)
		return 1;

	float multi = *(float *)multiplier;
	int n = len_poly(head);
	polynom *result = create_polynomial(head->type);
	if (!result)
		return 1;

	for (int i = 0; i < n; i++) {
		float *coeff = (float *)polynomial_get(head, i);
		if (!coeff) {
			free_poly(result);
			return 1;
		}
		float *new_coeff = (float *)malloc(sizeof(float));
		if (!new_coeff) {
			free_poly(result);
			return 1;
		}
		*new_coeff = (*coeff) * multi;
		if (polynomial_append(result, new_coeff)) {
			free(new_coeff);
			free_poly(result);
			return 1;
		}
	}

	*head_res = result;
	return 0;
}

int fold_polynoms_float(polynom *head1, polynom *head2, polynom **head_result)
{
	if (!head1 || !head2 || !head_result)
		return 1;

	int len1 = len_poly(head1);
	int len2 = len_poly(head2);
	int max_len = (len1 > len2) ? len1 : len2;
	polynom *result = create_polynomial(head1->type);
	if (!result)
		return 1;

	for (int i = 0; i < max_len; i++) {
		float *new_coeff = (float *)malloc(sizeof(float));
		if (!new_coeff) {
			free_poly(result);
			return 1;
		}
		*new_coeff = 0;

		if (i < len1) {
			float *coeff1 = (float *)polynomial_get(head1, i);
			if (coeff1)
				*new_coeff += *coeff1;
		}
		if (i < len2) {
			float *coeff2 = (float *)polynomial_get(head2, i);
			if (coeff2)
				*new_coeff += *coeff2;
		}

		if (polynomial_append(result, new_coeff)) {
			free(new_coeff);
			free_poly(result);
			return 1;
		}
	}

	*head_result = result;
	return 0;
}

int calculate_value_float(polynom *head, void *value, void *result)
{
	if (!head || !value || !result)
		return 1;

	float x = *(float *)value;
	float res = 0;
	float power = 1;
	int n = len_poly(head);

	for (int i = 0; i < n; i++) {
		float *coeff = (float *)polynomial_get(head, i);
		if (!coeff)
			return 1;
		res += (*coeff) * power;
		power *= x;
	}

	*(float *)result = res;
	return 0;
}

int multiply_polynoms_float(polynom *head1, polynom *head2,
							polynom **head_result)
{
	if (!head1 || !head2 || !head_result)
		return 1;

	int len1 = len_poly(head1);
	int len2 = len_poly(head2);
	int len_res = len1 + len2 - 1;
	polynom *result = create_polynomial(head1->type);
	if (!result)
		return 1;

	for (int i = 0; i < len_res; i++) {
		float *new_coeff = (float *)malloc(sizeof(float));
		if (!new_coeff) {
			free_poly(result);
			return 1;
		}
		*new_coeff = 0;
		if (polynomial_append(result, new_coeff)) {
			free(new_coeff);
			free_poly(result);
			return 1;
		}
	}

	for (int i = 0; i < len1; i++) {
		float *coeff1 = (float *)polynomial_get(head1, i);
		if (!coeff1) {
			free_poly(result);
			return 1;
		}
		for (int j = 0; j < len2; j++) {
			float *coeff2 = (float *)polynomial_get(head2, j);
			if (!coeff2) {
				free_poly(result);
				return 1;
			}
			float *res_coeff = (float *)polynomial_get(result, i + j);
			if (!res_coeff) {
				free_poly(result);
				return 1;
			}
			*res_coeff += (*coeff1) * (*coeff2);
		}
	}

	*head_result = result;
	return 0;
}

int composition_polynoms_float(polynom *head1, polynom *head2,
							   polynom **head_result)
{
	if (!head1 || !head2 || !head_result)
		return 1;

	int len1 = len_poly(head1);
	int len2 = len_poly(head2);
	int len_res = (len1 - 1) * (len2 - 1) + 1;

	polynom *result = create_polynomial(head1->type);
	if (!result)
		return 1;

	for (int i = 0; i < len_res; i++) {
		float *new_coeff = (float *)malloc(sizeof(float));
		if (!new_coeff) {
			free_poly(result);
			return 1;
		}
		*new_coeff = 0;
		if (polynomial_append(result, new_coeff)) {
			free(new_coeff);
			free_poly(result);
			return 1;
		}
	}

	float *coeff0 = (float *)polynomial_get(head1, 0);
	if (!coeff0) {
		free_poly(result);
		return 1;
	}
	float *res_coeff0 = (float *)polynomial_get(result, 0);
	if (!res_coeff0) {
		free_poly(result);
		return 1;
	}
	*res_coeff0 = *coeff0;

	polynom *pow_poly = NULL;
	float one = 1.0f;
	int error = multiplication_float(head2, &one, &pow_poly);
	if (error) {
		free_poly(result);
		return 1;
	}

	for (int i = 1; i < len1; i++) {
		float *coeff_i = (float *)polynomial_get(head1, i);
		if (!coeff_i) {
			free_poly(result);
			free_poly(pow_poly);
			return 1;
		}

		polynom *term = NULL;
		error = multiplication_float(pow_poly, coeff_i, &term);
		if (error) {
			free_poly(result);
			free_poly(pow_poly);
			return 1;
		}

		polynom *new_result = NULL;
		error = fold_polynoms_float(result, term, &new_result);
		if (error) {
			free_poly(result);
			free_poly(pow_poly);
			free_poly(term);
			return 1;
		}

		free_poly(result);
		free_poly(term);
		result = new_result;

		polynom *new_pow = NULL;
		error = multiply_polynoms_float(pow_poly, head2, &new_pow);
		if (error) {
			free_poly(result);
			free_poly(pow_poly);
			return 1;
		}

		free_poly(pow_poly);
		pow_poly = new_pow;
	}

	free_poly(pow_poly);
	*head_result = result;
	return 0;
}