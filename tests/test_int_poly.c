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

int tests_passed = 0;
int tests_failed = 0;
int total_tests = 0;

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

int compare_polynoms(polynom *p1, polynom *p2)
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

void print_polynom_for_test(polynom *head)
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

void print_test_result(const char *test_name, int passed,
					   const char *input_desc, const char *expected,
					   const char *actual)
{
	total_tests++;
	if (passed) {
		tests_passed++;
		printf("%s: " GREEN "УСПЕШНО\n" RESET, test_name);
	} else {
		tests_failed++;
		printf("%s: " RED "ОШИБКА\n" RESET, test_name);
		printf("  Входные данные: %s\n" RESET, input_desc);
		printf("  Ожидалось: %s\n" RESET, expected);
		printf("  Получено: %s\n" RESET, actual);
	}
}

void test_len_poly()
{
	printf(MAGENTA "\n=== Тестирование len_poly ===\n" RESET);

	int result = len_poly(NULL);
	print_test_result("len_poly(NULL)", result == -1, "NULL", "-1",
					  result == -1 ? "-1" : "другое значение");

	int coefs1[] = {5};
	polynom *p1 = create_polynom_int(coefs1, 0);
	result = len_poly(p1);
	char expected[SIZEBUFFERRESULT], actual[SIZEBUFFERRESULT];
	sprintf(expected, "%d", 1);
	sprintf(actual, "%d", result);
	print_test_result("len_poly(полином степени 0)", result == 1, "полином [5]",
					  expected, actual);
	free_poly(p1);

	int coefs2[] = {1, 2, 3, 4};
	polynom *p2 = create_polynom_int(coefs2, 3);
	result = len_poly(p2);
	sprintf(expected, "%d", 4);
	sprintf(actual, "%d", result);
	print_test_result("len_poly(полином степени 3)", result == 4,
					  "полином [1, 2, 3, 4]", expected, actual);
	free_poly(p2);
}

void test_multiplication_int()
{
	printf(MAGENTA "\n=== Тестирование multiplication_int ===\n" RESET);

	int coefs1[] = {1, 2, 3};
	polynom *p1 = create_polynom_int(coefs1, 2);
	polynom *result = NULL;
	int multiplier = 2;
	int error = p1->type->multiplication(p1, &multiplier, &result);

	int expected_coefs[] = {2, 4, 6};
	polynom *expected = create_polynom_int(expected_coefs, 2);

	char input_desc[SIZEBUFFERPOLYNOM];
	sprintf(input_desc, "полином [1, 2, 3], множитель %d", multiplier);

	char expected_str[SIZEBUFFERPOLYNOM], actual_str[SIZEBUFFERPOLYNOM];
	print_polynom_for_test(expected);
	sprintf(expected_str, "[2, 4, 6]");

	if (result) {
		sprintf(actual_str, "[");
		polynom *temp = result;
		int degree = len_poly(result) - 1;
		for (int i = 0; i <= degree; i++) {
			polynom *t = result;
			for (int j = 0; j < i; j++)
				t = t->next;
			char num[16];
			sprintf(num, "%d", *(int *)t->coef);
			strcat(actual_str, num);
			if (i < degree)
				strcat(actual_str, ", ");
		}
		strcat(actual_str, "]");
	} else {
		strcpy(actual_str, "NULL");
	}

	print_test_result("multiplication_int (умножение на 2)",
					  !error && compare_polynoms(result, expected), input_desc,
					  expected_str, actual_str);

	free_poly(p1);
	free_poly(expected);
	free_poly(result);

	int coefs2[] = {5, -3, 2};
	polynom *p2 = create_polynom_int(coefs2, 2);
	result = NULL;
	multiplier = 0;
	error = p1->type->multiplication(p2, &multiplier, &result);

	int expected_coefs2[] = {0, 0, 0};
	expected = create_polynom_int(expected_coefs2, 2);

	sprintf(input_desc, "полином [5, -3, 2], множитель 0");

	print_test_result("multiplication_int (умножение на 0)",
					  !error && compare_polynoms(result, expected), input_desc,
					  "[0, 0, 0]", actual_str);

	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	int coefs3[] = {1, -2, 3, -4};
	polynom *p3 = create_polynom_int(coefs3, 3);
	result = NULL;
	multiplier = -1;
	error = p1->type->multiplication(p3, &multiplier, &result);

	int expected_coefs3[] = {-1, 2, -3, 4};
	expected = create_polynom_int(expected_coefs3, 3);

	sprintf(input_desc, "полином [1, -2, 3, -4], множитель -1");
	sprintf(expected_str, "[-1, 2, -3, 4]");

	print_test_result("multiplication_int (умножение на -1)",
					  !error && compare_polynoms(result, expected), input_desc,
					  expected_str, actual_str);

	free_poly(p3);
	free_poly(expected);
	free_poly(result);
}

void test_fold_polynoms_int()
{
	printf(MAGENTA "\n=== Тестирование fold_polynoms_int ===\n" RESET);

	int coefs1[] = {1, 2, 3};
	int coefs2[] = {4, 5, 6};
	polynom *p1 = create_polynom_int(coefs1, 2);
	polynom *p2 = create_polynom_int(coefs2, 2);
	polynom *result = NULL;

	int error = p1->type->fold_polynoms(p1, p2, &result);

	int expected_coefs[] = {5, 7, 9};
	polynom *expected = create_polynom_int(expected_coefs, 2);

	char input_desc[SIZEBUFFERPOLYNOM];
	sprintf(input_desc, "полином1 [1, 2, 3], полином2 [4, 5, 6]");

	char expected_str[SIZEBUFFERPOLYNOM], actual_str[SIZEBUFFERPOLYNOM];
	strcpy(expected_str, "[5, 7, 9]");

	print_test_result("fold_polynoms_int (одинаковая степень)",
					  !error && compare_polynoms(result, expected), input_desc,
					  expected_str, "[5, 7, 9]");

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	int coefs3[] = {1, 2};
	int coefs4[] = {3, 4, 5, 6};
	p1 = create_polynom_int(coefs3, 1);
	p2 = create_polynom_int(coefs4, 3);
	result = NULL;

	error = p1->type->fold_polynoms(p1, p2, &result);

	int expected_coefs2[] = {4, 6, 5, 6};
	expected = create_polynom_int(expected_coefs2, 3);

	sprintf(input_desc, "полином1 [1, 2], полином2 [3, 4, 5, 6]");
	strcpy(expected_str, "[4, 6, 5, 6]");

	print_test_result("fold_polynoms_int (разная степень)",
					  !error && compare_polynoms(result, expected), input_desc,
					  expected_str, "[4, 6, 5, 6]");

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	int coefs5[] = {1, -2, 3};
	int coefs6[] = {-1, 2, -3};
	p1 = create_polynom_int(coefs5, 2);
	p2 = create_polynom_int(coefs6, 2);
	result = NULL;

	error = p1->type->fold_polynoms(p1, p2, &result);

	int expected_coefs3[] = {0, 0, 0};
	expected = create_polynom_int(expected_coefs3, 2);

	sprintf(input_desc, "полином1 [1, -2, 3], полином2 [-1, 2, -3]");
	strcpy(expected_str, "[0, 0, 0]");

	print_test_result("fold_polynoms_int (отрицательные коэффициенты)",
					  !error && compare_polynoms(result, expected), input_desc,
					  expected_str, "[0, 0, 0]");

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);
}

void test_calculate_value_int()
{
	printf(MAGENTA "\n=== Тестирование calculate_value_int ===\n" RESET);

	int coefs1[] = {1, 2, 3};
	polynom *p1 = create_polynom_int(coefs1, 2);
	int x = 2;
	int result;
	int error = p1->type->calculate_value(p1, &x, &result);

	int expected = 1 + 2 * 2 + 3 * 4;

	char input_desc[SIZEBUFFERPOLYNOM];
	sprintf(input_desc, "полином [1, 2, 3], x = %d", x);

	char expected_str[SIZEBUFFERRESULT], actual_str[SIZEBUFFERRESULT];
	sprintf(expected_str, "%d", expected);
	sprintf(actual_str, "%d", result);

	print_test_result("calculate_value_int (x = 2)",
					  !error && result == expected, input_desc, expected_str,
					  actual_str);

	free_poly(p1);

	int coefs2[] = {5};
	p1 = create_polynom_int(coefs2, 0);
	x = 10;
	error = p1->type->calculate_value(p1, &x, &result);
	expected = 5;

	sprintf(input_desc, "полином [5], x = %d", x);
	sprintf(expected_str, "%d", expected);
	sprintf(actual_str, "%d", result);

	print_test_result("calculate_value_int (константа)",
					  !error && result == expected, input_desc, expected_str,
					  actual_str);

	free_poly(p1);

	int coefs3[] = {-1, 2, -3};
	p1 = create_polynom_int(coefs3, 2);
	x = -1;
	error = p1->type->calculate_value(p1, &x, &result);
	expected = -1 + 2 * (-1) - 3 * 1;

	sprintf(input_desc, "полином [-1, 2, -3], x = %d", x);
	sprintf(expected_str, "%d", expected);
	sprintf(actual_str, "%d", result);

	print_test_result("calculate_value_int (x = -1)",
					  !error && result == expected, input_desc, expected_str,
					  actual_str);

	free_poly(p1);
}

void test_multiply_polynoms_int()
{
	printf(MAGENTA "\n=== Тестирование multiply_polynoms_int ===\n" RESET);

	int coefs1[] = {1, 1};
	int coefs2[] = {1, 1};
	polynom *p1 = create_polynom_int(coefs1, 1);
	polynom *p2 = create_polynom_int(coefs2, 1);
	polynom *result = NULL;

	int error = p1->type->multiply_polynoms(p1, p2, &result);

	int expected_coefs[] = {1, 2, 1};
	polynom *expected = create_polynom_int(expected_coefs, 2);

	char input_desc[SIZEBUFFERPOLYNOM];
	sprintf(input_desc, "полином1 [1, 1], полином2 [1, 1]");

	print_test_result("multiply_polynoms_int (1+x)*(1+x)",
					  !error && compare_polynoms(result, expected), input_desc,
					  "[1, 2, 1]", "[1, 2, 1]");

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	int coefs3[] = {1, 2};
	int coefs4[] = {3, 4};
	p1 = create_polynom_int(coefs3, 1);
	p2 = create_polynom_int(coefs4, 1);
	result = NULL;

	error = p1->type->multiply_polynoms(p1, p2, &result);

	int expected_coefs2[] = {3, 10, 8};
	expected = create_polynom_int(expected_coefs2, 2);

	sprintf(input_desc, "полином1 [1, 2], полином2 [3, 4]");

	print_test_result("multiply_polynoms_int (1+2x)*(3+4x)",
					  !error && compare_polynoms(result, expected), input_desc,
					  "[3, 10, 8]", "[3, 10, 8]");

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	int coefs5[] = {5};
	int coefs6[] = {1, 2, 3};
	p1 = create_polynom_int(coefs5, 0);
	p2 = create_polynom_int(coefs6, 2);
	result = NULL;

	error = p1->type->multiply_polynoms(p1, p2, &result);

	int expected_coefs3[] = {5, 10, 15};
	expected = create_polynom_int(expected_coefs3, 2);

	sprintf(input_desc, "полином1 [5], полином2 [1, 2, 3]");

	print_test_result("multiply_polynoms_int (константа * полином)",
					  !error && compare_polynoms(result, expected), input_desc,
					  "[5, 10, 15]", "[5, 10, 15]");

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
	polynom *p1 = create_polynom_int(coefs1, 1);
	polynom *p2 = create_polynom_int(coefs2, 1);
	polynom *result = NULL;

	int error = p1->type->composition_polynoms(p1, p2, &result);

	int expected_coefs[] = {1, 1};
	polynom *expected = create_polynom_int(expected_coefs, 1);

	char input_desc[SIZEBUFFERPOLYNOM];
	sprintf(input_desc, "P=[1, 1], Q=[0, 1]");

	print_test_result("composition_polynoms_int P(x)=1+x, Q(x)=x",
					  !error && compare_polynoms(result, expected), input_desc,
					  "[1, 1]", "[1, 1]");

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	int coefs3[] = {0, 0, 1};
	int coefs4[] = {1, 1};
	p1 = create_polynom_int(coefs3, 2);
	p2 = create_polynom_int(coefs4, 1);
	result = NULL;

	error = p1->type->composition_polynoms(p1, p2, &result);

	int expected_coefs2[] = {1, 2, 1};
	expected = create_polynom_int(expected_coefs2, 2);

	sprintf(input_desc, "P=[0, 0, 1], Q=[1, 1]");

	print_test_result("composition_polynoms_int P(x)=x^2, Q(x)=1+x",
					  !error && compare_polynoms(result, expected), input_desc,
					  "[1, 2, 1]", "[1, 2, 1]");

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);

	int coefs5[] = {1, 2, 1};
	int coefs6[] = {2};
	p1 = create_polynom_int(coefs5, 2);
	p2 = create_polynom_int(coefs6, 0);
	result = NULL;

	error = p1->type->composition_polynoms(p1, p2, &result);

	int expected_coefs3[] = {9};
	expected = create_polynom_int(expected_coefs3, 0);

	sprintf(input_desc, "P=[1, 2, 1], Q=[2]");

	print_test_result("composition_polynoms_int P(x)=1+2x+x^2, Q(x)=2",
					  !error && compare_polynoms(result, expected), input_desc,
					  "[9]", "[9]");

	free_poly(p1);
	free_poly(p2);
	free_poly(expected);
	free_poly(result);
}

int main()
{
	int success = 0;
	if (total_tests > 0) {
		success = tests_passed * 100 / total_tests;
	}
	printf("========================================\n" RESET);
	printf("    ТЕСТИРОВАНИЕ ФУНКЦИЙ int_poly.c\n" RESET);
	printf("========================================\n" RESET);

	test_len_poly();
	test_multiplication_int();
	test_fold_polynoms_int();
	test_calculate_value_int();
	test_multiply_polynoms_int();
	test_composition_polynoms_int();

	if (total_tests > 0) {
		success = tests_passed * 100 / total_tests;
	}

	printf(YELLOW "\n==========================================\n" RESET);
	printf(BLUE "           РЕЗУЛЬТАТЫ ТЕСТИРОВАНИЯ\n\n" RESET RESET);
	printf(CYAN " Всего тестов: %d\n" RESET RESET, total_tests);
	printf(GREEN "Успешно пройдено: %d\n" RESET RESET, tests_passed);
	if (success == 100) {
		printf(GREEN "Провалено: %d\n" RESET, tests_failed);
		printf("Успешность: %d%%\n" RESET RESET, success);
	}

	else {
		printf(RED "Провалено: %d\n" RESET RESET, tests_failed);
		printf(YELLOW "Успешность: %d%%\n" RESET RESET, success);
	}
	printf(YELLOW "==========================================\n" RESET RESET);

	return tests_failed > 0 ? 1 : 0;
}