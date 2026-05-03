// int_poly.c
#include "../include/polynomial.h"

int multiplication_int(polynom *head, void *multiplier, polynom **head_res);
int fold_polynoms_int(polynom *head1, polynom *head2, polynom **head_result);
int calculate_value_int(polynom *head, void *value, void *result);
int multiply_polynoms_int(polynom *head1, polynom *head2,
						  polynom **head_result);
int composition_polynoms_int(polynom *head1, polynom *head2,
							 polynom **head_result);

const Typeinfo *get_typeinfo_int(void)
{
	static const Typeinfo typeinfo_int = {
		.len_poly = len_poly,
		.multiplication = multiplication_int,
		.fold_polynoms = fold_polynoms_int,
		.calculate_value = calculate_value_int,
		.multiply_polynoms = multiply_polynoms_int,
		.composition_polynoms = composition_polynoms_int};
	return &typeinfo_int;
}

int multiplication_int(polynom *head, void *multiplier, polynom **head_res)
{
	if (!head || !head_res)
		return 1;

	*head_res = NULL;
	polynom *new_node, *head_copy = head;
	int multi = *(int *)multiplier;
	int n = len_poly(head_copy) - 1;
	for (int i = n; i >= 0; i--) {
		head_copy = head;
		for (int j = 0; j < i; j++)
			head_copy = head_copy->next;

		if ((new_node = malloc(sizeof(polynom))) &&
			(new_node->coef = malloc(sizeof(int)))) {
			*(int *)new_node->coef = (*(int *)head_copy->coef) * multi;
			new_node->next = *head_res;
			new_node->type = (Typeinfo *)get_typeinfo_int();
			*head_res = new_node;
		} else {
			free_poly(*head_res);
			return 1;
		}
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
		if ((new_node = malloc(sizeof(polynom))) &&
			(new_node->coef = malloc(sizeof(int)))) {
			*(int *)new_node->coef = *(int *)curr1->coef;
			new_node->next = *head_result;
			new_node->type = (Typeinfo *)get_typeinfo_int();
			*head_result = new_node;
		} else {
			puts("Ошибка выделения памяти для нового коэффициента.");
			if (new_node)
				free(new_node);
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
		if ((new_node = malloc(sizeof(polynom))) &&
			(new_node->coef = malloc(sizeof(int)))) {
			*(int *)new_node->coef = *(int *)curr1->coef + *(int *)curr2->coef;
			new_node->next = *head_result;
			new_node->type = (Typeinfo *)get_typeinfo_int();
			*head_result = new_node;
		} else {
			puts("Ошибка выделения памяти для нового коэффициента.");
			if (new_node)
				free(new_node);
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
	polynom *curr1 = head1, *curr2 = head2;
	int degree1 = len_poly(curr1);
	int degree2 = len_poly(curr2);
	int degree_res = degree1 + degree2;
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
		new_node->type = (Typeinfo *)get_typeinfo_int();
		*head_result = new_node;
	}

	for (int i = 0; i < degree1; i++) {
		curr2 = head2;
		for (int j = 0; j < degree2; j++) {
			polynom *res_node = *head_result;
			int target_index = i + j;
			for (int k = 0; k < target_index; k++)
				res_node = res_node->next;
			*(int *)res_node->coef +=
				(*(int *)curr1->coef) * (*(int *)curr2->coef);
			curr2 = curr2->next;
		}
		curr1 = curr1->next;
	}
	return 0;
}

int composition_polynoms_int(polynom *head1, polynom *head2,
							 polynom **head_result)
{
	if (!head1 || !head2 || !head_result)
		return 1;

	polynom *curr_res = NULL, *curr_help = NULL, *curr_help_another = NULL;
	polynom *curr1 = head1, *curr2 = head2, *curr2_to_degree_i = NULL;

	polynom *new_node = malloc(sizeof(polynom));
	if (!new_node)
		return 1;
	new_node->coef = malloc(sizeof(int));
	if (!new_node->coef) {
		free(new_node);
		return 1;
	}
	*(int *)new_node->coef = *(int *)curr1->coef;
	new_node->next = NULL;
	new_node->type = (Typeinfo *)get_typeinfo_int();
	curr_res = new_node;

	new_node = malloc(sizeof(polynom));
	if (!new_node)
		return 1;
	new_node->coef = malloc(sizeof(int));
	if (!new_node->coef) {
		free(new_node);
		return 1;
	}
	*(int *)new_node->coef = 1;
	new_node->next = NULL;
	new_node->type = (Typeinfo *)get_typeinfo_int();
	curr2_to_degree_i = new_node;

	curr1 = curr1->next;
	while (curr1) {
		curr_help = NULL;
		int error = curr2_to_degree_i->type->multiply_polynoms(
			curr2_to_degree_i, curr2, &curr_help);
		if (error || !curr_help) {
			free_poly(curr_res);
			free_poly(curr2_to_degree_i);
			return 1;
		}
		free_poly(curr2_to_degree_i);
		curr2_to_degree_i = curr_help;

		curr_help = NULL;
		error = curr2_to_degree_i->type->multiplication(
			curr2_to_degree_i, curr1->coef, &curr_help);
		if (error || !curr_help) {
			free_poly(curr_res);
			free_poly(curr2_to_degree_i);
			return 1;
		}

		curr_help_another = NULL;
		error = curr_help->type->fold_polynoms(curr_help, curr_res,
											   &curr_help_another);
		if (error || !curr_help_another) {
			free_poly(curr_res);
			free_poly(curr2_to_degree_i);
			free_poly(curr_help);
			return 1;
		}
		free_poly(curr_res);
		free_poly(curr_help);
		curr_res = curr_help_another;
		curr1 = curr1->next;
	}
	*head_result = curr_res;
	free_poly(curr2_to_degree_i);
	return 0;
}