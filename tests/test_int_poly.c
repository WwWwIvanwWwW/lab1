#include "../include/polynomial.h"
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
#define SIZEBUFFERPOLYNOM 512
#define SIZEBUFFERRESULT 32

extern int tests_passed;
extern int tests_failed;
extern int total_tests;

void int_array_to_str(int *arr, int degree, char *out, size_t out_size)
{
	out[0] = '\0';
	strncat(out, "[", out_size - strlen(out) - 1);
	for (int i = 0; i <= degree; i++) {
		char num[16];
		snprintf(num, sizeof(num), "%d", arr[i]);
		strncat(out, num, out_size - strlen(out) - 1);
		if (i < degree)
			strncat(out, ", ", out_size - strlen(out) - 1);
	}
	strncat(out, "]", out_size - strlen(out) - 1);
}

void polynom_to_str(polynom *p, char *out, size_t out_size)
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
		char num[16];
		snprintf(num, sizeof(num), "%d", *(int *)t->coef);
		strncat(out, num, out_size - strlen(out) - 1);
		if (i < degree)
			strncat(out, ", ", out_size - strlen(out) - 1);
	}
	strncat(out, "]", out_size - strlen(out) - 1);
}

polynom *create_polynom_int(int *coefs, int degree)
{
	polynom *head = NULL;
	polynom *last = NULL;

	for (int i = 0; i <= degree; i++) {
		polynom *new_node = malloc(sizeof(polynom));
		if (!new_node)
			return NULL;

		new_node->coef = malloc(sizeof(int));
		if (!new_node->coef) {
			free(new_node);
			return NULL;
		}

		*(int *)new_node->coef = coefs[i];
		new_node->next = NULL;
		new_node->type = &typeinfo_int;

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

int compare_polynoms_int(polynom *p1, polynom *p2)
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
		if (*(int *)cur1->coef != *(int *)cur2->coef)
			return 0;
		cur1 = cur1->next;
		cur2 = cur2->next;
	}

	return 1;
}

void print_polynom_for_test_int(polynom *head)
{
	if (!head) {
		printf("NULL");
		return;
	}

	polynom *cur = head;
	int degree = len_poly(head) - 1;

	printf("[");
	for (int i = 0; i <= degree; i++) {
		polynom *temp = head;
		for (int j = 0; j < i; j++) {
			temp = temp->next;
		}
		printf("%d", *(int *)temp->coef);
		if (i < degree)
			printf(", ");
	}
	printf("]");
}

void print_test_result_int(const char *test_name, int passed,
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
		printf("  Получено: %s\n" RESET, actual);
	}
}

void test_len_poly_int()
{
	printf(MAGENTA "\n=== Тестирование len_poly ===\n" RESET);

	int result = len_poly(NULL);
	print_test_result_int("len_poly(NULL)", result == -1, "NULL", "-1",
						  result == -1 ? "-1" : "другое значение");

	int coefs1[] = {5};
	polynom *p1 = create_polynom_int(coefs1, 0);
	result = len_poly(p1);
	char expected[SIZEBUFFERRESULT], actual[SIZEBUFFERRESULT];
	snprintf(expected, sizeof(expected), "%d", 1);
	snprintf(actual, sizeof(actual), "%d", result);
	char poly_str[SIZEBUFFERPOLYNOM];
	int_array_to_str(coefs1, 0, poly_str, sizeof(poly_str));
	char input_desc[SIZEBUFFERPOLYNOM];
	snprintf(input_desc, sizeof(input_desc), "полином %s", poly_str);
	print_test_result_int("len_poly(полином степени 0)", result == 1,
						  input_desc, expected, actual);
	free_poly(p1);

	int coefs2[] = {1, 2, 3, 4};
	polynom *p2 = create_polynom_int(coefs2, 3);
	result = len_poly(p2);
	snprintf(expected, sizeof(expected), "%d", 4);
	snprintf(actual, sizeof(actual), "%d", result);
	int_array_to_str(coefs2, 3, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s", poly_str);
	print_test_result_int("len_poly(полином степени 3)", result == 4,
						  input_desc, expected, actual);
	free_poly(p2);

	int coefs3[] = {0};
	p1 = create_polynom_int(coefs3, 0);
	result = len_poly(p1);
	snprintf(expected, sizeof(expected), "%d", 1);
	snprintf(actual, sizeof(actual), "%d", result);
	int_array_to_str(coefs3, 0, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s", poly_str);
	print_test_result_int("len_poly(нулевой полином степени 0)", result == 1,
						  input_desc, expected, actual);
	free_poly(p1);

	int coefs4[] = {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 5};
	int degree4 = 19;
	p1 = create_polynom_int(coefs4, degree4);
	result = len_poly(p1);
	snprintf(expected, sizeof(expected), "%d", 20);
	snprintf(actual, sizeof(actual), "%d", result);
	int_array_to_str(coefs4, degree4, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s", poly_str);
	print_test_result_int("len_poly(длинный полином 20 элементов)",
						  result == 20, input_desc, expected, actual);
	free_poly(p1);
}

void test_multiplication_int()
{
	printf(MAGENTA "\n=== Тестирование multiplication_int ===\n" RESET);

	int coefs1[] = {1, 2, 3};
	int degree1 = 2;
	polynom *p1 = create_polynom_int(coefs1, degree1);
	polynom *result = NULL;
	int multiplier = 2;
	int error = p1->type->multiplication(p1, &multiplier, &result);

	int expected_coefs1[] = {2, 4, 6};
	polynom *expected = create_polynom_int(expected_coefs1, degree1);

	char input_desc[SIZEBUFFERPOLYNOM];
	char poly_str[SIZEBUFFERPOLYNOM];
	int_array_to_str(coefs1, degree1, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, множитель %d",
			 poly_str, multiplier);

	char expected_str[SIZEBUFFERPOLYNOM];
	int_array_to_str(expected_coefs1, degree1, expected_str,
					 sizeof(expected_str));

	char actual_str[SIZEBUFFERPOLYNOM];
	polynom_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_int("multiplication_int (умножение на 2)",
						  !error && compare_polynoms_int(result, expected),
						  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(expected);
	free_poly(result);

	int coefs2[] = {5, -3, 2};
	int degree2 = 2;
	polynom *p2 = create_polynom_int(coefs2, degree2);
	result = NULL;
	multiplier = 0;
	error = p2->type->multiplication(p2, &multiplier, &result);

	int expected_coefs2[] = {0, 0, 0};
	expected = create_polynom_int(expected_coefs2, degree2);

	int_array_to_str(coefs2, degree2, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, множитель %d",
			 poly_str, multiplier);
	int_array_to_str(expected_coefs2, degree2, expected_str,
					 sizeof(expected_str));
	polynom_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_int("multiplication_int (умножение на 0)",
						  !error && compare_polynoms_int(result, expected),
						  input_desc, expected_str, actual_str);

	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	int coefs3[] = {1, -2, 3, -4};
	int degree3 = 3;
	polynom *p3 = create_polynom_int(coefs3, degree3);
	result = NULL;
	multiplier = -1;
	error = p3->type->multiplication(p3, &multiplier, &result);

	int expected_coefs3[] = {-1, 2, -3, 4};
	expected = create_polynom_int(expected_coefs3, degree3);

	int_array_to_str(coefs3, degree3, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, множитель %d",
			 poly_str, multiplier);
	int_array_to_str(expected_coefs3, degree3, expected_str,
					 sizeof(expected_str));
	polynom_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_int("multiplication_int (умножение на -1)",
						  !error && compare_polynoms_int(result, expected),
						  input_desc, expected_str, actual_str);

	free_poly(p3);
	free_poly(expected);
	free_poly(result);

	int coefs4[] = {0, 0, 0};
	int degree4 = 2;
	p1 = create_polynom_int(coefs4, degree4);
	result = NULL;
	multiplier = 10;
	error = p1->type->multiplication(p1, &multiplier, &result);

	int expected_coefs4[] = {0, 0, 0};
	expected = create_polynom_int(expected_coefs4, degree4);

	int_array_to_str(coefs4, degree4, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, множитель %d",
			 poly_str, multiplier);
	int_array_to_str(expected_coefs4, degree4, expected_str,
					 sizeof(expected_str));
	polynom_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_int("multiplication_int (нулевой полином * 10)",
						  !error && compare_polynoms_int(result, expected),
						  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(expected);
	free_poly(result);

	int coefs5[] = {1};
	int degree5 = 0;
	p1 = create_polynom_int(coefs5, degree5);
	result = NULL;
	multiplier = -5;
	error = p1->type->multiplication(p1, &multiplier, &result);

	int expected_coefs5[] = {-5};
	expected = create_polynom_int(expected_coefs5, degree5);

	int_array_to_str(coefs5, degree5, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, множитель %d",
			 poly_str, multiplier);
	int_array_to_str(expected_coefs5, degree5, expected_str,
					 sizeof(expected_str));
	polynom_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_int("multiplication_int (константа 1 * -5)",
						  !error && compare_polynoms_int(result, expected),
						  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(expected);
	free_poly(result);

	int coefs6[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
	int degree6 = 9;
	p1 = create_polynom_int(coefs6, degree6);
	result = NULL;
	multiplier = 2;
	error = p1->type->multiplication(p1, &multiplier, &result);

	int expected_coefs6[] = {2, 4, 6, 8, 10, 12, 14, 16, 18, 20};
	expected = create_polynom_int(expected_coefs6, degree6);

	int_array_to_str(coefs6, degree6, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, множитель %d",
			 poly_str, multiplier);
	int_array_to_str(expected_coefs6, degree6, expected_str,
					 sizeof(expected_str));
	polynom_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_int("multiplication_int (длинный полином * 2)",
						  !error && compare_polynoms_int(result, expected),
						  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(expected);
	free_poly(result);
}

void test_fold_polynoms_int()
{
	printf(MAGENTA "\n=== Тестирование fold_polynoms_int ===\n" RESET);

	int coefs1[] = {1, 2, 3};
	int coefs2[] = {4, 5, 6};
	int degree1 = 2;
	polynom *p1 = create_polynom_int(coefs1, degree1);
	polynom *p2 = create_polynom_int(coefs2, degree1);
	polynom *result = NULL;

	int error = p1->type->fold_polynoms(p1, p2, &result);

	int expected_coefs[] = {5, 7, 9};
	polynom *expected = create_polynom_int(expected_coefs, degree1);

	char input_desc[SIZEBUFFERPOLYNOM];
	char poly1_str[SIZEBUFFERPOLYNOM], poly2_str[SIZEBUFFERPOLYNOM];
	int_array_to_str(coefs1, degree1, poly1_str, sizeof(poly1_str));
	int_array_to_str(coefs2, degree1, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);

	char expected_str[SIZEBUFFERPOLYNOM];
	int_array_to_str(expected_coefs, degree1, expected_str,
					 sizeof(expected_str));

	char actual_str[SIZEBUFFERPOLYNOM];
	polynom_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_int("fold_polynoms_int (одинаковая степень)",
						  !error && compare_polynoms_int(result, expected),
						  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	int coefs3[] = {1, 2};
	int coefs4[] = {3, 4, 5, 6};
	int degree3 = 1;
	int degree4 = 3;
	p1 = create_polynom_int(coefs3, degree3);
	p2 = create_polynom_int(coefs4, degree4);
	result = NULL;

	error = p1->type->fold_polynoms(p1, p2, &result);

	int expected_coefs2[] = {4, 6, 5, 6};
	expected = create_polynom_int(expected_coefs2, degree4);

	int_array_to_str(coefs3, degree3, poly1_str, sizeof(poly1_str));
	int_array_to_str(coefs4, degree4, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	int_array_to_str(expected_coefs2, degree4, expected_str,
					 sizeof(expected_str));
	polynom_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_int("fold_polynoms_int (разная степень 1)",
						  !error && compare_polynoms_int(result, expected),
						  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	int coefs5[] = {1, -2, 3};
	int coefs6[] = {-1, 2, -3};
	int degree5 = 2;
	p1 = create_polynom_int(coefs5, degree5);
	p2 = create_polynom_int(coefs6, degree5);
	result = NULL;

	error = p1->type->fold_polynoms(p1, p2, &result);

	int expected_coefs3[] = {0, 0, 0};
	expected = create_polynom_int(expected_coefs3, degree5);

	int_array_to_str(coefs5, degree5, poly1_str, sizeof(poly1_str));
	int_array_to_str(coefs6, degree5, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	int_array_to_str(expected_coefs3, degree5, expected_str,
					 sizeof(expected_str));
	polynom_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_int("fold_polynoms_int (взаимоуничтожение)",
						  !error && compare_polynoms_int(result, expected),
						  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	int coefs7[] = {0, 0, 0};
	int coefs8[] = {1, 2, 3, 4, 5};
	int degree7 = 2;
	int degree8 = 4;
	p1 = create_polynom_int(coefs7, degree7);
	p2 = create_polynom_int(coefs8, degree8);
	result = NULL;

	error = p1->type->fold_polynoms(p1, p2, &result);

	int expected_coefs4[] = {1, 2, 3, 4, 5};
	expected = create_polynom_int(expected_coefs4, degree8);

	int_array_to_str(coefs7, degree7, poly1_str, sizeof(poly1_str));
	int_array_to_str(coefs8, degree8, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	int_array_to_str(expected_coefs4, degree8, expected_str,
					 sizeof(expected_str));
	polynom_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_int("fold_polynoms_int (нулевой полином + полином)",
						  !error && compare_polynoms_int(result, expected),
						  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	int coefs9[] = {1, 2, 3};
	int coefs10[] = {0, 0, 0, 0};
	int degree9 = 2;
	int degree10 = 3;
	p1 = create_polynom_int(coefs9, degree9);
	p2 = create_polynom_int(coefs10, degree10);
	result = NULL;

	error = p1->type->fold_polynoms(p1, p2, &result);

	int expected_coefs5[] = {1, 2, 3, 0};
	expected = create_polynom_int(expected_coefs5, degree10);

	int_array_to_str(coefs9, degree9, poly1_str, sizeof(poly1_str));
	int_array_to_str(coefs10, degree10, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	int_array_to_str(expected_coefs5, degree10, expected_str,
					 sizeof(expected_str));
	polynom_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_int("fold_polynoms_int (полином + нулевой большей длины)",
						  !error && compare_polynoms_int(result, expected),
						  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	int coefs11[] = {5};
	int coefs12[] = {-5};
	int degree11 = 0;
	int degree12 = 0;
	p1 = create_polynom_int(coefs11, degree11);
	p2 = create_polynom_int(coefs12, degree12);
	result = NULL;

	error = p1->type->fold_polynoms(p1, p2, &result);

	int expected_coefs6[] = {0};
	expected = create_polynom_int(expected_coefs6, degree11);

	int_array_to_str(coefs11, degree11, poly1_str, sizeof(poly1_str));
	int_array_to_str(coefs12, degree12, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	int_array_to_str(expected_coefs6, degree11, expected_str,
					 sizeof(expected_str));
	polynom_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_int("fold_polynoms_int (5 + -5)",
						  !error && compare_polynoms_int(result, expected),
						  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	int coefs13[] = {10, 20, 30, 40, 50};
	int coefs14[] = {1, 2, 3};
	int degree13 = 4;
	int degree14 = 2;
	p1 = create_polynom_int(coefs13, degree13);
	p2 = create_polynom_int(coefs14, degree14);
	result = NULL;

	error = p1->type->fold_polynoms(p1, p2, &result);

	int expected_coefs7[] = {11, 22, 33, 40, 50};
	expected = create_polynom_int(expected_coefs7, degree13);

	int_array_to_str(coefs13, degree13, poly1_str, sizeof(poly1_str));
	int_array_to_str(coefs14, degree14, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	int_array_to_str(expected_coefs7, degree13, expected_str,
					 sizeof(expected_str));
	polynom_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_int("fold_polynoms_int (разная степень 2)",
						  !error && compare_polynoms_int(result, expected),
						  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	int coefs15[] = {1, 0, 2, 0, 3};
	int coefs16[] = {0, 1, 0, 2};
	int degree15 = 4;
	int degree16 = 3;
	p1 = create_polynom_int(coefs15, degree15);
	p2 = create_polynom_int(coefs16, degree16);
	result = NULL;

	error = p1->type->fold_polynoms(p1, p2, &result);

	int expected_coefs8[] = {1, 1, 2, 2, 3};
	expected = create_polynom_int(expected_coefs8, degree15);

	int_array_to_str(coefs15, degree15, poly1_str, sizeof(poly1_str));
	int_array_to_str(coefs16, degree16, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	int_array_to_str(expected_coefs8, degree15, expected_str,
					 sizeof(expected_str));
	polynom_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_int("fold_polynoms_int (разреженные полиномы)",
						  !error && compare_polynoms_int(result, expected),
						  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	int coefs17[] = {-1, -2, -3};
	int coefs18[] = {-4, -5, -6};
	int degree17 = 2;
	p1 = create_polynom_int(coefs17, degree17);
	p2 = create_polynom_int(coefs18, degree17);
	result = NULL;

	error = p1->type->fold_polynoms(p1, p2, &result);

	int expected_coefs9[] = {-5, -7, -9};
	expected = create_polynom_int(expected_coefs9, degree17);

	int_array_to_str(coefs17, degree17, poly1_str, sizeof(poly1_str));
	int_array_to_str(coefs18, degree17, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	int_array_to_str(expected_coefs9, degree17, expected_str,
					 sizeof(expected_str));
	polynom_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_int("fold_polynoms_int (отрицательные оба)",
						  !error && compare_polynoms_int(result, expected),
						  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	int coefs19[] = {2, 0, 1};
	int coefs20[] = {5};
	int degree19 = 2;
	int degree20 = 0;
	p1 = create_polynom_int(coefs19, degree19);
	p2 = create_polynom_int(coefs20, degree20);
	result = NULL;

	error = p1->type->fold_polynoms(p1, p2, &result);

	int expected_coefs10[] = {7, 0, 1};
	expected = create_polynom_int(expected_coefs10, degree19);

	int_array_to_str(coefs19, degree19, poly1_str, sizeof(poly1_str));
	int_array_to_str(coefs20, degree20, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	int_array_to_str(expected_coefs10, degree19, expected_str,
					 sizeof(expected_str));
	polynom_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_int("fold_polynoms_int (полином + константа)",
						  !error && compare_polynoms_int(result, expected),
						  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	int coefs21[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
	int coefs22[] = {10, 9, 8, 7, 6, 5, 4, 3, 2, 1};
	int degree21 = 9;
	int degree22 = 9;
	p1 = create_polynom_int(coefs21, degree21);
	p2 = create_polynom_int(coefs22, degree22);
	result = NULL;

	error = p1->type->fold_polynoms(p1, p2, &result);

	int expected_coefs11[] = {11, 11, 11, 11, 11, 11, 11, 11, 11, 11};
	expected = create_polynom_int(expected_coefs11, degree21);

	int_array_to_str(coefs21, degree21, poly1_str, sizeof(poly1_str));
	int_array_to_str(coefs22, degree22, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	int_array_to_str(expected_coefs11, degree21, expected_str,
					 sizeof(expected_str));
	polynom_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_int("fold_polynoms_int (длинные полиномы)",
						  !error && compare_polynoms_int(result, expected),
						  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	int coefs23[] = {1, -1, 1, -1, 1};
	int coefs24[] = {1, 1, 1, 1, 1};
	int degree23 = 4;
	int degree24 = 4;
	p1 = create_polynom_int(coefs23, degree23);
	p2 = create_polynom_int(coefs24, degree24);
	result = NULL;

	error = p1->type->fold_polynoms(p1, p2, &result);

	int expected_coefs12[] = {2, 0, 2, 0, 2};
	expected = create_polynom_int(expected_coefs12, degree23);

	int_array_to_str(coefs23, degree23, poly1_str, sizeof(poly1_str));
	int_array_to_str(coefs24, degree24, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	int_array_to_str(expected_coefs12, degree23, expected_str,
					 sizeof(expected_str));
	polynom_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_int("fold_polynoms_int (знакочередующийся + единицы)",
						  !error && compare_polynoms_int(result, expected),
						  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	int coefs25[] = {100, 0, 200};
	int coefs26[] = {0, 300, 0, 400};
	int degree25 = 2;
	int degree26 = 3;
	p1 = create_polynom_int(coefs25, degree25);
	p2 = create_polynom_int(coefs26, degree26);
	result = NULL;

	error = p1->type->fold_polynoms(p1, p2, &result);

	int expected_coefs13[] = {100, 300, 200, 400};
	expected = create_polynom_int(expected_coefs13, degree26);

	int_array_to_str(coefs25, degree25, poly1_str, sizeof(poly1_str));
	int_array_to_str(coefs26, degree26, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	int_array_to_str(expected_coefs13, degree26, expected_str,
					 sizeof(expected_str));
	polynom_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_int("fold_polynoms_int (разреженные с большими числами)",
						  !error && compare_polynoms_int(result, expected),
						  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	int coefs27[] = {1, 2, 3, 4, 5};
	int coefs28[] = {-1, -2, -3, -4, -5};
	int degree27 = 4;
	int degree28 = 4;
	p1 = create_polynom_int(coefs27, degree27);
	p2 = create_polynom_int(coefs28, degree28);
	result = NULL;

	error = p1->type->fold_polynoms(p1, p2, &result);

	int expected_coefs14[] = {0, 0, 0, 0, 0};
	expected = create_polynom_int(expected_coefs14, degree27);

	int_array_to_str(coefs27, degree27, poly1_str, sizeof(poly1_str));
	int_array_to_str(coefs28, degree28, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	int_array_to_str(expected_coefs14, degree27, expected_str,
					 sizeof(expected_str));
	polynom_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_int(
		"fold_polynoms_int (полное взаимоуничтожение длинных)",
		!error && compare_polynoms_int(result, expected), input_desc,
		expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	int coefs29[] = {0};
	int coefs30[] = {0};
	int degree29 = 0;
	int degree30 = 0;
	p1 = create_polynom_int(coefs29, degree29);
	p2 = create_polynom_int(coefs30, degree30);
	result = NULL;

	error = p1->type->fold_polynoms(p1, p2, &result);

	int expected_coefs15[] = {0};
	expected = create_polynom_int(expected_coefs15, degree29);

	int_array_to_str(coefs29, degree29, poly1_str, sizeof(poly1_str));
	int_array_to_str(coefs30, degree30, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	int_array_to_str(expected_coefs15, degree29, expected_str,
					 sizeof(expected_str));
	polynom_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_int("fold_polynoms_int (0 + 0)",
						  !error && compare_polynoms_int(result, expected),
						  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);
}

void test_calculate_value_int()
{
	printf(MAGENTA "\n=== Тестирование calculate_value_int ===\n" RESET);

	int coefs1[] = {1, 2, 3};
	int degree1 = 2;
	polynom *p1 = create_polynom_int(coefs1, degree1);
	int x = 2;
	int result;
	int error = p1->type->calculate_value(p1, &x, &result);

	int expected = 1 + 2 * 2 + 3 * 4;

	char input_desc[SIZEBUFFERPOLYNOM];
	char poly_str[SIZEBUFFERPOLYNOM];
	int_array_to_str(coefs1, degree1, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, x = %d", poly_str, x);

	char expected_str[SIZEBUFFERRESULT], actual_str[SIZEBUFFERRESULT];
	snprintf(expected_str, sizeof(expected_str), "%d", expected);
	snprintf(actual_str, sizeof(actual_str), "%d", result);

	print_test_result_int("calculate_value_int (x = 2)",
						  !error && result == expected, input_desc,
						  expected_str, actual_str);

	free_poly(p1);

	int coefs2[] = {5};
	p1 = create_polynom_int(coefs2, 0);
	x = 10;
	error = p1->type->calculate_value(p1, &x, &result);
	expected = 5;

	int_array_to_str(coefs2, 0, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, x = %d", poly_str, x);
	snprintf(expected_str, sizeof(expected_str), "%d", expected);
	snprintf(actual_str, sizeof(actual_str), "%d", result);

	print_test_result_int("calculate_value_int (константа 5)",
						  !error && result == expected, input_desc,
						  expected_str, actual_str);

	free_poly(p1);

	int coefs3[] = {-1, 2, -3};
	p1 = create_polynom_int(coefs3, 2);
	x = -1;
	error = p1->type->calculate_value(p1, &x, &result);
	expected = -1 + 2 * (-1) - 3 * 1;

	int_array_to_str(coefs3, 2, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, x = %d", poly_str, x);
	snprintf(expected_str, sizeof(expected_str), "%d", expected);
	snprintf(actual_str, sizeof(actual_str), "%d", result);

	print_test_result_int("calculate_value_int (x = -1)",
						  !error && result == expected, input_desc,
						  expected_str, actual_str);

	free_poly(p1);

	int coefs4[] = {0, 0, 0, 0, 1};
	int degree4 = 4;
	p1 = create_polynom_int(coefs4, degree4);
	x = 2;
	error = p1->type->calculate_value(p1, &x, &result);
	expected = 16;

	int_array_to_str(coefs4, degree4, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, x = %d", poly_str, x);
	snprintf(expected_str, sizeof(expected_str), "%d", expected);
	snprintf(actual_str, sizeof(actual_str), "%d", result);

	print_test_result_int("calculate_value_int (x^4 при x=2)",
						  !error && result == expected, input_desc,
						  expected_str, actual_str);

	free_poly(p1);

	int coefs5[] = {1, 1, 1, 1, 1};
	int degree5 = 4;
	p1 = create_polynom_int(coefs5, degree5);
	x = 1;
	error = p1->type->calculate_value(p1, &x, &result);
	expected = 5;

	int_array_to_str(coefs5, degree5, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, x = %d", poly_str, x);
	snprintf(expected_str, sizeof(expected_str), "%d", expected);
	snprintf(actual_str, sizeof(actual_str), "%d", result);

	print_test_result_int("calculate_value_int (1+x+x^2+x^3+x^4 при x=1)",
						  !error && result == expected, input_desc,
						  expected_str, actual_str);

	free_poly(p1);

	int coefs6[] = {1, -1, 1, -1};
	int degree6 = 3;
	p1 = create_polynom_int(coefs6, degree6);
	x = -1;
	error = p1->type->calculate_value(p1, &x, &result);
	expected = 1 - (-1) + 1 - (-1);

	int_array_to_str(coefs6, degree6, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, x = %d", poly_str, x);
	snprintf(expected_str, sizeof(expected_str), "%d", expected);
	snprintf(actual_str, sizeof(actual_str), "%d", result);

	print_test_result_int("calculate_value_int (знакочередующийся при x=-1)",
						  !error && result == expected, input_desc,
						  expected_str, actual_str);

	free_poly(p1);

	int coefs7[] = {0};
	p1 = create_polynom_int(coefs7, 0);
	x = 999;
	error = p1->type->calculate_value(p1, &x, &result);
	expected = 0;

	int_array_to_str(coefs7, 0, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, x = %d", poly_str, x);
	snprintf(expected_str, sizeof(expected_str), "%d", expected);
	snprintf(actual_str, sizeof(actual_str), "%d", result);

	print_test_result_int("calculate_value_int (нулевой полином)",
						  !error && result == expected, input_desc,
						  expected_str, actual_str);

	free_poly(p1);

	int coefs8[] = {2, 0, 3, 0, 0, 1};
	int degree8 = 5;
	p1 = create_polynom_int(coefs8, degree8);
	x = 2;
	error = p1->type->calculate_value(p1, &x, &result);
	expected = 2 + 3 * 4 + 1 * 32;

	int_array_to_str(coefs8, degree8, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, x = %d", poly_str, x);
	snprintf(expected_str, sizeof(expected_str), "%d", expected);
	snprintf(actual_str, sizeof(actual_str), "%d", result);

	print_test_result_int("calculate_value_int (разреженный полином)",
						  !error && result == expected, input_desc,
						  expected_str, actual_str);

	free_poly(p1);

	int coefs9[] = {0, 1, 0, 2, 0, 0, 3};
	int degree9 = 6;
	p1 = create_polynom_int(coefs9, degree9);
	x = 1;
	error = p1->type->calculate_value(p1, &x, &result);
	expected = 1 + 2 + 3;

	int_array_to_str(coefs9, degree9, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, x = %d", poly_str, x);
	snprintf(expected_str, sizeof(expected_str), "%d", expected);
	snprintf(actual_str, sizeof(actual_str), "%d", result);

	print_test_result_int("calculate_value_int (разреженный при x=1)",
						  !error && result == expected, input_desc,
						  expected_str, actual_str);

	free_poly(p1);

	int coefs10[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
	int degree10 = 9;
	p1 = create_polynom_int(coefs10, degree10);
	x = 0;
	error = p1->type->calculate_value(p1, &x, &result);
	expected = 1;

	int_array_to_str(coefs10, degree10, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, x = %d", poly_str, x);
	snprintf(expected_str, sizeof(expected_str), "%d", expected);
	snprintf(actual_str, sizeof(actual_str), "%d", result);

	print_test_result_int("calculate_value_int (длинный полином при x=0)",
						  !error && result == expected, input_desc,
						  expected_str, actual_str);

	free_poly(p1);

	int coefs11[] = {1, -2, 4, -8, 16};
	int degree11 = 4;
	p1 = create_polynom_int(coefs11, degree11);
	x = -2;
	error = p1->type->calculate_value(p1, &x, &result);
	expected = 1 - 2 * (-2) + 4 * 4 - 8 * (-8) + 16 * 16;

	int_array_to_str(coefs11, degree11, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, x = %d", poly_str, x);
	snprintf(expected_str, sizeof(expected_str), "%d", expected);
	snprintf(actual_str, sizeof(actual_str), "%d", result);

	print_test_result_int("calculate_value_int (степени двойки при x=-2)",
						  !error && result == expected, input_desc,
						  expected_str, actual_str);

	free_poly(p1);

	int coefs12[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1};
	int degree12 = 10;
	p1 = create_polynom_int(coefs12, degree12);
	x = 1;
	error = p1->type->calculate_value(p1, &x, &result);
	expected = 1;

	int_array_to_str(coefs12, degree12, poly_str, sizeof(poly_str));
	snprintf(input_desc, sizeof(input_desc), "полином %s, x = %d", poly_str, x);
	snprintf(expected_str, sizeof(expected_str), "%d", expected);
	snprintf(actual_str, sizeof(actual_str), "%d", result);

	print_test_result_int("calculate_value_int (x^10 при x=1)",
						  !error && result == expected, input_desc,
						  expected_str, actual_str);

	free_poly(p1);
}

void test_multiply_polynoms_int()
{
	printf(MAGENTA "\n=== Тестирование multiply_polynoms_int ===\n" RESET);

	int coefs1[] = {1, 1};
	int coefs2[] = {1, 1};
	int degree1 = 1;
	polynom *p1 = create_polynom_int(coefs1, degree1);
	polynom *p2 = create_polynom_int(coefs2, degree1);
	polynom *result = NULL;

	int error = p1->type->multiply_polynoms(p1, p2, &result);

	int expected_coefs[] = {1, 2, 1};
	int degree_exp = 2;
	polynom *expected = create_polynom_int(expected_coefs, degree_exp);

	char input_desc[SIZEBUFFERPOLYNOM];
	char poly1_str[SIZEBUFFERPOLYNOM], poly2_str[SIZEBUFFERPOLYNOM];
	int_array_to_str(coefs1, degree1, poly1_str, sizeof(poly1_str));
	int_array_to_str(coefs2, degree1, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);

	char expected_str[SIZEBUFFERPOLYNOM];
	int_array_to_str(expected_coefs, degree_exp, expected_str,
					 sizeof(expected_str));

	char actual_str[SIZEBUFFERPOLYNOM];
	polynom_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_int("multiply_polynoms_int (1+x)*(1+x)",
						  !error && compare_polynoms_int(result, expected),
						  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	int coefs3[] = {1, 2};
	int coefs4[] = {3, 4};
	p1 = create_polynom_int(coefs3, degree1);
	p2 = create_polynom_int(coefs4, degree1);
	result = NULL;

	error = p1->type->multiply_polynoms(p1, p2, &result);

	int expected_coefs2[] = {3, 10, 8};
	expected = create_polynom_int(expected_coefs2, degree_exp);

	int_array_to_str(coefs3, degree1, poly1_str, sizeof(poly1_str));
	int_array_to_str(coefs4, degree1, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	int_array_to_str(expected_coefs2, degree_exp, expected_str,
					 sizeof(expected_str));
	polynom_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_int("multiply_polynoms_int (1+2x)*(3+4x)",
						  !error && compare_polynoms_int(result, expected),
						  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	int coefs5[] = {5};
	int coefs6[] = {1, 2, 3};
	int degree5 = 0;
	int degree6 = 2;
	p1 = create_polynom_int(coefs5, degree5);
	p2 = create_polynom_int(coefs6, degree6);
	result = NULL;

	error = p1->type->multiply_polynoms(p1, p2, &result);

	int expected_coefs3[] = {5, 10, 15};
	expected = create_polynom_int(expected_coefs3, degree6);

	int_array_to_str(coefs5, degree5, poly1_str, sizeof(poly1_str));
	int_array_to_str(coefs6, degree6, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	int_array_to_str(expected_coefs3, degree6, expected_str,
					 sizeof(expected_str));
	polynom_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_int("multiply_polynoms_int (константа * полином)",
						  !error && compare_polynoms_int(result, expected),
						  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	int coefs7[] = {0, 0, 1};
	int coefs8[] = {0, 1, 0, 2};
	int degree7 = 2;
	int degree8 = 3;
	p1 = create_polynom_int(coefs7, degree7);
	p2 = create_polynom_int(coefs8, degree8);
	result = NULL;

	error = p1->type->multiply_polynoms(p1, p2, &result);

	int expected_coefs4[] = {0, 0, 0, 1, 0, 2};
	int degree_exp4 = 5;
	expected = create_polynom_int(expected_coefs4, degree_exp4);

	int_array_to_str(coefs7, degree7, poly1_str, sizeof(poly1_str));
	int_array_to_str(coefs8, degree8, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	int_array_to_str(expected_coefs4, degree_exp4, expected_str,
					 sizeof(expected_str));
	polynom_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_int("multiply_polynoms_int (x^2)*(x+2x^3)",
						  !error && compare_polynoms_int(result, expected),
						  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	int coefs9[] = {1, 2, 3};
	int coefs10[] = {0};
	int degree9 = 2;
	int degree10 = 0;
	p1 = create_polynom_int(coefs9, degree9);
	p2 = create_polynom_int(coefs10, degree10);
	result = NULL;

	error = p1->type->multiply_polynoms(p1, p2, &result);

	int expected_coefs5[] = {0, 0, 0};
	int degree_exp5 = 2;
	expected = create_polynom_int(expected_coefs5, degree_exp5);

	int_array_to_str(coefs9, degree9, poly1_str, sizeof(poly1_str));
	int_array_to_str(coefs10, degree10, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	int_array_to_str(expected_coefs5, degree_exp5, expected_str,
					 sizeof(expected_str));
	polynom_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_int("multiply_polynoms_int (полином * 0)",
						  !error && compare_polynoms_int(result, expected),
						  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	int coefs11[] = {-1, 1};
	int coefs12[] = {1, 1, 1};
	int degree11 = 1;
	int degree12 = 2;
	p1 = create_polynom_int(coefs11, degree11);
	p2 = create_polynom_int(coefs12, degree12);
	result = NULL;

	error = p1->type->multiply_polynoms(p1, p2, &result);

	int expected_coefs6[] = {-1, 0, 0, 1};
	int degree_exp6 = 3;
	expected = create_polynom_int(expected_coefs6, degree_exp6);

	int_array_to_str(coefs11, degree11, poly1_str, sizeof(poly1_str));
	int_array_to_str(coefs12, degree12, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	int_array_to_str(expected_coefs6, degree_exp6, expected_str,
					 sizeof(expected_str));
	polynom_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_int("multiply_polynoms_int (-1+x)*(1+x+x^2)",
						  !error && compare_polynoms_int(result, expected),
						  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	int coefs13[] = {2, 0, 3};
	int coefs14[] = {1, 0, 0, 4};
	int degree13 = 2;
	int degree14 = 3;
	p1 = create_polynom_int(coefs13, degree13);
	p2 = create_polynom_int(coefs14, degree14);
	result = NULL;

	error = p1->type->multiply_polynoms(p1, p2, &result);

	int expected_coefs7[] = {2, 0, 3, 8, 0, 12};
	int degree_exp7 = 5;
	expected = create_polynom_int(expected_coefs7, degree_exp7);

	int_array_to_str(coefs13, degree13, poly1_str, sizeof(poly1_str));
	int_array_to_str(coefs14, degree14, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "полином1 %s, полином2 %s",
			 poly1_str, poly2_str);
	int_array_to_str(expected_coefs7, degree_exp7, expected_str,
					 sizeof(expected_str));
	polynom_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_int("multiply_polynoms_int (2+3x^2)*(1+4x^3)",
						  !error && compare_polynoms_int(result, expected),
						  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);
}

void test_composition_polynoms_int()
{
	printf(MAGENTA "\n=== Тестирование composition_polynoms_int ===\n" RESET);

	int coefs1[] = {1, 1};
	int coefs2[] = {0, 1};
	int degree1 = 1;
	polynom *p1 = create_polynom_int(coefs1, degree1);
	polynom *p2 = create_polynom_int(coefs2, degree1);
	polynom *result = NULL;

	int error = p1->type->composition_polynoms(p1, p2, &result);

	int expected_coefs[] = {1, 1};
	polynom *expected = create_polynom_int(expected_coefs, degree1);

	char input_desc[SIZEBUFFERPOLYNOM];
	char poly1_str[SIZEBUFFERPOLYNOM], poly2_str[SIZEBUFFERPOLYNOM];
	int_array_to_str(coefs1, degree1, poly1_str, sizeof(poly1_str));
	int_array_to_str(coefs2, degree1, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "P=%s, Q=%s", poly1_str,
			 poly2_str);

	char expected_str[SIZEBUFFERPOLYNOM];
	int_array_to_str(expected_coefs, degree1, expected_str,
					 sizeof(expected_str));

	char actual_str[SIZEBUFFERPOLYNOM];
	polynom_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_int("composition_polynoms_int P(x)=1+x, Q(x)=x",
						  !error && compare_polynoms_int(result, expected),
						  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	int coefs3[] = {0, 0, 1};
	int coefs4[] = {1, 1};
	int degree3 = 2;
	p1 = create_polynom_int(coefs3, degree3);
	p2 = create_polynom_int(coefs4, degree1);
	result = NULL;

	error = p1->type->composition_polynoms(p1, p2, &result);

	int expected_coefs2[] = {1, 2, 1};
	expected = create_polynom_int(expected_coefs2, degree3);

	int_array_to_str(coefs3, degree3, poly1_str, sizeof(poly1_str));
	int_array_to_str(coefs4, degree1, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "P=%s, Q=%s", poly1_str,
			 poly2_str);
	int_array_to_str(expected_coefs2, degree3, expected_str,
					 sizeof(expected_str));
	polynom_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_int("composition_polynoms_int P(x)=x^2, Q(x)=1+x",
						  !error && compare_polynoms_int(result, expected),
						  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	int coefs5[] = {1, 2, 1};
	int coefs6[] = {2};
	int degree5 = 2;
	int degree6 = 0;
	p1 = create_polynom_int(coefs5, degree5);
	p2 = create_polynom_int(coefs6, degree6);
	result = NULL;

	error = p1->type->composition_polynoms(p1, p2, &result);

	int expected_coefs3[] = {9};
	expected = create_polynom_int(expected_coefs3, degree6);

	int_array_to_str(coefs5, degree5, poly1_str, sizeof(poly1_str));
	int_array_to_str(coefs6, degree6, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "P=%s, Q=%s", poly1_str,
			 poly2_str);
	int_array_to_str(expected_coefs3, degree6, expected_str,
					 sizeof(expected_str));
	polynom_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_int("composition_polynoms_int P(x)=1+2x+x^2, Q(x)=2",
						  !error && compare_polynoms_int(result, expected),
						  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	int coefs7[] = {1, 1};
	int coefs8[] = {2, 3};
	int degree7 = 1;
	int degree8 = 1;
	p1 = create_polynom_int(coefs7, degree7);
	p2 = create_polynom_int(coefs8, degree8);
	result = NULL;

	error = p1->type->composition_polynoms(p1, p2, &result);

	int expected_coefs4[] = {3, 3};
	expected = create_polynom_int(expected_coefs4, degree7);

	int_array_to_str(coefs7, degree7, poly1_str, sizeof(poly1_str));
	int_array_to_str(coefs8, degree8, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "P=%s, Q=%s", poly1_str,
			 poly2_str);
	int_array_to_str(expected_coefs4, degree7, expected_str,
					 sizeof(expected_str));
	polynom_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_int("composition_polynoms_int P(x)=1+x, Q(x)=2+3x",
						  !error && compare_polynoms_int(result, expected),
						  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	int coefs9[] = {0, 1, 0, 2};
	int coefs10[] = {0, 1};
	int degree9 = 3;
	int degree10 = 1;
	p1 = create_polynom_int(coefs9, degree9);
	p2 = create_polynom_int(coefs10, degree10);
	result = NULL;

	error = p1->type->composition_polynoms(p1, p2, &result);

	int expected_coefs5[] = {0, 1, 0, 2};
	expected = create_polynom_int(expected_coefs5, degree9);

	int_array_to_str(coefs9, degree9, poly1_str, sizeof(poly1_str));
	int_array_to_str(coefs10, degree10, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "P=%s, Q=%s", poly1_str,
			 poly2_str);
	int_array_to_str(expected_coefs5, degree9, expected_str,
					 sizeof(expected_str));
	polynom_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_int("composition_polynoms_int P(x)=x+2x^3, Q(x)=x",
						  !error && compare_polynoms_int(result, expected),
						  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	int coefs11[] = {2, 0, 3};
	int coefs12[] = {1, 2};
	int degree11 = 2;
	int degree12 = 1;
	p1 = create_polynom_int(coefs11, degree11);
	p2 = create_polynom_int(coefs12, degree12);
	result = NULL;

	error = p1->type->composition_polynoms(p1, p2, &result);

	int expected_coefs6[] = {5, 12, 12};
	int degree_exp6 = 2;
	expected = create_polynom_int(expected_coefs6, degree_exp6);

	int_array_to_str(coefs11, degree11, poly1_str, sizeof(poly1_str));
	int_array_to_str(coefs12, degree12, poly2_str, sizeof(poly2_str));
	snprintf(input_desc, sizeof(input_desc), "P=%s, Q=%s", poly1_str,
			 poly2_str);
	int_array_to_str(expected_coefs6, degree_exp6, expected_str,
					 sizeof(expected_str));
	polynom_to_str(result, actual_str, sizeof(actual_str));

	print_test_result_int("composition_polynoms_int P(x)=2+3x^2, Q(x)=1+2x",
						  !error && compare_polynoms_int(result, expected),
						  input_desc, expected_str, actual_str);

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);
}

void run_int_tests(void)
{
	printf(MAGENTA "\n=== ТЕСТИРОВАНИЕ int_poly ===\n" RESET);

	test_len_poly_int();
	test_multiplication_int();
	test_fold_polynoms_int();
	test_calculate_value_int();
	test_multiply_polynoms_int();
	test_composition_polynoms_int();
}