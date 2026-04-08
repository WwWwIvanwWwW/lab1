#include "../include/polynomial.h"

int multiplication_float(polynom *head, void *multiplier);
int fold_polynoms_float(polynom *head1, polynom *head2, polynom **head_result);
int calculate_value_float(polynom *head, void *value, void *result);

Typeinfo typeinfo_float = {len_poly, multiplication_float, fold_polynoms_float,
						   calculate_value_float};

int multiplication_float(polynom *head, void *multiplier)
{
	if (!head)
		return 1;

	polynom *cur = head;
	int multi = *(int *)multiplier;
	while (cur) {
		*(float *)cur->coef = (*(float *)(cur->coef)) * multi;
		cur = cur->next;
	}
	return 0;
}

int fold_polynoms_float(polynom *head1, polynom *head2, polynom **head_result)
{
	int len1 = len_poly(head1);
	int len2 = len_poly(head2);
	int difference_len, max_len, coef;
	polynom *curr1, *curr2, *max_poly, *min_poly;
	*head_result = NULL;

	if (len1 < len2) {
		max_poly = head2;
		min_poly = head1;
		max_len = len2;
		difference_len = len2 - len1;
	} else {
		max_poly = head1;
		min_poly = head2;
		max_len = len1;
		difference_len = len1 - len2;
	}
	for (int i = 0; i < difference_len; i++) {
		curr1 = max_poly;
		for (int j = 1; j < max_len - i; j++)
			curr1 = curr1->next;
		polynom *new_node;

		if (new_node = malloc(sizeof(polynom))) {
			if (new_node->coef = malloc(sizeof(float))) {
				*(float *)new_node->coef = *(float *)curr1->coef;
				new_node->next = *head_result;
				*head_result = new_node;
			} else {
				puts("Ошибка выделения памяти для нового коэффициента.");
				free(new_node);
				return 1;
			}
		} else {
			puts("Ошибка выделения памяти для нового узла.");
			return 1;
		}
	}
	for (int i = 0; i < max_len - difference_len; i++) {
		curr1 = max_poly;
		curr2 = min_poly;
		for (int j = 1; j < max_len - difference_len - i; j++) {
			curr1 = curr1->next;
			curr2 = curr2->next;
		}
		polynom *new_node;

		if (new_node = malloc(sizeof(polynom))) {
			if (new_node->coef = malloc(sizeof(float))) {
				*(float *)new_node->coef =
					*(float *)curr1->coef + *(float *)curr2->coef;
				new_node->next = *head_result;
				*head_result = new_node;
			} else {
				puts("Ошибка выделения памяти для нового коэффициента.");
				free(new_node);
				return 1;
			}
		} else {
			puts("Ошибка выделения памяти для нового узла.");
			return 1;
		}
	}
	return 0;
}

int calculate_value_float(polynom *head, void *value, void *result)
{
	if (!head || !value || !result)
		return 1;

	polynom *curr = head;
	float result_curr = 0;
	float value_copy = 1.0;

	while (curr) {
		result_curr += (*(float *)curr->coef) * value_copy;
		value_copy *= *(float *)value;
		curr = curr->next;
	}
	*(float *)result = result_curr;
	return 0;
}