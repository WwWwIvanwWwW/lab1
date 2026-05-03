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

void float_array_to_str(float *arr, int degree, char *out, size_t out_size)
{
	out[0] = '\0';
	strncat(out, "[", out_size - strlen(out) - 1);
	for (int i = 0; i <= degree; i++) {
		char num[32];
		snprintf(num, sizeof(num), "%.3f", arr[i]);
		strncat(out, num, out_size - strlen(out) - 1);
		if (i < degree)
			strncat(out, ", ", out_size - strlen(out) - 1);
	}
	strncat(out, "]", out_size - strlen(out) - 1);
}

void polynom_float_to_str(polynom *p, char *out, size_t out_size)
{
	if (!p) {
		strncpy(out, "NULL", out_size);
		return;
	}
	out[0] = '\0';
	strncat(out, "[", out_size - strlen(out) - 1);
	int degree = len_poly(p) - 1;
	for (int i = 0; i <= degree; i++) {
		polynom *t = p;
		for (int j = 0; j < i; j++)
			t = t->next;
		char num[32];
		snprintf(num, sizeof(num), "%.3f", *(float *)t->coef);
		strncat(out, num, out_size - strlen(out) - 1);
		if (i < degree)
			strncat(out, ", ", out_size - strlen(out) - 1);
	}
	strncat(out, "]", out_size - strlen(out) - 1);
}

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
		new_node->type = (Typeinfo *)get_typeinfo_float();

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

void print_test_result_float(const char *test_name, int passed,
							 const char *input_desc, const char *expected,
							 const char *actual)
{
	total_tests++;
	if (passed) {
		tests_passed++;
	} else {
		tests_failed++;
		printf("%s: " RED "ОШИБКА\n" RESET, test_name);
		printf("  Входные данные: %s\n" RESET, input_desc);
		printf("  Ожидалось: %s\n" RESET, expected);
		printf("  Получено: %s\n\n" RESET, actual);
	}
}

void test_len_poly_float()
{
	// printf(MAGENTA "\n=== Тестирование len_poly ===\n" RESET);

	int result = len_poly(NULL);
	print_test_result_float("len_poly(NULL)", result == -1, "NULL", "-1",
							result == -1 ? "-1" : "другое значение");

	float coefs1[] = {5.5f};
	polynom *p1 = create_polynom_float(coefs1, 0);
	result = len_poly(p1);
	char expected[SIZEBUFFERRESULT], actual[SIZEBUFFERRESULT];
	snprintf(expected, sizeof(expected), "%d", 1);
	snprintf(actual, sizeof(actual), "%d", result);
	char poly_str[SIZEBUFFERPOLYNOM];
	float_array_to_str(coefs1, 0, poly_str, sizeof(poly_str));
	char input_desc[SIZEBUFFERPOLYNOM];
	snprintf(input_desc, sizeof(input_desc), "полином %s", poly_str);
	print_test_result_float("len_poly(полином степени 0)", result == 1,
							input_desc, expected, actual);
	free_poly(p1);

	float coefs2[] = {1.1f, 2.2f, 3.3f, 4.4f};
	polynom *p2 = create_polynom_float(coefs2, 3);
	result = len_poly(p2);
	snprintf(expected, sizeof(expected), "%d", 4);
	snprintf(actual, sizeof(actual), "%d", result);
	float_array_to_str(coefs2, 3, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s", poly_str);
	print_test_result_float("len_poly(полином степени 3)", result == 4,
							input_desc, expected, actual);
	free_poly(p2);
}

void test_multiplication_float()
{
	printf(MAGENTA "\n=== Тестирование multiplication_float ===\n" RESET);

	float coefs1[] = {1.0f, 2.0f, 3.0f};
	int degree1 = 2;
	polynom *p1 = create_polynom_float(coefs1, degree1);
	polynom *result = NULL;
	float multiplier = 2.0f;
	int error = p1->type->multiplication(p1, &multiplier, &result);

	float expected_coefs1[] = {2.0f, 4.0f, 6.0f};
	polynom *expected = create_polynom_float(expected_coefs1, degree1);

	char input_desc[SIZEBUFFERPOLYNOM];
	char poly_str[SIZEBUFFERPOLYNOM];
	float_array_to_str(coefs1, degree1, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, множитель %.3f",
			 poly_str, multiplier);

	char expected_str[SIZEBUFFERPOLYNOM];
	float_array_to_str(expected_coefs1, degree1, expected_str,
					   sizeof(expected_str));

	char actual_str[SIZEBUFFERPOLYNOM];
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float("multiplication_float (умножение на 2.0)",
							!error && compare_polynoms_float(result, expected),
							input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(expected);
	free_poly(result);

	float coefs2[] = {5.5f, -3.3f, 2.2f};
	int degree2 = 2;
	polynom *p2 = create_polynom_float(coefs2, degree2);
	result = NULL;
	multiplier = 0.0f;
	error = p2->type->multiplication(p2, &multiplier, &result);

	float expected_coefs2[] = {0.0f, 0.0f, 0.0f};
	expected = create_polynom_float(expected_coefs2, degree2);

	float_array_to_str(coefs2, degree2, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, множитель %.3f",
			 poly_str, multiplier);
	float_array_to_str(expected_coefs2, degree2, expected_str,
					   sizeof(expected_str));
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float("multiplication_float (умножение на 0.0)",
							!error && compare_polynoms_float(result, expected),
							input_desc, expected_str, actual_str);

	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	float coefs3[] = {1.5f, -2.5f, 3.5f, -4.5f};
	int degree3 = 3;
	polynom *p3 = create_polynom_float(coefs3, degree3);
	result = NULL;
	multiplier = -1.0f;
	error = p3->type->multiplication(p3, &multiplier, &result);

	float expected_coefs3[] = {-1.5f, 2.5f, -3.5f, 4.5f};
	expected = create_polynom_float(expected_coefs3, degree3);

	float_array_to_str(coefs3, degree3, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, множитель %.3f",
			 poly_str, multiplier);
	float_array_to_str(expected_coefs3, degree3, expected_str,
					   sizeof(expected_str));
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float("multiplication_float (умножение на -1.0)",
							!error && compare_polynoms_float(result, expected),
							input_desc, expected_str, actual_str);

	free_poly(p3);
	free_poly(expected);
	free_poly(result);

	float coefs4[] = {2.0f, -3.0f, 1.0f, 0.0f};
	int degree4 = 3;
	polynom *p4 = create_polynom_float(coefs4, degree4);
	result = NULL;
	multiplier = 1.0f;
	error = p4->type->multiplication(p4, &multiplier, &result);

	float expected_coefs4[] = {2.0f, -3.0f, 1.0f, 0.0f};
	expected = create_polynom_float(expected_coefs4, degree4);

	float_array_to_str(coefs4, degree4, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, множитель %.3f",
			 poly_str, multiplier);
	float_array_to_str(expected_coefs4, degree4, expected_str,
					   sizeof(expected_str));
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float("multiplication_float (умножение на 1.0)",
							!error && compare_polynoms_float(result, expected),
							input_desc, expected_str, actual_str);

	free_poly(p4);
	free_poly(expected);
	free_poly(result);

	float coefs5[] = {0.0f, 0.0f, 0.0f};
	int degree5 = 2;
	polynom *p5 = create_polynom_float(coefs5, degree5);
	result = NULL;
	multiplier = 5.5f;
	error = p5->type->multiplication(p5, &multiplier, &result);

	float expected_coefs5[] = {0.0f, 0.0f, 0.0f};
	expected = create_polynom_float(expected_coefs5, degree5);

	float_array_to_str(coefs5, degree5, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, множитель %.3f",
			 poly_str, multiplier);
	float_array_to_str(expected_coefs5, degree5, expected_str,
					   sizeof(expected_str));
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float("multiplication_float (нулевой полином * 5.5)",
							!error && compare_polynoms_float(result, expected),
							input_desc, expected_str, actual_str);

	free_poly(p5);
	free_poly(expected);
	free_poly(result);

	float coefs6[] = {3.0f};
	int degree6 = 0;
	polynom *p6 = create_polynom_float(coefs6, degree6);
	result = NULL;
	multiplier = 4.0f;
	error = p6->type->multiplication(p6, &multiplier, &result);

	float expected_coefs6[] = {12.0f};
	expected = create_polynom_float(expected_coefs6, degree6);

	float_array_to_str(coefs6, degree6, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, множитель %.3f",
			 poly_str, multiplier);
	float_array_to_str(expected_coefs6, degree6, expected_str,
					   sizeof(expected_str));
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float("multiplication_float (константа 3.0 * 4.0)",
							!error && compare_polynoms_float(result, expected),
							input_desc, expected_str, actual_str);

	free_poly(p6);
	free_poly(expected);
	free_poly(result);

	float coefs7[] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f,
					  6.0f, 7.0f, 8.0f, 9.0f, 10.0f};
	int degree7 = 9;
	polynom *p7 = create_polynom_float(coefs7, degree7);
	result = NULL;
	multiplier = 0.5f;
	error = p7->type->multiplication(p7, &multiplier, &result);

	float expected_coefs7[] = {0.5f, 1.0f, 1.5f, 2.0f, 2.5f,
							   3.0f, 3.5f, 4.0f, 4.5f, 5.0f};
	expected = create_polynom_float(expected_coefs7, degree7);

	float_array_to_str(coefs7, degree7, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, множитель %.3f",
			 poly_str, multiplier);
	float_array_to_str(expected_coefs7, degree7, expected_str,
					   sizeof(expected_str));
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float("multiplication_float (длинный полином * 0.5)",
							!error && compare_polynoms_float(result, expected),
							input_desc, expected_str, actual_str);

	free_poly(p7);
	free_poly(expected);
	free_poly(result);

	float coefs8[] = {-1.0f, 2.0f, -3.0f};
	int degree8 = 2;
	polynom *p8 = create_polynom_float(coefs8, degree8);
	result = NULL;
	multiplier = -2.5f;
	error = p8->type->multiplication(p8, &multiplier, &result);

	float expected_coefs8[] = {2.5f, -5.0f, 7.5f};
	expected = create_polynom_float(expected_coefs8, degree8);

	float_array_to_str(coefs8, degree8, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, множитель %.3f",
			 poly_str, multiplier);
	float_array_to_str(expected_coefs8, degree8, expected_str,
					   sizeof(expected_str));
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float(
		"multiplication_float (отрицательный множитель -2.5)",
		!error && compare_polynoms_float(result, expected), input_desc,
		expected_str, actual_str);

	free_poly(p8);
	free_poly(expected);
	free_poly(result);

	float coefs9[] = {1.0f, 0.0f, 2.0f, 0.0f, 3.0f};
	int degree9 = 4;
	polynom *p9 = create_polynom_float(coefs9, degree9);
	result = NULL;
	multiplier = 3.0f;
	error = p9->type->multiplication(p9, &multiplier, &result);

	float expected_coefs9[] = {3.0f, 0.0f, 6.0f, 0.0f, 9.0f};
	expected = create_polynom_float(expected_coefs9, degree9);

	float_array_to_str(coefs9, degree9, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, множитель %.3f",
			 poly_str, multiplier);
	float_array_to_str(expected_coefs9, degree9, expected_str,
					   sizeof(expected_str));
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float("multiplication_float (разреженный полином * 3.0)",
							!error && compare_polynoms_float(result, expected),
							input_desc, expected_str, actual_str);

	free_poly(p9);
	free_poly(expected);
	free_poly(result);

	float coefs10[] = {0.0f, 0.0f, 1.0f};
	int degree10 = 2;
	polynom *p10 = create_polynom_float(coefs10, degree10);
	result = NULL;
	multiplier = 0.0f;
	error = p10->type->multiplication(p10, &multiplier, &result);

	float expected_coefs10[] = {0.0f, 0.0f, 0.0f};
	expected = create_polynom_float(expected_coefs10, degree10);

	float_array_to_str(coefs10, degree10, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, множитель %.3f",
			 poly_str, multiplier);
	float_array_to_str(expected_coefs10, degree10, expected_str,
					   sizeof(expected_str));
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float("multiplication_float (x^2 * 0.0)",
							!error && compare_polynoms_float(result, expected),
							input_desc, expected_str, actual_str);

	free_poly(p10);
	free_poly(expected);
	free_poly(result);
}

void test_fold_polynoms_float()
{
	printf(MAGENTA "\n=== Тестирование fold_polynoms_float ===\n" RESET);

	float coefs1[] = {1.1f, 2.2f, 3.3f};
	float coefs2[] = {4.4f, 5.5f, 6.6f};
	int degree1 = 2;
	polynom *p1 = create_polynom_float(coefs1, degree1);
	polynom *p2 = create_polynom_float(coefs2, degree1);
	polynom *result = NULL;

	int error = p1->type->fold_polynoms(p1, p2, &result);

	float expected_coefs[] = {5.5f, 7.7f, 9.9f};
	polynom *expected = create_polynom_float(expected_coefs, degree1);

	char input_desc[SIZEBUFFERPOLYNOM];
	char poly1_str[SIZEBUFFERPOLYNOM], poly2_str[SIZEBUFFERPOLYNOM];
	float_array_to_str(coefs1, degree1, poly1_str, sizeof(poly1_str));
	float_array_to_str(coefs2, degree1, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);

	char expected_str[SIZEBUFFERPOLYNOM];
	float_array_to_str(expected_coefs, degree1, expected_str,
					   sizeof(expected_str));

	char actual_str[SIZEBUFFERPOLYNOM];
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float("fold_polynoms_float (одинаковая степень)",
							!error && compare_polynoms_float(result, expected),
							input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	float coefs3[] = {1.5f, 2.5f};
	float coefs4[] = {3.5f, 4.5f, 5.5f, 6.5f};
	int degree3 = 1;
	int degree4 = 3;
	p1 = create_polynom_float(coefs3, degree3);
	p2 = create_polynom_float(coefs4, degree4);
	result = NULL;

	error = p1->type->fold_polynoms(p1, p2, &result);

	float expected_coefs2[] = {5.0f, 7.0f, 5.5f, 6.5f};
	expected = create_polynom_float(expected_coefs2, degree4);

	float_array_to_str(coefs3, degree3, poly1_str, sizeof(poly1_str));
	float_array_to_str(coefs4, degree4, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	float_array_to_str(expected_coefs2, degree4, expected_str,
					   sizeof(expected_str));
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float("fold_polynoms_float (разная степень 1)",
							!error && compare_polynoms_float(result, expected),
							input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	float coefs5[] = {1.0f, -2.0f, 3.0f};
	float coefs6[] = {-1.0f, 2.0f, -3.0f};
	int degree5 = 2;
	p1 = create_polynom_float(coefs5, degree5);
	p2 = create_polynom_float(coefs6, degree5);
	result = NULL;

	error = p1->type->fold_polynoms(p1, p2, &result);

	float expected_coefs3[] = {0.0f, 0.0f, 0.0f};
	expected = create_polynom_float(expected_coefs3, degree5);

	float_array_to_str(coefs5, degree5, poly1_str, sizeof(poly1_str));
	float_array_to_str(coefs6, degree5, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	float_array_to_str(expected_coefs3, degree5, expected_str,
					   sizeof(expected_str));
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float("fold_polynoms_float (взаимоуничтожение)",
							!error && compare_polynoms_float(result, expected),
							input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	float coefs7[] = {0.0f, 0.0f, 0.0f};
	float coefs8[] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f};
	int degree7 = 2;
	int degree8 = 4;
	p1 = create_polynom_float(coefs7, degree7);
	p2 = create_polynom_float(coefs8, degree8);
	result = NULL;

	error = p1->type->fold_polynoms(p1, p2, &result);

	float expected_coefs4[] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f};
	expected = create_polynom_float(expected_coefs4, degree8);

	float_array_to_str(coefs7, degree7, poly1_str, sizeof(poly1_str));
	float_array_to_str(coefs8, degree8, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	float_array_to_str(expected_coefs4, degree8, expected_str,
					   sizeof(expected_str));
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float("fold_polynoms_float (нулевой полином + полином)",
							!error && compare_polynoms_float(result, expected),
							input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	float coefs9[] = {1.0f, 2.0f, 3.0f};
	float coefs10[] = {0.0f, 0.0f, 0.0f, 0.0f};
	int degree9 = 2;
	int degree10 = 3;
	p1 = create_polynom_float(coefs9, degree9);
	p2 = create_polynom_float(coefs10, degree10);
	result = NULL;

	error = p1->type->fold_polynoms(p1, p2, &result);

	float expected_coefs5[] = {1.0f, 2.0f, 3.0f, 0.0f};
	expected = create_polynom_float(expected_coefs5, degree10);

	float_array_to_str(coefs9, degree9, poly1_str, sizeof(poly1_str));
	float_array_to_str(coefs10, degree10, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	float_array_to_str(expected_coefs5, degree10, expected_str,
					   sizeof(expected_str));
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float(
		"fold_polynoms_float (полином + нулевой большей длины)",
		!error && compare_polynoms_float(result, expected), input_desc,
		expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	float coefs11[] = {5.5f};
	float coefs12[] = {-5.5f};
	int degree11 = 0;
	int degree12 = 0;
	p1 = create_polynom_float(coefs11, degree11);
	p2 = create_polynom_float(coefs12, degree12);
	result = NULL;

	error = p1->type->fold_polynoms(p1, p2, &result);

	float expected_coefs6[] = {0.0f};
	expected = create_polynom_float(expected_coefs6, degree11);

	float_array_to_str(coefs11, degree11, poly1_str, sizeof(poly1_str));
	float_array_to_str(coefs12, degree12, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	float_array_to_str(expected_coefs6, degree11, expected_str,
					   sizeof(expected_str));
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float("fold_polynoms_float (5.5 + -5.5)",
							!error && compare_polynoms_float(result, expected),
							input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	float coefs13[] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f};
	float coefs14[] = {0.5f, 1.5f, 2.5f};
	int degree13 = 4;
	int degree14 = 2;
	p1 = create_polynom_float(coefs13, degree13);
	p2 = create_polynom_float(coefs14, degree14);
	result = NULL;

	error = p1->type->fold_polynoms(p1, p2, &result);

	float expected_coefs7[] = {1.5f, 3.5f, 5.5f, 4.0f, 5.0f};
	expected = create_polynom_float(expected_coefs7, degree13);

	float_array_to_str(coefs13, degree13, poly1_str, sizeof(poly1_str));
	float_array_to_str(coefs14, degree14, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	float_array_to_str(expected_coefs7, degree13, expected_str,
					   sizeof(expected_str));
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float("fold_polynoms_float (разная степень 2)",
							!error && compare_polynoms_float(result, expected),
							input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	float coefs15[] = {1.0f, 0.0f, 2.0f, 0.0f, 3.0f};
	float coefs16[] = {0.0f, 1.0f, 0.0f, 2.0f};
	int degree15 = 4;
	int degree16 = 3;
	p1 = create_polynom_float(coefs15, degree15);
	p2 = create_polynom_float(coefs16, degree16);
	result = NULL;

	error = p1->type->fold_polynoms(p1, p2, &result);

	float expected_coefs8[] = {1.0f, 1.0f, 2.0f, 2.0f, 3.0f};
	expected = create_polynom_float(expected_coefs8, degree15);

	float_array_to_str(coefs15, degree15, poly1_str, sizeof(poly1_str));
	float_array_to_str(coefs16, degree16, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	float_array_to_str(expected_coefs8, degree15, expected_str,
					   sizeof(expected_str));
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float("fold_polynoms_float (разреженные полиномы)",
							!error && compare_polynoms_float(result, expected),
							input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	float coefs17[] = {-1.0f, -2.0f, -3.0f};
	float coefs18[] = {-4.0f, -5.0f, -6.0f};
	int degree17 = 2;
	p1 = create_polynom_float(coefs17, degree17);
	p2 = create_polynom_float(coefs18, degree17);
	result = NULL;

	error = p1->type->fold_polynoms(p1, p2, &result);

	float expected_coefs9[] = {-5.0f, -7.0f, -9.0f};
	expected = create_polynom_float(expected_coefs9, degree17);

	float_array_to_str(coefs17, degree17, poly1_str, sizeof(poly1_str));
	float_array_to_str(coefs18, degree17, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	float_array_to_str(expected_coefs9, degree17, expected_str,
					   sizeof(expected_str));
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float("fold_polynoms_float (отрицательные оба)",
							!error && compare_polynoms_float(result, expected),
							input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	float coefs19[] = {2.5f, 0.0f, 1.5f};
	float coefs20[] = {1.0f};
	int degree19 = 2;
	int degree20 = 0;
	p1 = create_polynom_float(coefs19, degree19);
	p2 = create_polynom_float(coefs20, degree20);
	result = NULL;

	error = p1->type->fold_polynoms(p1, p2, &result);

	float expected_coefs10[] = {3.5f, 0.0f, 1.5f};
	expected = create_polynom_float(expected_coefs10, degree19);

	float_array_to_str(coefs19, degree19, poly1_str, sizeof(poly1_str));
	float_array_to_str(coefs20, degree20, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	float_array_to_str(expected_coefs10, degree19, expected_str,
					   sizeof(expected_str));
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float("fold_polynoms_float (полином + константа)",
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
	int degree1 = 2;
	polynom *p1 = create_polynom_float(coefs1, degree1);
	float x = 2.0f;
	float result;
	int error = p1->type->calculate_value(p1, &x, &result);

	float expected = 1.0f + 2.0f * 2.0f + 3.0f * 4.0f;

	char input_desc[SIZEBUFFERPOLYNOM];
	char poly_str[SIZEBUFFERPOLYNOM];
	float_array_to_str(coefs1, degree1, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, x = %.3f", poly_str,
			 x);

	char expected_str[SIZEBUFFERRESULT], actual_str[SIZEBUFFERRESULT];
	snprintf(expected_str, sizeof(expected_str), "%.3f", expected);
	snprintf(actual_str, sizeof(actual_str), "%.3f", result);

	print_test_result_float("calculate_value_float (x = 2.0)",
							!error && fabsf(result - expected) < FLOAT_EPSILON,
							input_desc, expected_str, actual_str);

	free_poly(p1);

	float coefs2[] = {5.5f};
	p1 = create_polynom_float(coefs2, 0);
	x = 10.0f;
	error = p1->type->calculate_value(p1, &x, &result);
	expected = 5.5f;

	float_array_to_str(coefs2, 0, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, x = %.3f", poly_str,
			 x);
	snprintf(expected_str, sizeof(expected_str), "%.3f", expected);
	snprintf(actual_str, sizeof(actual_str), "%.3f", result);

	print_test_result_float("calculate_value_float (константа 5.5)",
							!error && fabsf(result - expected) < FLOAT_EPSILON,
							input_desc, expected_str, actual_str);

	free_poly(p1);

	float coefs3[] = {-1.5f, 2.5f, -3.5f};
	p1 = create_polynom_float(coefs3, 2);
	x = -1.0f;
	error = p1->type->calculate_value(p1, &x, &result);
	expected = -1.5f + 2.5f * (-1.0f) - 3.5f * 1.0f;

	float_array_to_str(coefs3, 2, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, x = %.3f", poly_str,
			 x);
	snprintf(expected_str, sizeof(expected_str), "%.3f", expected);
	snprintf(actual_str, sizeof(actual_str), "%.3f", result);

	print_test_result_float("calculate_value_float (x = -1.0)",
							!error && fabsf(result - expected) < FLOAT_EPSILON,
							input_desc, expected_str, actual_str);

	free_poly(p1);

	float coefs4[] = {0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
	int degree4 = 4;
	p1 = create_polynom_float(coefs4, degree4);
	x = 2.0f;
	error = p1->type->calculate_value(p1, &x, &result);
	expected = 16.0f;

	float_array_to_str(coefs4, degree4, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, x = %.3f", poly_str,
			 x);
	snprintf(expected_str, sizeof(expected_str), "%.3f", expected);
	snprintf(actual_str, sizeof(actual_str), "%.3f", result);

	print_test_result_float("calculate_value_float (x^4 при x=2.0)",
							!error && fabsf(result - expected) < FLOAT_EPSILON,
							input_desc, expected_str, actual_str);

	free_poly(p1);

	float coefs5[] = {1.0f, 1.0f, 1.0f, 1.0f, 1.0f};
	int degree5 = 4;
	p1 = create_polynom_float(coefs5, degree5);
	x = 1.0f;
	error = p1->type->calculate_value(p1, &x, &result);
	expected = 5.0f;

	float_array_to_str(coefs5, degree5, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, x = %.3f", poly_str,
			 x);
	snprintf(expected_str, sizeof(expected_str), "%.3f", expected);
	snprintf(actual_str, sizeof(actual_str), "%.3f", result);

	print_test_result_float("calculate_value_float (1+x+x^2+x^3+x^4 при x=1.0)",
							!error && fabsf(result - expected) < FLOAT_EPSILON,
							input_desc, expected_str, actual_str);

	free_poly(p1);

	float coefs6[] = {1.0f, -1.0f, 1.0f, -1.0f};
	int degree6 = 3;
	p1 = create_polynom_float(coefs6, degree6);
	x = -1.0f;
	error = p1->type->calculate_value(p1, &x, &result);
	expected = 1.0f - (-1.0f) + 1.0f - (-1.0f);

	float_array_to_str(coefs6, degree6, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, x = %.3f", poly_str,
			 x);
	snprintf(expected_str, sizeof(expected_str), "%.3f", expected);
	snprintf(actual_str, sizeof(actual_str), "%.3f", result);

	print_test_result_float(
		"calculate_value_float (знакочередующийся при x=-1.0)",
		!error && fabsf(result - expected) < FLOAT_EPSILON, input_desc,
		expected_str, actual_str);

	free_poly(p1);

	float coefs7[] = {0.0f};
	p1 = create_polynom_float(coefs7, 0);
	x = 999.0f;
	error = p1->type->calculate_value(p1, &x, &result);
	expected = 0.0f;

	float_array_to_str(coefs7, 0, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, x = %.3f", poly_str,
			 x);
	snprintf(expected_str, sizeof(expected_str), "%.3f", expected);
	snprintf(actual_str, sizeof(actual_str), "%.3f", result);

	print_test_result_float("calculate_value_float (нулевой полином)",
							!error && fabsf(result - expected) < FLOAT_EPSILON,
							input_desc, expected_str, actual_str);

	free_poly(p1);

	float coefs8[] = {2.0f, 0.0f, 3.0f, 0.0f, 0.0f, 1.0f};
	int degree8 = 5;
	p1 = create_polynom_float(coefs8, degree8);
	x = 2.0f;
	error = p1->type->calculate_value(p1, &x, &result);
	expected = 2.0f + 3.0f * 4.0f + 1.0f * 32.0f;

	float_array_to_str(coefs8, degree8, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, x = %.3f", poly_str,
			 x);
	snprintf(expected_str, sizeof(expected_str), "%.3f", expected);
	snprintf(actual_str, sizeof(actual_str), "%.3f", result);

	print_test_result_float("calculate_value_float (разреженный полином)",
							!error && fabsf(result - expected) < FLOAT_EPSILON,
							input_desc, expected_str, actual_str);

	free_poly(p1);

	float coefs9[] = {1.5f, 2.5f, 3.5f};
	int degree9 = 2;
	p1 = create_polynom_float(coefs9, degree9);
	x = 0.0f;
	error = p1->type->calculate_value(p1, &x, &result);
	expected = 1.5f;

	float_array_to_str(coefs9, degree9, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, x = %.3f", poly_str,
			 x);
	snprintf(expected_str, sizeof(expected_str), "%.3f", expected);
	snprintf(actual_str, sizeof(actual_str), "%.3f", result);

	print_test_result_float("calculate_value_float (x = 0.0)",
							!error && fabsf(result - expected) < FLOAT_EPSILON,
							input_desc, expected_str, actual_str);

	free_poly(p1);

	float coefs10[] = {0.0f, 1.0f, 0.0f, 2.0f};
	int degree10 = 3;
	p1 = create_polynom_float(coefs10, degree10);
	x = 1.5f;
	error = p1->type->calculate_value(p1, &x, &result);
	expected = 1.5f + 2.0f * 1.5f * 1.5f * 1.5f;

	float_array_to_str(coefs10, degree10, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, x = %.3f", poly_str,
			 x);
	snprintf(expected_str, sizeof(expected_str), "%.3f", expected);
	snprintf(actual_str, sizeof(actual_str), "%.3f", result);

	print_test_result_float("calculate_value_float (дробный x = 1.5)",
							!error && fabsf(result - expected) < FLOAT_EPSILON,
							input_desc, expected_str, actual_str);

	free_poly(p1);
}

void test_multiply_polynoms_float()
{
	printf(MAGENTA "\n=== Тестирование multiply_polynoms_float ===\n" RESET);

	float coefs1[] = {1.0f, 1.0f};
	float coefs2[] = {1.0f, 1.0f};
	int degree1 = 1;
	polynom *p1 = create_polynom_float(coefs1, degree1);
	polynom *p2 = create_polynom_float(coefs2, degree1);
	polynom *result = NULL;

	int error = p1->type->multiply_polynoms(p1, p2, &result);

	float expected_coefs[] = {1.0f, 2.0f, 1.0f};
	int degree_exp = 2;
	polynom *expected = create_polynom_float(expected_coefs, degree_exp);

	char input_desc[SIZEBUFFERPOLYNOM];
	char poly1_str[SIZEBUFFERPOLYNOM], poly2_str[SIZEBUFFERPOLYNOM];
	float_array_to_str(coefs1, degree1, poly1_str, sizeof(poly1_str));
	float_array_to_str(coefs2, degree1, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);

	char expected_str[SIZEBUFFERPOLYNOM];
	float_array_to_str(expected_coefs, degree_exp, expected_str,
					   sizeof(expected_str));

	char actual_str[SIZEBUFFERPOLYNOM];
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float("multiply_polynoms_float (1+x)*(1+x)",
							!error && compare_polynoms_float(result, expected),
							input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	float coefs3[] = {1.5f, 2.5f};
	float coefs4[] = {3.5f, 4.5f};
	p1 = create_polynom_float(coefs3, degree1);
	p2 = create_polynom_float(coefs4, degree1);
	result = NULL;

	error = p1->type->multiply_polynoms(p1, p2, &result);

	float expected_coefs2[] = {5.25f, 15.5f, 11.25f};
	expected = create_polynom_float(expected_coefs2, degree_exp);

	float_array_to_str(coefs3, degree1, poly1_str, sizeof(poly1_str));
	float_array_to_str(coefs4, degree1, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	float_array_to_str(expected_coefs2, degree_exp, expected_str,
					   sizeof(expected_str));
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float("multiply_polynoms_float (1.5+2.5x)*(3.5+4.5x)",
							!error && compare_polynoms_float(result, expected),
							input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	float coefs5[] = {5.0f};
	float coefs6[] = {1.0f, 2.0f, 3.0f};
	int degree5 = 0;
	int degree6 = 2;
	p1 = create_polynom_float(coefs5, degree5);
	p2 = create_polynom_float(coefs6, degree6);
	result = NULL;

	error = p1->type->multiply_polynoms(p1, p2, &result);

	float expected_coefs3[] = {5.0f, 10.0f, 15.0f};
	expected = create_polynom_float(expected_coefs3, degree6);

	float_array_to_str(coefs5, degree5, poly1_str, sizeof(poly1_str));
	float_array_to_str(coefs6, degree6, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	float_array_to_str(expected_coefs3, degree6, expected_str,
					   sizeof(expected_str));
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float("multiply_polynoms_float (константа * полином)",
							!error && compare_polynoms_float(result, expected),
							input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	float coefs7[] = {0.0f, 0.0f, 0.0f};
	float coefs8[] = {1.0f, 2.0f, 3.0f};
	int degree7 = 2;
	int degree8 = 2;
	p1 = create_polynom_float(coefs7, degree7);
	p2 = create_polynom_float(coefs8, degree8);
	result = NULL;

	error = p1->type->multiply_polynoms(p1, p2, &result);

	float expected_coefs4[] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
	int degree_exp4 = 4;
	expected = create_polynom_float(expected_coefs4, degree_exp4);

	float_array_to_str(coefs7, degree7, poly1_str, sizeof(poly1_str));
	float_array_to_str(coefs8, degree8, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	float_array_to_str(expected_coefs4, degree_exp4, expected_str,
					   sizeof(expected_str));
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float(
		"multiply_polynoms_float (нулевой полином * полином)",
		!error && compare_polynoms_float(result, expected), input_desc,
		expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	float coefs9[] = {2.0f, 0.0f, 3.0f};
	float coefs10[] = {0.0f, 1.0f, 0.0f};
	int degree9 = 2;
	int degree10 = 2;
	p1 = create_polynom_float(coefs9, degree9);
	p2 = create_polynom_float(coefs10, degree10);
	result = NULL;

	error = p1->type->multiply_polynoms(p1, p2, &result);

	float expected_coefs5[] = {0.0f, 2.0f, 0.0f, 3.0f, 0.0f};
	int degree_exp5 = 4;
	expected = create_polynom_float(expected_coefs5, degree_exp5);

	float_array_to_str(coefs9, degree9, poly1_str, sizeof(poly1_str));
	float_array_to_str(coefs10, degree10, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	float_array_to_str(expected_coefs5, degree_exp5, expected_str,
					   sizeof(expected_str));
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float("multiply_polynoms_float (полином с нулями * x)",
							!error && compare_polynoms_float(result, expected),
							input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	float coefs11[] = {-1.0f, 2.0f, -3.0f};
	float coefs12[] = {2.0f, -1.0f};
	int degree11 = 2;
	int degree12 = 1;
	p1 = create_polynom_float(coefs11, degree11);
	p2 = create_polynom_float(coefs12, degree12);
	result = NULL;

	error = p1->type->multiply_polynoms(p1, p2, &result);

	float expected_coefs6[] = {-2.0f, 5.0f, -8.0f, 3.0f};
	int degree_exp6 = 3;
	expected = create_polynom_float(expected_coefs6, degree_exp6);

	float_array_to_str(coefs11, degree11, poly1_str, sizeof(poly1_str));
	float_array_to_str(coefs12, degree12, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	float_array_to_str(expected_coefs6, degree_exp6, expected_str,
					   sizeof(expected_str));
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float(
		"multiply_polynoms_float (отрицательные коэффициенты)",
		!error && compare_polynoms_float(result, expected), input_desc,
		expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	float coefs13[] = {0.0f};
	float coefs14[] = {0.0f};
	int degree13 = 0;
	int degree14 = 0;
	p1 = create_polynom_float(coefs13, degree13);
	p2 = create_polynom_float(coefs14, degree14);
	result = NULL;

	error = p1->type->multiply_polynoms(p1, p2, &result);

	float expected_coefs7[] = {0.0f};
	int degree_exp7 = 0;
	expected = create_polynom_float(expected_coefs7, degree_exp7);

	float_array_to_str(coefs13, degree13, poly1_str, sizeof(poly1_str));
	float_array_to_str(coefs14, degree14, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	float_array_to_str(expected_coefs7, degree_exp7, expected_str,
					   sizeof(expected_str));
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float("multiply_polynoms_float (0 * 0)",
							!error && compare_polynoms_float(result, expected),
							input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	float coefs15[] = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f};
	float coefs16[] = {0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
	int degree15 = 4;
	int degree16 = 4;
	p1 = create_polynom_float(coefs15, degree15);
	p2 = create_polynom_float(coefs16, degree16);
	result = NULL;

	error = p1->type->multiply_polynoms(p1, p2, &result);

	float expected_coefs8[] = {0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
							   0.0f, 0.0f, 0.0f, 0.0f};
	int degree_exp8 = 8;
	expected = create_polynom_float(expected_coefs8, degree_exp8);

	float_array_to_str(coefs15, degree15, poly1_str, sizeof(poly1_str));
	float_array_to_str(coefs16, degree16, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	float_array_to_str(expected_coefs8, degree_exp8, expected_str,
					   sizeof(expected_str));
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float("multiply_polynoms_float (1 * x^4)",
							!error && compare_polynoms_float(result, expected),
							input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	float coefs17[] = {1.0f, 1.0f, 1.0f};
	float coefs18[] = {1.0f, -1.0f};
	int degree17 = 2;
	int degree18 = 1;
	p1 = create_polynom_float(coefs17, degree17);
	p2 = create_polynom_float(coefs18, degree18);
	result = NULL;

	error = p1->type->multiply_polynoms(p1, p2, &result);

	float expected_coefs9[] = {1.0f, 0.0f, 0.0f, -1.0f};
	int degree_exp9 = 3;
	expected = create_polynom_float(expected_coefs9, degree_exp9);

	float_array_to_str(coefs17, degree17, poly1_str, sizeof(poly1_str));
	float_array_to_str(coefs18, degree18, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	float_array_to_str(expected_coefs9, degree_exp9, expected_str,
					   sizeof(expected_str));
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float("multiply_polynoms_float (1+x+x^2)*(1-x)",
							!error && compare_polynoms_float(result, expected),
							input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	float coefs19[] = {2.5f, 0.0f, 1.5f};
	float coefs20[] = {0.0f, 3.0f, 0.0f, 2.0f};
	int degree19 = 2;
	int degree20 = 3;
	p1 = create_polynom_float(coefs19, degree19);
	p2 = create_polynom_float(coefs20, degree20);
	result = NULL;

	error = p1->type->multiply_polynoms(p1, p2, &result);

	float expected_coefs10[] = {0.0f, 7.5f, 0.0f, 9.5f, 0.0f, 3.0f};
	int degree_exp10 = 5;
	expected = create_polynom_float(expected_coefs10, degree_exp10);

	float_array_to_str(coefs19, degree19, poly1_str, sizeof(poly1_str));
	float_array_to_str(coefs20, degree20, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	float_array_to_str(expected_coefs10, degree_exp10, expected_str,
					   sizeof(expected_str));
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float("multiply_polynoms_float (2.5+1.5x^2)*(3x+2x^3)",
							!error && compare_polynoms_float(result, expected),
							input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	float coefs21[] = {1.0f};
	float coefs22[] = {1.0f};
	int degree21 = 0;
	int degree22 = 0;
	p1 = create_polynom_float(coefs21, degree21);
	p2 = create_polynom_float(coefs22, degree22);
	result = NULL;

	error = p1->type->multiply_polynoms(p1, p2, &result);

	float expected_coefs11[] = {1.0f};
	int degree_exp11 = 0;
	expected = create_polynom_float(expected_coefs11, degree_exp11);

	float_array_to_str(coefs21, degree21, poly1_str, sizeof(poly1_str));
	float_array_to_str(coefs22, degree22, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	float_array_to_str(expected_coefs11, degree_exp11, expected_str,
					   sizeof(expected_str));
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float("multiply_polynoms_float (1 * 1)",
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
	int degree1 = 1;
	polynom *p1 = create_polynom_float(coefs1, degree1);
	polynom *p2 = create_polynom_float(coefs2, degree1);
	polynom *result = NULL;

	int error = p1->type->composition_polynoms(p1, p2, &result);

	float expected_coefs[] = {1.0f, 1.0f};
	polynom *expected = create_polynom_float(expected_coefs, degree1);

	char input_desc[SIZEBUFFERPOLYNOM];
	char poly1_str[SIZEBUFFERPOLYNOM], poly2_str[SIZEBUFFERPOLYNOM];
	float_array_to_str(coefs1, degree1, poly1_str, sizeof(poly1_str));
	float_array_to_str(coefs2, degree1, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "P=%s, Q=%s", poly1_str,
			 poly2_str);

	char expected_str[SIZEBUFFERPOLYNOM];
	float_array_to_str(expected_coefs, degree1, expected_str,
					   sizeof(expected_str));

	char actual_str[SIZEBUFFERPOLYNOM];
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float("composition_polynoms_float P(x)=1+x, Q(x)=x",
							!error && compare_polynoms_float(result, expected),
							input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	float coefs3[] = {0.0f, 0.0f, 1.0f};
	float coefs4[] = {1.0f, 1.0f};
	int degree3 = 2;
	p1 = create_polynom_float(coefs3, degree3);
	p2 = create_polynom_float(coefs4, degree1);
	result = NULL;

	error = p1->type->composition_polynoms(p1, p2, &result);

	float expected_coefs2[] = {1.0f, 2.0f, 1.0f};
	expected = create_polynom_float(expected_coefs2, degree3);

	float_array_to_str(coefs3, degree3, poly1_str, sizeof(poly1_str));
	float_array_to_str(coefs4, degree1, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "P=%s, Q=%s", poly1_str,
			 poly2_str);
	float_array_to_str(expected_coefs2, degree3, expected_str,
					   sizeof(expected_str));
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float("composition_polynoms_float P(x)=x^2, Q(x)=1+x",
							!error && compare_polynoms_float(result, expected),
							input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	float coefs5[] = {1.0f, 2.0f, 1.0f};
	float coefs6[] = {2.0f};
	int degree5 = 2;
	int degree6 = 0;
	p1 = create_polynom_float(coefs5, degree5);
	p2 = create_polynom_float(coefs6, degree6);
	result = NULL;

	error = p1->type->composition_polynoms(p1, p2, &result);

	float expected_coefs3[] = {9.0f};
	expected = create_polynom_float(expected_coefs3, degree6);

	float_array_to_str(coefs5, degree5, poly1_str, sizeof(poly1_str));
	float_array_to_str(coefs6, degree6, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "P=%s, Q=%s", poly1_str,
			 poly2_str);
	float_array_to_str(expected_coefs3, degree6, expected_str,
					   sizeof(expected_str));
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float("composition_polynoms_float P(x)=1+2x+x^2, Q(x)=2",
							!error && compare_polynoms_float(result, expected),
							input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	float coefs7[] = {1.0f, 2.0f, 1.0f};
	float coefs8[] = {2.0f, 3.0f};
	int degree7 = 2;
	int degree8 = 1;
	p1 = create_polynom_float(coefs7, degree7);
	p2 = create_polynom_float(coefs8, degree8);
	result = NULL;

	error = p1->type->composition_polynoms(p1, p2, &result);

	float expected_coefs4[] = {9.0f, 18.0f, 9.0f};
	int degree_exp4 = 2;
	expected = create_polynom_float(expected_coefs4, degree_exp4);

	float_array_to_str(coefs7, degree7, poly1_str, sizeof(poly1_str));
	float_array_to_str(coefs8, degree8, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "P=%s, Q=%s", poly1_str,
			 poly2_str);
	float_array_to_str(expected_coefs4, degree_exp4, expected_str,
					   sizeof(expected_str));
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float(
		"composition_polynoms_float P(x)=1+2x+x^2, Q(x)=2+3x",
		!error && compare_polynoms_float(result, expected), input_desc,
		expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	float coefs9[] = {0.0f, 0.0f, 0.0f};
	float coefs10[] = {5.0f, -2.0f};
	int degree9 = 2;
	int degree10 = 1;
	p1 = create_polynom_float(coefs9, degree9);
	p2 = create_polynom_float(coefs10, degree10);
	result = NULL;

	error = p1->type->composition_polynoms(p1, p2, &result);

	float expected_coefs5[] = {0.0f, 0.0f, 0.0f};
	expected = create_polynom_float(expected_coefs5, degree9);

	float_array_to_str(coefs9, degree9, poly1_str, sizeof(poly1_str));
	float_array_to_str(coefs10, degree10, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "P=%s, Q=%s", poly1_str,
			 poly2_str);
	float_array_to_str(expected_coefs5, degree9, expected_str,
					   sizeof(expected_str));
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float("composition_polynoms_float P(x)=0, Q(x)=5-2x",
							!error && compare_polynoms_float(result, expected),
							input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	float coefs11[] = {3.0f};
	float coefs12[] = {1.0f, 2.0f, 3.0f};
	int degree11 = 0;
	int degree12 = 2;
	p1 = create_polynom_float(coefs11, degree11);
	p2 = create_polynom_float(coefs12, degree12);
	result = NULL;

	error = p1->type->composition_polynoms(p1, p2, &result);

	float expected_coefs6[] = {3.0f};
	expected = create_polynom_float(expected_coefs6, degree11);

	float_array_to_str(coefs11, degree11, poly1_str, sizeof(poly1_str));
	float_array_to_str(coefs12, degree12, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "P=%s, Q=%s", poly1_str,
			 poly2_str);
	float_array_to_str(expected_coefs6, degree11, expected_str,
					   sizeof(expected_str));
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float("composition_polynoms_float P(x)=3, Q(x)=1+2x+3x^2",
							!error && compare_polynoms_float(result, expected),
							input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	float coefs13[] = {1.0f, -1.0f};
	float coefs14[] = {2.0f, 3.0f};
	int degree13 = 1;
	int degree14 = 1;
	p1 = create_polynom_float(coefs13, degree13);
	p2 = create_polynom_float(coefs14, degree14);
	result = NULL;

	error = p1->type->composition_polynoms(p1, p2, &result);

	float expected_coefs7[] = {-1.0f, -3.0f};
	expected = create_polynom_float(expected_coefs7, degree13);

	float_array_to_str(coefs13, degree13, poly1_str, sizeof(poly1_str));
	float_array_to_str(coefs14, degree14, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "P=%s, Q=%s", poly1_str,
			 poly2_str);
	float_array_to_str(expected_coefs7, degree13, expected_str,
					   sizeof(expected_str));
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float("composition_polynoms_float P(x)=1-x, Q(x)=2+3x",
							!error && compare_polynoms_float(result, expected),
							input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	float coefs15[] = {0.0f, 1.0f, 0.0f, 2.0f};
	float coefs16[] = {0.0f, 1.0f};
	int degree15 = 3;
	int degree16 = 1;
	p1 = create_polynom_float(coefs15, degree15);
	p2 = create_polynom_float(coefs16, degree16);
	result = NULL;

	error = p1->type->composition_polynoms(p1, p2, &result);

	float expected_coefs8[] = {0.0f, 1.0f, 0.0f, 2.0f};
	expected = create_polynom_float(expected_coefs8, degree15);

	float_array_to_str(coefs15, degree15, poly1_str, sizeof(poly1_str));
	float_array_to_str(coefs16, degree16, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "P=%s, Q=%s", poly1_str,
			 poly2_str);
	float_array_to_str(expected_coefs8, degree15, expected_str,
					   sizeof(expected_str));
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float("composition_polynoms_float P(x)=x+2x^3, Q(x)=x",
							!error && compare_polynoms_float(result, expected),
							input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	float coefs17[] = {1.0f, 0.5f, 0.25f};
	float coefs18[] = {2.0f};
	int degree17 = 2;
	int degree18 = 0;
	p1 = create_polynom_float(coefs17, degree17);
	p2 = create_polynom_float(coefs18, degree18);
	result = NULL;

	error = p1->type->composition_polynoms(p1, p2, &result);

	float expected_coefs9[] = {3.0f};
	expected = create_polynom_float(expected_coefs9, degree18);

	float_array_to_str(coefs17, degree17, poly1_str, sizeof(poly1_str));
	float_array_to_str(coefs18, degree18, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "P=%s, Q=%s", poly1_str,
			 poly2_str);
	float_array_to_str(expected_coefs9, degree18, expected_str,
					   sizeof(expected_str));
	polynom_float_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_float(
		"composition_polynoms_float P(x)=1+0.5x+0.25x^2, Q(x)=2",
		!error && compare_polynoms_float(result, expected), input_desc,
		expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);
}

void run_float_tests(void)
{
	// printf(MAGENTA "\n=== Тестирование float_poly ===\n" RESET);

	test_len_poly_float();
	test_multiplication_float();
	test_fold_polynoms_float();
	test_calculate_value_float();
	test_multiply_polynoms_float();
	test_composition_polynoms_float();
}