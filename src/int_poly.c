#include "../include/polynomial.h"

int multiplication_int(polynom *head, void *multiplier);
int fold_polynoms_int(polynom *head1, polynom *head2, polynom **head_result);
int calculate_value_int(polynom *head, void *value, void *result);
int multiply_polynoms_int(polynom *head1, polynom *head2,
						  polynom **head_result);
int composition_polynoms_int(polynom *head1, polynom *head2,
							 polynom **head_result);

Typeinfo typeinfo_int = {len_poly,
						 multiplication_int,
						 fold_polynoms_int,
						 calculate_value_int,
						 multiply_polynoms_int,
						 composition_polynoms_int};

int multiplication_int(polynom *head, void *multiplier)
{
	puts("Start");
	puts("Start1");
	if (!head)
		return 1;

	polynom *cur = head;
	int multi = *(int *)multiplier;
	while (cur) {
		*(int *)cur->coef = (*(int *)(cur->coef)) * multi;
		cur = cur->next;
	}
	return 0;
}

int fold_polynoms_int(polynom *head1, polynom *head2, polynom **head_result)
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
			if (new_node->coef = malloc(sizeof(int))) {
				*(int *)new_node->coef = *(int *)curr1->coef;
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
			if (new_node->coef = malloc(sizeof(int))) {
				*(int *)new_node->coef =
					*(int *)curr1->coef + *(int *)curr2->coef;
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
int calculate_value_int(polynom *head, void *value, void *result)
{
	if (!head || !value || !result)
		return 1;

	polynom *curr = head;
	int result_curr = 0;
	int value_copy = 1;

	while (curr) {
		result_curr += (*(int *)curr->coef) * value_copy;
		value_copy *= *(int *)value;
		curr = curr->next;
	}
	*(int *)result = result_curr;
	return 0;
}

int multiply_polynoms_int(polynom *head1, polynom *head2, polynom **head_result)
{
	if (!head1 || !head2 || !head_result)
		return 1;
	polynom *curr1 = head1, *curr2 = head2, *curr_result = NULL;
	int degree1 = 0, degree2 = 0, degree_res;

	degree1 = len_poly(curr1);
	degree2 = len_poly(curr2);
	degree_res = degree1 + degree2;
	*head_result = NULL;
	for (int i = 0; i < degree_res - 1; i++) {
		polynom *new_node = malloc(sizeof(polynom));
		if (!new_node)
			return 1;

		new_node->coef = malloc(sizeof(int));
		if (!new_node->coef) {
			free(new_node);
			return 1;
		}

		*(int *)new_node->coef = 0;
		new_node->next = *head_result;
		new_node->type = &typeinfo_int;
		*head_result = new_node;
	}

	for (int i = 0; i < degree1; i++) {
		curr2 = head2;
		for (int j = 0; j < degree2; j++) {
			polynom *res_node = *head_result;
			int target_index = i + j;
			for (int k = 0; k < target_index; k++) {
				res_node = res_node->next;
			}
			*(int *)res_node->coef +=
				(*(int *)curr1->coef) * (*(int *)curr2->coef);
			curr2 = curr2->next;
		}
		curr1 = curr1->next;
		// curr_result = *head_result;
	}
	return 0;
}