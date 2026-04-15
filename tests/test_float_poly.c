#include "../include/polynomial.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#pragma region colors
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN "\033[36m"
#define RESET "\033[0m"
#pragma endregion

#define SIZEBUFFERPOLYNOM 256
#define SIZEBUFFERRESULT 32
#define FLOAT_EPSILON 1e-5f

extern int tests_passed;
extern int tests_failed;
extern int total_tests;

polynom *create_polynom_float(float *coefs, int degree)
{
	polynom *head = NULL;
	polynom *last = NULL;

	for (int i = 0; i <= degree; i++) {
		polynom *new_node = malloc(sizeof(polynom));
		if (!new_node)
			return NULL;

		new_node->coef = malloc(sizeof(float));
		if (!new_node->coef) {
			free(new_node);
			return NULL;
		}

		*(float *)new_node->coef = coefs[i];
		new_node->next = NULL;
		new_node->type = &typeinfo_float;

		if (head == NULL) {
			head = new_node;
			last = new_node;
		} else {
			last->next = new_node;
			last = new_node;
		}
	}
	return head;
}

int compare_polynoms_float(polynom *p1, polynom *p2)
{
	if (!p1 && !p2)
		return 1;
	if (!p1 || !p2)
		return 0;

	int len1 = len_poly(p1);
	int len2 = len_poly(p2);

	if (len1 != len2)
		return 0;

	polynom *cur1 = p1;
	polynom *cur2 = p2;

	while (cur1 && cur2) {
		if (fabsf(*(float *)cur1->coef - *(float *)cur2->coef) > FLOAT_EPSILON)
			return 0;
		cur1 = cur1->next;
		cur2 = cur2->next;
	}

	return 1;
}

void print_polynom_for_test_float(polynom *head, char *buffer,
								  size_t buffer_size)
{
	if (!head) {
		snprintf(buffer, buffer_size, "NULL");
		return;
	}

	polynom *cur = head;
	int degree = len_poly(head) - 1;
	int pos = 0;

	pos += snprintf(buffer + pos, buffer_size - pos, "[");
	for (int i = 0; i <= degree; i++) {
		polynom *temp = head;
		for (int j = 0; j < i; j++) {
			temp = temp->next;
		}
		pos += snprintf(buffer + pos, buffer_size - pos, "%.3f",
						*(float *)temp->coef);
		if (i < degree)
			pos += snprintf(buffer + pos, buffer_size - pos, ", ");
	}
	snprintf(buffer + pos, buffer_size - pos, "]");
}

void print_test_result(const char *test_name, int passed,
					   const char *input_desc, const char *expected,
					   const char *actual)
{
	total_tests++;
	if (passed) {
		tests_passed++;
		// printf("%s: " GREEN "УСПЕШНО\n" RESET, test_name);
	} else {
		tests_failed++;
		printf("%s: " RED "ОШИБКА\n" RESET, test_name);
		printf("  Входные данные: %s\n" RESET, input_desc);
		printf("  Ожидалось: %s\n" RESET, expected);
		printf("  Получено: %s\n" RESET, actual);
	}
}

void test_len_poly_float()
{
	printf(MAGENTA "\n=== Тестирование len_poly ===\n" RESET);

	int result = len_poly(NULL);
	print_test_result("len_poly(NULL)", result == -1, "NULL", "-1",
					  result == -1 ? "-1" : "другое значение");

	float coefs1[] = {5.5f};
	polynom *p1 = create_polynom_float(coefs1, 0);
	result = len_poly(p1);
	char expected[SIZEBUFFERRESULT], actual[SIZEBUFFERRESULT];
	sprintf(expected, "%d", 1);
	sprintf(actual, "%d", result);
	print_test_result("len_poly(полином степени 0)", result == 1,
					  "полином [5.500]", expected, actual);
	free_poly(p1);

	float coefs2[] = {1.1f, 2.2f, 3.3f, 4.4f};
	polynom *p2 = create_polynom_float(coefs2, 3);
	result = len_poly(p2);
	sprintf(expected, "%d", 4);
	sprintf(actual, "%d", result);
	print_test_result("len_poly(полином степени 3)", result == 4,
					  "полином [1.100, 2.200, 3.300, 4.400]", expected, actual);
	free_poly(p2);
}

void test_multiplication_float()
{
	printf(MAGENTA "\n=== Тестирование multiplication_float ===\n" RESET);

	float coefs1[] = {1.0f, 2.0f, 3.0f};
	polynom *p1 = create_polynom_float(coefs1, 2);
	polynom *result = NULL;
	float multiplier = 2.0f;
	int error = p1->type->multiplication(p1, &multiplier, &result);

	float expected_coefs[] = {2.0f, 4.0f, 6.0f};
	polynom *expected = create_polynom_float(expected_coefs, 2);

	char input_desc[SIZEBUFFERPOLYNOM];
	sprintf(input_desc, "полином [1.000, 2.000, 3.000], множитель %.3f",
			multiplier);

	char expected_str[SIZEBUFFERPOLYNOM], actual_str[SIZEBUFFERPOLYNOM];
	print_polynom_for_test_float(expected, expected_str, sizeof(expected_str));

	if (result) {
		print_polynom_for_test_float(result, actual_str, sizeof(actual_str));
	} else {
		strcpy(actual_str, "NULL");
	}

	print_test_result("multiplication_float (умножение на 2.0)",
					  !error && compare_polynoms_float(result, expected),
					  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(expected);
	free_poly(result);

	float coefs2[] = {5.5f, -3.3f, 2.2f};
	polynom *p2 = create_polynom_float(coefs2, 2);
	result = NULL;
	multiplier = 0.0f;
	error = p2->type->multiplication(p2, &multiplier, &result);

	float expected_coefs2[] = {0.0f, 0.0f, 0.0f};
	expected = create_polynom_float(expected_coefs2, 2);

	sprintf(input_desc, "полином [5.500, -3.300, 2.200], множитель 0.000");
	print_polynom_for_test_float(expected, expected_str, sizeof(expected_str));
	print_polynom_for_test_float(result, actual_str, sizeof(actual_str));

	print_test_result("multiplication_float (умножение на 0.0)",
					  !error && compare_polynoms_float(result, expected),
					  input_desc, expected_str, actual_str);

	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	float coefs3[] = {1.5f, -2.5f, 3.5f, -4.5f};
	polynom *p3 = create_polynom_float(coefs3, 3);
	result = NULL;
	multiplier = -1.0f;
	error = p3->type->multiplication(p3, &multiplier, &result);

	float expected_coefs3[] = {-1.5f, 2.5f, -3.5f, 4.5f};
	expected = create_polynom_float(expected_coefs3, 3);

	sprintf(input_desc,
			"полином [1.500, -2.500, 3.500, -4.500], множитель -1.000");
	print_polynom_for_test_float(expected, expected_str, sizeof(expected_str));
	print_polynom_for_test_float(result, actual_str, sizeof(actual_str));

	print_test_result("multiplication_float (умножение на -1.0)",
					  !error && compare_polynoms_float(result, expected),
					  input_desc, expected_str, actual_str);

	free_poly(p3);
	free_poly(expected);
	free_poly(result);
}

void test_fold_polynoms_float()
{
	printf(MAGENTA "\n=== Тестирование fold_polynoms_float ===\n" RESET);

	float coefs1[] = {1.1f, 2.2f, 3.3f};
	float coefs2[] = {4.4f, 5.5f, 6.6f};
	polynom *p1 = create_polynom_float(coefs1, 2);
	polynom *p2 = create_polynom_float(coefs2, 2);
	polynom *result = NULL;

	int error = p1->type->fold_polynoms(p1, p2, &result);

	float expected_coefs[] = {5.5f, 7.7f, 9.9f};
	polynom *expected = create_polynom_float(expected_coefs, 2);

	char input_desc[SIZEBUFFERPOLYNOM];
	sprintf(input_desc,
			"полином1 [1.100, 2.200, 3.300], полином2 [4.400, 5.500, 6.600]");

	char expected_str[SIZEBUFFERPOLYNOM], actual_str[SIZEBUFFERPOLYNOM];
	print_polynom_for_test_float(expected, expected_str, sizeof(expected_str));
	print_polynom_for_test_float(result, actual_str, sizeof(actual_str));

	print_test_result("fold_polynoms_float (одинаковая степень)",
					  !error && compare_polynoms_float(result, expected),
					  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	float coefs3[] = {1.5f, 2.5f};
	float coefs4[] = {3.5f, 4.5f, 5.5f, 6.5f};
	p1 = create_polynom_float(coefs3, 1);
	p2 = create_polynom_float(coefs4, 3);
	result = NULL;

	error = p1->type->fold_polynoms(p1, p2, &result);

	float expected_coefs2[] = {5.0f, 7.0f, 5.5f, 6.5f};
	expected = create_polynom_float(expected_coefs2, 3);

	sprintf(input_desc,
			"полином1 [1.500, 2.500], полином2 [3.500, 4.500, 5.500, 6.500]");
	print_polynom_for_test_float(expected, expected_str, sizeof(expected_str));
	print_polynom_for_test_float(result, actual_str, sizeof(actual_str));

	print_test_result("fold_polynoms_float (разная степень)",
					  !error && compare_polynoms_float(result, expected),
					  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	float coefs5[] = {1.0f, -2.0f, 3.0f};
	float coefs6[] = {-1.0f, 2.0f, -3.0f};
	p1 = create_polynom_float(coefs5, 2);
	p2 = create_polynom_float(coefs6, 2);
	result = NULL;

	error = p1->type->fold_polynoms(p1, p2, &result);

	float expected_coefs3[] = {0.0f, 0.0f, 0.0f};
	expected = create_polynom_float(expected_coefs3, 2);

	sprintf(
		input_desc,
		"полином1 [1.000, -2.000, 3.000], полином2 [-1.000, 2.000, -3.000]");
	print_polynom_for_test_float(expected, expected_str, sizeof(expected_str));
	print_polynom_for_test_float(result, actual_str, sizeof(actual_str));

	print_test_result("fold_polynoms_float (отрицательные коэффициенты)",
					  !error && compare_polynoms_float(result, expected),
					  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);
}

void test_calculate_value_float()
{
	printf(MAGENTA "\n=== Тестирование calculate_value_float ===\n" RESET);

	float coefs1[] = {1.0f, 2.0f, 3.0f};
	polynom *p1 = create_polynom_float(coefs1, 2);
	float x = 2.0f;
	float result;
	int error = p1->type->calculate_value(p1, &x, &result);

	float expected = 1.0f + 2.0f * 2.0f + 3.0f * 4.0f;

	char input_desc[SIZEBUFFERPOLYNOM];
	sprintf(input_desc, "полином [1.000, 2.000, 3.000], x = %.3f", x);

	char expected_str[SIZEBUFFERRESULT], actual_str[SIZEBUFFERRESULT];
	sprintf(expected_str, "%.3f", expected);
	sprintf(actual_str, "%.3f", result);

	print_test_result("calculate_value_float (x = 2.0)",
					  !error && fabsf(result - expected) < FLOAT_EPSILON,
					  input_desc, expected_str, actual_str);

	free_poly(p1);

	float coefs2[] = {5.5f};
	p1 = create_polynom_float(coefs2, 0);
	x = 10.0f;
	error = p1->type->calculate_value(p1, &x, &result);
	expected = 5.5f;

	sprintf(input_desc, "полином [5.500], x = %.3f", x);
	sprintf(expected_str, "%.3f", expected);
	sprintf(actual_str, "%.3f", result);

	print_test_result("calculate_value_float (константа)",
					  !error && fabsf(result - expected) < FLOAT_EPSILON,
					  input_desc, expected_str, actual_str);

	free_poly(p1);

	float coefs3[] = {-1.5f, 2.5f, -3.5f};
	p1 = create_polynom_float(coefs3, 2);
	x = -1.0f;
	error = p1->type->calculate_value(p1, &x, &result);
	expected = -1.5f + 2.5f * (-1.0f) - 3.5f * 1.0f;

	sprintf(input_desc, "полином [-1.500, 2.500, -3.500], x = %.3f", x);
	sprintf(expected_str, "%.3f", expected);
	sprintf(actual_str, "%.3f", result);

	print_test_result("calculate_value_float (x = -1.0)",
					  !error && fabsf(result - expected) < FLOAT_EPSILON,
					  input_desc, expected_str, actual_str);

	free_poly(p1);
}

void test_multiply_polynoms_float()
{
	printf(MAGENTA "\n=== Тестирование multiply_polynoms_float ===\n" RESET);

	float coefs1[] = {1.0f, 1.0f};
	float coefs2[] = {1.0f, 1.0f};
	polynom *p1 = create_polynom_float(coefs1, 1);
	polynom *p2 = create_polynom_float(coefs2, 1);
	polynom *result = NULL;

	int error = p1->type->multiply_polynoms(p1, p2, &result);

	float expected_coefs[] = {1.0f, 2.0f, 1.0f};
	polynom *expected = create_polynom_float(expected_coefs, 2);

	char input_desc[SIZEBUFFERPOLYNOM];
	sprintf(input_desc, "полином1 [1.000, 1.000], полином2 [1.000, 1.000]");

	char expected_str[SIZEBUFFERPOLYNOM], actual_str[SIZEBUFFERPOLYNOM];
	print_polynom_for_test_float(expected, expected_str, sizeof(expected_str));
	print_polynom_for_test_float(result, actual_str, sizeof(actual_str));

	print_test_result("multiply_polynoms_float (1+x)*(1+x)",
					  !error && compare_polynoms_float(result, expected),
					  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	float coefs3[] = {1.5f, 2.5f};
	float coefs4[] = {3.5f, 4.5f};
	p1 = create_polynom_float(coefs3, 1);
	p2 = create_polynom_float(coefs4, 1);
	result = NULL;

	error = p1->type->multiply_polynoms(p1, p2, &result);

	float expected_coefs2[] = {5.25f, 15.5f, 11.25f};
	expected = create_polynom_float(expected_coefs2, 2);

	sprintf(input_desc, "полином1 [1.500, 2.500], полином2 [3.500, 4.500]");
	print_polynom_for_test_float(expected, expected_str, sizeof(expected_str));
	print_polynom_for_test_float(result, actual_str, sizeof(actual_str));

	print_test_result("multiply_polynoms_float (1.5+2.5x)*(3.5+4.5x)",
					  !error && compare_polynoms_float(result, expected),
					  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	float coefs5[] = {5.0f};
	float coefs6[] = {1.0f, 2.0f, 3.0f};
	p1 = create_polynom_float(coefs5, 0);
	p2 = create_polynom_float(coefs6, 2);
	result = NULL;

	error = p1->type->multiply_polynoms(p1, p2, &result);

	float expected_coefs3[] = {5.0f, 10.0f, 15.0f};
	expected = create_polynom_float(expected_coefs3, 2);

	sprintf(input_desc, "полином1 [5.000], полином2 [1.000, 2.000, 3.000]");
	print_polynom_for_test_float(expected, expected_str, sizeof(expected_str));
	print_polynom_for_test_float(result, actual_str, sizeof(actual_str));

	print_test_result("multiply_polynoms_float (константа * полином)",
					  !error && compare_polynoms_float(result, expected),
					  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);
}

void test_composition_polynoms_float()
{
	printf(MAGENTA "\n=== Тестирование composition_polynoms_float ===\n" RESET);

	float coefs1[] = {1.0f, 1.0f};
	float coefs2[] = {0.0f, 1.0f};
	polynom *p1 = create_polynom_float(coefs1, 1);
	polynom *p2 = create_polynom_float(coefs2, 1);
	polynom *result = NULL;

	int error = p1->type->composition_polynoms(p1, p2, &result);

	float expected_coefs[] = {1.0f, 1.0f};
	polynom *expected = create_polynom_float(expected_coefs, 1);

	char input_desc[SIZEBUFFERPOLYNOM];
	sprintf(input_desc, "P=[1.000, 1.000], Q=[0.000, 1.000]");

	char expected_str[SIZEBUFFERPOLYNOM], actual_str[SIZEBUFFERPOLYNOM];
	print_polynom_for_test_float(expected, expected_str, sizeof(expected_str));
	print_polynom_for_test_float(result, actual_str, sizeof(actual_str));

	print_test_result("composition_polynoms_float P(x)=1+x, Q(x)=x",
					  !error && compare_polynoms_float(result, expected),
					  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	float coefs3[] = {0.0f, 0.0f, 1.0f};
	float coefs4[] = {1.0f, 1.0f};
	p1 = create_polynom_float(coefs3, 2);
	p2 = create_polynom_float(coefs4, 1);
	result = NULL;

	error = p1->type->composition_polynoms(p1, p2, &result);

	float expected_coefs2[] = {1.0f, 2.0f, 1.0f};
	expected = create_polynom_float(expected_coefs2, 2);

	sprintf(input_desc, "P=[0.000, 0.000, 1.000], Q=[1.000, 1.000]");
	print_polynom_for_test_float(expected, expected_str, sizeof(expected_str));
	print_polynom_for_test_float(result, actual_str, sizeof(actual_str));

	print_test_result("composition_polynoms_float P(x)=x^2, Q(x)=1+x",
					  !error && compare_polynoms_float(result, expected),
					  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	float coefs5[] = {1.0f, 2.0f, 1.0f};
	float coefs6[] = {2.0f};
	p1 = create_polynom_float(coefs5, 2);
	p2 = create_polynom_float(coefs6, 0);
	result = NULL;

	error = p1->type->composition_polynoms(p1, p2, &result);

	float expected_coefs3[] = {9.0f};
	expected = create_polynom_float(expected_coefs3, 0);

	sprintf(input_desc, "P=[1.000, 2.000, 1.000], Q=[2.000]");
	print_polynom_for_test_float(expected, expected_str, sizeof(expected_str));
	print_polynom_for_test_float(result, actual_str, sizeof(actual_str));

	print_test_result("composition_polynoms_float P(x)=1+2x+x^2, Q(x)=2",
					  !error && compare_polynoms_float(result, expected),
					  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);
}

void run_float_tests(void)
{
	printf(MAGENTA "\n=== ТЕСТИРОВАНИЕ float_poly ===\n" RESET);

	test_len_poly_float();
	test_multiplication_float();
	test_fold_polynoms_float();
	test_calculate_value_float();
	test_multiply_polynoms_float();
	test_composition_polynoms_float();
}
