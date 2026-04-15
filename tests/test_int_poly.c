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
#define SIZEBUFFERPOLYNOM 256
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

	print_test_result_int("fold_polynoms_int (разная степень)",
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

	print_test_result_int("fold_polynoms_int (отрицательные коэффициенты)",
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

	print_test_result_int("calculate_value_int (константа)",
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