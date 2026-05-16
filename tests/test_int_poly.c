#include "polynomial.h"
#include <stdio.h>
#include <string.h>

#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN "\033[36m"
#define RESET "\033[0m"

#define SIZEBUFFERPOLYNOM 1024

extern int tests_passed;
extern int tests_failed;
extern int total_tests;

static void polynom_to_str(polynom *p, char *out, size_t out_size)
{
	if (!p) {
		snprintf(out, out_size, "NULL");
		return;
	}
	out[0] = '\0';
	strncat(out, "[", out_size - strlen(out) - 1);
	int degree = len_poly(p) - 1;
	for (int i = 0; i <= degree; i++) {
		int *coeff = (int *)polynomial_get(p, i);
		char num[32];
		snprintf(num, sizeof(num), "%d", coeff ? *coeff : 0);
		strncat(out, num, out_size - strlen(out) - 1);
		if (i < degree)
			strncat(out, ", ", out_size - strlen(out) - 1);
	}
	strncat(out, "]", out_size - strlen(out) - 1);
}

static int compare_polynoms_int(polynom *p1, polynom *p2)
{
	if (!p1 && !p2)
		return 1;
	if (!p1 || !p2)
		return 0;
	int len1 = len_poly(p1);
	int len2 = len_poly(p2);
	if (len1 != len2)
		return 0;
	for (int i = 0; i < len1; i++) {
		int *coeff1 = (int *)polynomial_get(p1, i);
		int *coeff2 = (int *)polynomial_get(p2, i);
		if (!coeff1 || !coeff2)
			return 0;
		if (*coeff1 != *coeff2)
			return 0;
	}
	return 1;
}

static polynom *create_polynom_int(int *coefs, int degree)
{
	const Typeinfo *type = get_typeinfo_int();
	polynom *p = create_polynomial((Typeinfo *)type);
	if (!p)
		return NULL;
	for (int i = 0; i <= degree; i++) {
		int *coeff = (int *)malloc(sizeof(int));
		if (!coeff) {
			free_poly(p);
			return NULL;
		}
		*coeff = coefs[i];
		if (polynomial_append(p, coeff)) {
			free(coeff);
			free_poly(p);
			return NULL;
		}
	}
	return p;
}

static void free_polynom(polynom *p) { free_poly(p); }

static int assert_polynoms_equal(polynom *expected, polynom *actual,
								 const char *test_name, int test_num)
{
	total_tests++;
	if (compare_polynoms_int(expected, actual)) {
		tests_passed++;
		return 0;
	}
	tests_failed++;
	char exp_str[SIZEBUFFERPOLYNOM], act_str[SIZEBUFFERPOLYNOM];
	polynom_to_str(expected, exp_str, sizeof(exp_str));
	polynom_to_str(actual, act_str, sizeof(act_str));
	printf("%s_%d: " RED "ОШИБКА\n" RESET, test_name, test_num);
	printf("  Ожидалось: %s\n", exp_str);
	printf("  Получено: %s\n\n", act_str);
	return 1;
}

static int assert_value_equal(int expected, int actual, const char *test_name,
							  int test_num)
{
	total_tests++;
	if (expected == actual) {
		tests_passed++;
		return 0;
	}
	tests_failed++;
	printf("%s_%d: " RED "ОШИБКА\n" RESET, test_name, test_num);
	printf("  Ожидалось: %d\n", expected);
	printf("  Получено: %d\n\n", actual);
	return 1;
}

static int assert_len_equal(int expected, int actual, const char *test_name,
							int test_num)
{
	total_tests++;
	if (expected == actual) {
		tests_passed++;
		return 0;
	}
	tests_failed++;
	printf("%s_%d: " RED "ОШИБКА\n" RESET, test_name, test_num);
	printf("  Ожидалось: %d\n", expected);
	printf("  Получено: %d\n\n", actual);
	return 1;
}

int test_len_poly_int(void)
{
	printf(MAGENTA "\n=== Тестирование len_poly ===\n" RESET);
	int failed = 0;
	int test_num = 0;

	typedef struct {
		int *coefs;
		int degree;
		int expected;
	} len_test_case_t;

	int c1[] = {5};
	int c2[] = {1, 2, 3, 4};
	int c3[] = {0};
	int c4[] = {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 5};
	int c5[] = {1,	2,	3,	4,	5,	6,	7,	8,	9,	10,
				11, 12, 13, 14, 15, 16, 17, 18, 19, 20};
	int c6[] = {0, 0, 0, 0, 0};

	len_test_case_t cases[] = {{NULL, -1, -1}, {c1, 0, 1},	 {c2, 3, 4},
							   {c3, 0, 1},	   {c4, 19, 20}, {c5, 19, 20},
							   {c6, 4, 5}};
	int num_cases = sizeof(cases) / sizeof(cases[0]);

	for (int i = 0; i < num_cases; i++) {
		test_num++;
		polynom *p = NULL;
		if (cases[i].coefs)
			p = create_polynom_int(cases[i].coefs, cases[i].degree);
		int actual = len_poly(p);
		failed += assert_len_equal(cases[i].expected, actual,
								   "test_len_poly_int", test_num);
		if (p)
			free_polynom(p);
	}
	return failed;
}

int test_multiplication_int(void)
{
	printf(MAGENTA "\n=== Тестирование multiplication_int ===\n" RESET);
	int failed = 0;
	int test_num = 0;

	typedef struct {
		int *coefs;
		int degree;
		int multiplier;
		int *expected_coefs;
		int expected_degree;
	} mul_test_case_t;

	int c1[] = {1, 2, 3};
	int e1[] = {2, 4, 6};
	int c2[] = {5, -3, 2};
	int e2[] = {0, 0, 0};
	int c3[] = {1, -2, 3, -4};
	int e3[] = {-1, 2, -3, 4};
	int c4[] = {0, 0, 0};
	int e4[] = {0, 0, 0};
	int c5[] = {1};
	int e5[] = {-5};
	int c6[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
	int e6[] = {2, 4, 6, 8, 10, 12, 14, 16, 18, 20};
	int c7[] = {-1, -2, -3};
	int e7[] = {-3, -6, -9};
	int c8[] = {100};
	int e8[] = {0};
	int c9[] = {0, 1};
	int e9[] = {0, 3};
	int c10[] = {12345, -6789};
	int e10[] = {0, 0};

	mul_test_case_t cases[] = {{c1, 2, 2, e1, 2},  {c2, 2, 0, e2, 2},
							   {c3, 3, -1, e3, 3}, {c4, 2, 10, e4, 2},
							   {c5, 0, -5, e5, 0}, {c6, 9, 2, e6, 9},
							   {c7, 2, 3, e7, 2},  {c8, 0, 0, e8, 0},
							   {c9, 1, 3, e9, 1},  {c10, 1, 0, e10, 1}};
	int num_cases = sizeof(cases) / sizeof(cases[0]);

	for (int i = 0; i < num_cases; i++) {
		test_num++;
		polynom *p = create_polynom_int(cases[i].coefs, cases[i].degree);
		polynom *expected = create_polynom_int(cases[i].expected_coefs,
											   cases[i].expected_degree);
		polynom *result = NULL;
		int error = p->type->multiplication(p, &cases[i].multiplier, &result);
		if (!error) {
			failed += assert_polynoms_equal(
				expected, result, "test_multiplication_int", test_num);
		} else {
			total_tests++;
			tests_failed++;
			failed++;
			printf("test_multiplication_int_%d: " RED
				   "ОШИБКА (ошибка выполнения)\n" RESET,
				   test_num);
			printf("\n");
		}
		free_polynom(p);
		free_polynom(expected);
		if (result)
			free_polynom(result);
	}
	return failed;
}

int test_fold_polynoms_int(void)
{
	printf(MAGENTA "\n=== Тестирование fold_polynoms_int ===\n" RESET);
	int failed = 0;
	int test_num = 0;

	typedef struct {
		int *coefs1;
		int deg1;
		int *coefs2;
		int deg2;
		int *expected_coefs;
		int exp_deg;
	} fold_test_case_t;

	int a1[] = {1, 2, 3};
	int b1[] = {4, 5, 6};
	int e1[] = {5, 7, 9};
	int a2[] = {1, 2};
	int b2[] = {3, 4, 5, 6};
	int e2[] = {4, 6, 5, 6};
	int a3[] = {1, -2, 3};
	int b3[] = {-1, 2, -3};
	int e3[] = {0, 0, 0};
	int a4[] = {0, 0, 0};
	int b4[] = {1, 2, 3, 4, 5};
	int e4[] = {1, 2, 3, 4, 5};
	int a5[] = {1, 2, 3};
	int b5[] = {0, 0, 0, 0};
	int e5[] = {1, 2, 3, 0};
	int a6[] = {5};
	int b6[] = {-5};
	int e6[] = {0};
	int a7[] = {10, 20, 30, 40, 50};
	int b7[] = {1, 2, 3};
	int e7[] = {11, 22, 33, 40, 50};
	int a8[] = {1, 0, 2, 0, 3};
	int b8[] = {0, 1, 0, 2};
	int e8[] = {1, 1, 2, 2, 3};
	int a9[] = {-1, -2, -3};
	int b9[] = {-4, -5, -6};
	int e9[] = {-5, -7, -9};
	int a10[] = {2, 0, 1};
	int b10[] = {5};
	int e10[] = {7, 0, 1};
	int a11[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
	int b11[] = {10, 9, 8, 7, 6, 5, 4, 3, 2, 1};
	int e11[] = {11, 11, 11, 11, 11, 11, 11, 11, 11, 11};
	int a12[] = {1, -1, 1, -1, 1};
	int b12[] = {1, 1, 1, 1, 1};
	int e12[] = {2, 0, 2, 0, 2};
	int a13[] = {100, 0, 200};
	int b13[] = {0, 300, 0, 400};
	int e13[] = {100, 300, 200, 400};
	int a14[] = {1, 2, 3, 4, 5};
	int b14[] = {-1, -2, -3, -4, -5};
	int e14[] = {0, 0, 0, 0, 0};
	int a15[] = {0};
	int b15[] = {0};
	int e15[] = {0};
	int a16[] = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1};
	int b16[] = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1};
	int e16[] = {2, 2, 2, 2, 2, 2, 2, 2, 2, 2};
	int a17[] = {999};
	int b17[] = {1};
	int e17[] = {1000};
	int a18[] = {0, 0, 1};
	int b18[] = {0, 0, 1};
	int e18[] = {0, 0, 2};

	fold_test_case_t cases[] = {
		{a1, 2, b1, 2, e1, 2},	  {a2, 1, b2, 3, e2, 3},
		{a3, 2, b3, 2, e3, 2},	  {a4, 2, b4, 4, e4, 4},
		{a5, 2, b5, 3, e5, 3},	  {a6, 0, b6, 0, e6, 0},
		{a7, 4, b7, 2, e7, 4},	  {a8, 4, b8, 3, e8, 4},
		{a9, 2, b9, 2, e9, 2},	  {a10, 2, b10, 0, e10, 2},
		{a11, 9, b11, 9, e11, 9}, {a12, 4, b12, 4, e12, 4},
		{a13, 2, b13, 3, e13, 3}, {a14, 4, b14, 4, e14, 4},
		{a15, 0, b15, 0, e15, 0}, {a16, 9, b16, 9, e16, 9},
		{a17, 0, b17, 0, e17, 0}, {a18, 2, b18, 2, e18, 2}};
	int num_cases = sizeof(cases) / sizeof(cases[0]);

	for (int i = 0; i < num_cases; i++) {
		test_num++;
		polynom *p1 = create_polynom_int(cases[i].coefs1, cases[i].deg1);
		polynom *p2 = create_polynom_int(cases[i].coefs2, cases[i].deg2);
		polynom *expected =
			create_polynom_int(cases[i].expected_coefs, cases[i].exp_deg);
		polynom *result = NULL;
		int error = p1->type->fold_polynoms(p1, p2, &result);
		if (!error) {
			failed += assert_polynoms_equal(expected, result,
											"test_fold_polynoms_int", test_num);
		} else {
			total_tests++;
			tests_failed++;
			failed++;
			printf("test_fold_polynoms_int_%d: " RED
				   "ОШИБКА (ошибка выполнения)\n" RESET,
				   test_num);
			printf("\n");
		}
		free_polynom(p1);
		free_polynom(p2);
		free_polynom(expected);
		if (result)
			free_polynom(result);
	}
	return failed;
}

int test_calculate_value_int(void)
{
	printf(MAGENTA "\n=== Тестирование calculate_value_int ===\n" RESET);
	int failed = 0;
	int test_num = 0;

	typedef struct {
		int *coefs;
		int degree;
		int x;
		int expected;
	} value_test_case_t;

	int c1[] = {1, 2, 3};
	int c2[] = {5};
	int c3[] = {-1, 2, -3};
	int c4[] = {0, 0, 0, 0, 1};
	int c5[] = {1, 1, 1, 1, 1};
	int c6[] = {1, -1, 1, -1};
	int c7[] = {0};
	int c8[] = {2, 0, 3, 0, 0, 1};
	int c9[] = {0, 1, 0, 2, 0, 0, 3};
	int c10[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
	int c11[] = {1, -2, 4, -8, 16};
	int c12[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1};
	int c13[] = {1000};
	int c14[] = {0, 0, 0};
	int c15[] = {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

	value_test_case_t cases[] = {
		{c1, 2, 2, 1 + 2 * 2 + 3 * 4},
		{c2, 0, 10, 5},
		{c3, 2, -1, -1 + 2 * (-1) - 3 * 1},
		{c4, 4, 2, 16},
		{c5, 4, 1, 5},
		{c6, 3, -1, 1 - (-1) + 1 - (-1)},
		{c7, 0, 999, 0},
		{c8, 5, 2, 2 + 3 * 4 + 1 * 32},
		{c9, 6, 1, 1 + 2 + 3},
		{c10, 9, 0, 1},
		{c11, 4, -2, 1 - 2 * (-2) + 4 * 4 - 8 * (-8) + 16 * 16},
		{c12, 10, 1, 1},
		{c13, 0, 5, 1000},
		{c14, 2, 100, 0},
		{c15, 11, -1, 1}};
	int num_cases = sizeof(cases) / sizeof(cases[0]);

	for (int i = 0; i < num_cases; i++) {
		test_num++;
		polynom *p = create_polynom_int(cases[i].coefs, cases[i].degree);
		int result;
		int error = p->type->calculate_value(p, &cases[i].x, &result);
		if (!error) {
			failed += assert_value_equal(cases[i].expected, result,
										 "test_calculate_value_int", test_num);
		} else {
			total_tests++;
			tests_failed++;
			failed++;
			printf("test_calculate_value_int_%d: " RED
				   "ОШИБКА (ошибка выполнения)\n" RESET,
				   test_num);
			printf("\n");
		}
		free_polynom(p);
	}
	return failed;
}

int test_multiply_polynoms_int(void)
{
	printf(MAGENTA "\n=== Тестирование multiply_polynoms_int ===\n" RESET);
	int failed = 0;
	int test_num = 0;

	typedef struct {
		int *coefs1;
		int deg1;
		int *coefs2;
		int deg2;
		int *expected_coefs;
		int exp_deg;
	} mul_poly_test_case_t;

	int a1[] = {1, 1};
	int b1[] = {1, 1};
	int e1[] = {1, 2, 1};
	int a2[] = {1, 2};
	int b2[] = {3, 4};
	int e2[] = {3, 10, 8};
	int a3[] = {5};
	int b3[] = {1, 2, 3};
	int e3[] = {5, 10, 15};
	int a4[] = {0, 0, 1};
	int b4[] = {0, 1, 0, 2};
	int e4[] = {0, 0, 0, 1, 0, 2};
	int a5[] = {1, 2, 3};
	int b5[] = {0};
	int e5[] = {0, 0, 0};
	int a6[] = {-1, 1};
	int b6[] = {1, 1, 1};
	int e6[] = {-1, 0, 0, 1};
	int a7[] = {2, 0, 3};
	int b7[] = {1, 0, 0, 4};
	int e7[] = {2, 0, 3, 8, 0, 12};
	int a8[] = {1, 0, 0, 0};
	int b8[] = {1, 0, 0, 0};
	int e8[] = {1, 0, 0, 0, 0, 0, 0};
	int a9[] = {0, 1};
	int b9[] = {0, 1};
	int e9[] = {0, 0, 1};
	int a10[] = {1};
	int b10[] = {1};
	int e10[] = {1};
	int a11[] = {-1};
	int b11[] = {-1};
	int e11[] = {1};
	int a12[] = {1, 0, 0, 0, 1};
	int b12[] = {1, 0, 1};
	int e12[] = {1, 0, 1, 0, 1, 0, 1};
	int a13[] = {1, 2, 3, 4};
	int b13[] = {1, 1, 1, 1};
	int e13[] = {1, 3, 6, 10, 9, 7, 4};

	mul_poly_test_case_t cases[] = {
		{a1, 1, b1, 1, e1, 2},	  {a2, 1, b2, 1, e2, 2},
		{a3, 0, b3, 2, e3, 2},	  {a4, 2, b4, 3, e4, 5},
		{a5, 2, b5, 0, e5, 2},	  {a6, 1, b6, 2, e6, 3},
		{a7, 2, b7, 3, e7, 5},	  {a8, 3, b8, 3, e8, 6},
		{a9, 1, b9, 1, e9, 2},	  {a10, 0, b10, 0, e10, 0},
		{a11, 0, b11, 0, e11, 0}, {a12, 4, b12, 2, e12, 6},
		{a13, 3, b13, 3, e13, 6}};
	int num_cases = sizeof(cases) / sizeof(cases[0]);

	for (int i = 0; i < num_cases; i++) {
		test_num++;
		polynom *p1 = create_polynom_int(cases[i].coefs1, cases[i].deg1);
		polynom *p2 = create_polynom_int(cases[i].coefs2, cases[i].deg2);
		polynom *expected =
			create_polynom_int(cases[i].expected_coefs, cases[i].exp_deg);
		polynom *result = NULL;
		int error = p1->type->multiply_polynoms(p1, p2, &result);
		if (!error) {
			failed += assert_polynoms_equal(
				expected, result, "test_multiply_polynoms_int", test_num);
		} else {
			total_tests++;
			tests_failed++;
			failed++;
			printf("test_multiply_polynoms_int_%d: " RED
				   "ОШИБКА (ошибка выполнения)\n" RESET,
				   test_num);
			printf("\n");
		}
		free_polynom(p1);
		free_polynom(p2);
		free_polynom(expected);
		if (result)
			free_polynom(result);
	}
	return failed;
}

int test_composition_polynoms_int(void)
{
	printf(MAGENTA "\n=== Тестирование composition_polynoms_int ===\n" RESET);
	int failed = 0;
	int test_num = 0;

	typedef struct {
		int *coefs1;
		int deg1;
		int *coefs2;
		int deg2;
		int *expected_coefs;
		int exp_deg;
	} comp_test_case_t;

	int a1[] = {1, 1};
	int b1[] = {0, 1};
	int e1[] = {1, 1};
	int a2[] = {0, 0, 1};
	int b2[] = {1, 1};
	int e2[] = {1, 2, 1};
	int a3[] = {1, 2, 1};
	int b3[] = {2};
	int e3[] = {9};
	int a4[] = {1, 1};
	int b4[] = {2, 3};
	int e4[] = {3, 3};
	int a5[] = {0, 1, 0, 2};
	int b5[] = {0, 1};
	int e5[] = {0, 1, 0, 2};
	int a6[] = {2, 0, 3};
	int b6[] = {1, 2};
	int e6[] = {5, 12, 12};
	int a7[] = {0, 0, 0};
	int b7[] = {5, -2};
	int e7[] = {0, 0, 0};
	int a8[] = {3};
	int b8[] = {1, 2, 3};
	int e8[] = {3};
	int a9[] = {1, -1};
	int b9[] = {2, 3};
	int e9[] = {-1, -3};
	int a10[] = {0, 1};
	int b10[] = {0, 1};
	int e10[] = {0, 1};
	int a11[] = {1, 0, 0, 0, 0, 1};
	int b11[] = {2};
	int e11[] = {33};
	int a12[] = {0, 0, 1};
	int b12[] = {0, 0, 0, 1};
	int e12[] = {0, 0, 0, 0, 0, 0, 1};
	int a13[] = {1, 2, 3};
	int b13[] = {1};
	int e13[] = {6};
	int a14[] = {1, 1, 1, 1, 1};
	int b14[] = {1};
	int e14[] = {5};

	comp_test_case_t cases[] = {
		{a1, 1, b1, 1, e1, 1},	  {a2, 2, b2, 1, e2, 2},
		{a3, 2, b3, 0, e3, 0},	  {a4, 1, b4, 1, e4, 1},
		{a5, 3, b5, 1, e5, 3},	  {a6, 2, b6, 1, e6, 2},
		{a7, 2, b7, 1, e7, 2},	  {a8, 0, b8, 2, e8, 0},
		{a9, 1, b9, 1, e9, 1},	  {a10, 1, b10, 1, e10, 1},
		{a11, 5, b11, 0, e11, 0}, {a12, 2, b12, 3, e12, 6},
		{a13, 2, b13, 0, e13, 0}, {a14, 4, b14, 0, e14, 0}};
	int num_cases = sizeof(cases) / sizeof(cases[0]);

	for (int i = 0; i < num_cases; i++) {
		test_num++;
		polynom *p1 = create_polynom_int(cases[i].coefs1, cases[i].deg1);
		polynom *p2 = create_polynom_int(cases[i].coefs2, cases[i].deg2);
		polynom *expected =
			create_polynom_int(cases[i].expected_coefs, cases[i].exp_deg);
		polynom *result = NULL;
		int error = p1->type->composition_polynoms(p1, p2, &result);
		if (!error) {
			failed += assert_polynoms_equal(
				expected, result, "test_composition_polynoms_int", test_num);
		} else {
			total_tests++;
			tests_failed++;
			failed++;
			printf("test_composition_polynoms_int_%d: " RED
				   "ОШИБКА (ошибка выполнения)\n" RESET,
				   test_num);
			printf("\n");
		}
		free_polynom(p1);
		free_polynom(p2);
		free_polynom(expected);
		if (result)
			free_polynom(result);
	}
	return failed;
}

int run_int_tests(void)
{
	printf(MAGENTA "\n=== ТЕСТИРОВАНИЕ int_poly ===\n" RESET);
	int total_failed = 0;
	total_failed += test_len_poly_int();
	total_failed += test_multiplication_int();
	total_failed += test_fold_polynoms_int();
	total_failed += test_calculate_value_int();
	total_failed += test_multiply_polynoms_int();
	total_failed += test_composition_polynoms_int();
	return total_failed;
}