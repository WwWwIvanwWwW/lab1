#include "polynomial.h"
#include <math.h>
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
#define FLOAT_EPSILON 1e-5f

extern int tests_passed;
extern int tests_failed;
extern int total_tests;

static void polynom_float_to_str(polynom *p, char *out, size_t out_size)
{
	if (!p) {
		snprintf(out, out_size, "NULL");
		return;
	}
	out[0] = '\0';
	strncat(out, "[", out_size - strlen(out) - 1);
	int degree = len_poly(p) - 1;
	for (int i = 0; i <= degree; i++) {
		float *coeff = (float *)polynomial_get(p, i);
		char num[32];
		snprintf(num, sizeof(num), "%.3f", coeff ? *coeff : 0.0f);
		strncat(out, num, out_size - strlen(out) - 1);
		if (i < degree)
			strncat(out, ", ", out_size - strlen(out) - 1);
	}
	strncat(out, "]", out_size - strlen(out) - 1);
}

static int compare_polynoms_float(polynom *p1, polynom *p2)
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
		float *coeff1 = (float *)polynomial_get(p1, i);
		float *coeff2 = (float *)polynomial_get(p2, i);
		if (!coeff1 || !coeff2)
			return 0;
		if (fabsf(*coeff1 - *coeff2) > FLOAT_EPSILON)
			return 0;
	}
	return 1;
}

static polynom *create_polynom_float(float *coefs, int degree)
{
	const Typeinfo *type = get_typeinfo_float();
	polynom *p = create_polynomial((Typeinfo *)type);
	if (!p)
		return NULL;
	for (int i = 0; i <= degree; i++) {
		float *coeff = (float *)malloc(sizeof(float));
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

static int assert_polynoms_equal_float(polynom *expected, polynom *actual,
									   const char *test_name, int test_num)
{
	total_tests++;
	if (compare_polynoms_float(expected, actual)) {
		tests_passed++;
		return 0;
	}
	tests_failed++;
	char exp_str[SIZEBUFFERPOLYNOM], act_str[SIZEBUFFERPOLYNOM];
	polynom_float_to_str(expected, exp_str, sizeof(exp_str));
	polynom_float_to_str(actual, act_str, sizeof(act_str));
	printf("%s_%d: " RED "ОШИБКА\n" RESET, test_name, test_num);
	printf("  Ожидалось: %s\n", exp_str);
	printf("  Получено: %s\n\n", act_str);
	return 1;
}

static int assert_value_equal_float(float expected, float actual,
									const char *test_name, int test_num)
{
	total_tests++;
	if (fabsf(expected - actual) < FLOAT_EPSILON) {
		tests_passed++;
		return 0;
	}
	tests_failed++;
	printf("%s_%d: " RED "ОШИБКА\n" RESET, test_name, test_num);
	printf("  Ожидалось: %.6f\n", expected);
	printf("  Получено: %.6f\n\n", actual);
	return 1;
}

static int assert_len_equal_float(int expected, int actual,
								  const char *test_name, int test_num)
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

int test_len_poly_float(void)
{
	printf(MAGENTA "\n=== Тестирование len_poly ===\n" RESET);
	int failed = 0;
	int test_num = 0;

	typedef struct {
		float *coefs;
		int degree;
		int expected;
	} len_test_case_t;

	float c1[] = {5.5f};
	float c2[] = {1.1f, 2.2f, 3.3f, 4.4f};
	float c3[] = {0.0f};
	float c4[] = {1.0f, 0, 0, 0, 0, 0, 0, 0, 0, 0,
				  0,	0, 0, 0, 0, 0, 0, 0, 0, 5.5f};
	float c5[] = {0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.6f, 0.7f, 0.8f, 0.9f, 1.0f,
				  1.1f, 1.2f, 1.3f, 1.4f, 1.5f, 1.6f, 1.7f, 1.8f, 1.9f, 2.0f};
	float c6[] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f};

	len_test_case_t cases[] = {{NULL, -1, -1}, {c1, 0, 1},	 {c2, 3, 4},
							   {c3, 0, 1},	   {c4, 19, 20}, {c5, 19, 20},
							   {c6, 4, 5}};
	int num_cases = sizeof(cases) / sizeof(cases[0]);

	for (int i = 0; i < num_cases; i++) {
		test_num++;
		polynom *p = NULL;
		if (cases[i].coefs)
			p = create_polynom_float(cases[i].coefs, cases[i].degree);
		int actual = len_poly(p);
		failed += assert_len_equal_float(cases[i].expected, actual,
										 "test_len_poly_float", test_num);
		if (p)
			free_polynom(p);
	}
	return failed;
}

int test_multiplication_float(void)
{
	printf(MAGENTA "\n=== Тестирование multiplication_float ===\n" RESET);
	int failed = 0;
	int test_num = 0;

	typedef struct {
		float *coefs;
		int degree;
		float multiplier;
		float *expected_coefs;
		int expected_degree;
	} mul_test_case_t;

	float c1[] = {1.0f, 2.0f, 3.0f};
	float e1[] = {2.0f, 4.0f, 6.0f};
	float c2[] = {5.5f, -3.3f, 2.2f};
	float e2[] = {0.0f, 0.0f, 0.0f};
	float c3[] = {1.5f, -2.5f, 3.5f, -4.5f};
	float e3[] = {-1.5f, 2.5f, -3.5f, 4.5f};
	float c4[] = {0.0f, 0.0f, 0.0f};
	float e4[] = {0.0f, 0.0f, 0.0f};
	float c5[] = {3.0f};
	float e5[] = {12.0f};
	float c6[] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f};
	float e6[] = {0.5f, 1.0f, 1.5f, 2.0f, 2.5f, 3.0f, 3.5f, 4.0f, 4.5f, 5.0f};
	float c7[] = {-1.0f, 2.0f, -3.0f};
	float e7[] = {2.5f, -5.0f, 7.5f};
	float c8[] = {1.0f, 0.0f, 2.0f, 0.0f, 3.0f};
	float e8[] = {3.0f, 0.0f, 6.0f, 0.0f, 9.0f};
	float c9[] = {0.0f, 0.0f, 1.0f};
	float e9[] = {0.0f, 0.0f, 0.0f};
	float c10[] = {2.5f, -1.5f};
	float e10[] = {0.0f, 0.0f};
	float c11[] = {0.0f, 1.0f};
	float e11[] = {0.0f, 3.0f};

	mul_test_case_t cases[] = {
		{c1, 2, 2.0f, e1, 2},	{c2, 2, 0.0f, e2, 2},  {c3, 3, -1.0f, e3, 3},
		{c4, 2, 5.5f, e4, 2},	{c5, 0, 4.0f, e5, 0},  {c6, 9, 0.5f, e6, 9},
		{c7, 2, -2.5f, e7, 2},	{c8, 4, 3.0f, e8, 4},  {c9, 2, 0.0f, e9, 2},
		{c10, 1, 0.0f, e10, 1}, {c11, 1, 3.0f, e11, 1}};
	int num_cases = sizeof(cases) / sizeof(cases[0]);

	for (int i = 0; i < num_cases; i++) {
		test_num++;
		polynom *p = create_polynom_float(cases[i].coefs, cases[i].degree);
		polynom *expected = create_polynom_float(cases[i].expected_coefs,
												 cases[i].expected_degree);
		polynom *result = NULL;
		int error = p->type->multiplication(p, &cases[i].multiplier, &result);
		if (!error) {
			failed += assert_polynoms_equal_float(
				expected, result, "test_multiplication_float", test_num);
		} else {
			total_tests++;
			tests_failed++;
			failed++;
			printf("test_multiplication_float_%d: " RED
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

int test_fold_polynoms_float(void)
{
	printf(MAGENTA "\n=== Тестирование fold_polynoms_float ===\n" RESET);
	int failed = 0;
	int test_num = 0;

	typedef struct {
		float *coefs1;
		int deg1;
		float *coefs2;
		int deg2;
		float *expected_coefs;
		int exp_deg;
	} fold_test_case_t;

	float a1[] = {1.1f, 2.2f, 3.3f};
	float b1[] = {4.4f, 5.5f, 6.6f};
	float e1[] = {5.5f, 7.7f, 9.9f};
	float a2[] = {1.5f, 2.5f};
	float b2[] = {3.5f, 4.5f, 5.5f, 6.5f};
	float e2[] = {5.0f, 7.0f, 5.5f, 6.5f};
	float a3[] = {1.0f, -2.0f, 3.0f};
	float b3[] = {-1.0f, 2.0f, -3.0f};
	float e3[] = {0.0f, 0.0f, 0.0f};
	float a4[] = {0.0f, 0.0f, 0.0f};
	float b4[] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f};
	float e4[] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f};
	float a5[] = {1.0f, 2.0f, 3.0f};
	float b5[] = {0.0f, 0.0f, 0.0f, 0.0f};
	float e5[] = {1.0f, 2.0f, 3.0f, 0.0f};
	float a6[] = {5.5f};
	float b6[] = {-5.5f};
	float e6[] = {0.0f};
	float a7[] = {10.0f, 20.0f, 30.0f, 40.0f, 50.0f};
	float b7[] = {1.0f, 2.0f, 3.0f};
	float e7[] = {11.0f, 22.0f, 33.0f, 40.0f, 50.0f};
	float a8[] = {1.0f, 0.0f, 2.0f, 0.0f, 3.0f};
	float b8[] = {0.0f, 1.0f, 0.0f, 2.0f};
	float e8[] = {1.0f, 1.0f, 2.0f, 2.0f, 3.0f};
	float a9[] = {-1.0f, -2.0f, -3.0f};
	float b9[] = {-4.0f, -5.0f, -6.0f};
	float e9[] = {-5.0f, -7.0f, -9.0f};
	float a10[] = {2.5f, 0.0f, 1.5f};
	float b10[] = {1.0f};
	float e10[] = {3.5f, 0.0f, 1.5f};
	float a11[] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f};
	float b11[] = {10.0f, 9.0f, 8.0f, 7.0f, 6.0f, 5.0f, 4.0f, 3.0f, 2.0f, 1.0f};
	float e11[] = {11.0f, 11.0f, 11.0f, 11.0f, 11.0f,
				   11.0f, 11.0f, 11.0f, 11.0f, 11.0f};
	float a12[] = {0.0f, 0.0f, 1.0f};
	float b12[] = {0.0f, 0.0f, 1.0f};
	float e12[] = {0.0f, 0.0f, 2.0f};

	fold_test_case_t cases[] = {
		{a1, 2, b1, 2, e1, 2},	  {a2, 1, b2, 3, e2, 3},
		{a3, 2, b3, 2, e3, 2},	  {a4, 2, b4, 4, e4, 4},
		{a5, 2, b5, 3, e5, 3},	  {a6, 0, b6, 0, e6, 0},
		{a7, 4, b7, 2, e7, 4},	  {a8, 4, b8, 3, e8, 4},
		{a9, 2, b9, 2, e9, 2},	  {a10, 2, b10, 0, e10, 2},
		{a11, 9, b11, 9, e11, 9}, {a12, 2, b12, 2, e12, 2}};
	int num_cases = sizeof(cases) / sizeof(cases[0]);

	for (int i = 0; i < num_cases; i++) {
		test_num++;
		polynom *p1 = create_polynom_float(cases[i].coefs1, cases[i].deg1);
		polynom *p2 = create_polynom_float(cases[i].coefs2, cases[i].deg2);
		polynom *expected =
			create_polynom_float(cases[i].expected_coefs, cases[i].exp_deg);
		polynom *result = NULL;
		int error = p1->type->fold_polynoms(p1, p2, &result);
		if (!error) {
			failed += assert_polynoms_equal_float(
				expected, result, "test_fold_polynoms_float", test_num);
		} else {
			total_tests++;
			tests_failed++;
			failed++;
			printf("test_fold_polynoms_float_%d: " RED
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

int test_calculate_value_float(void)
{
	printf(MAGENTA "\n=== Тестирование calculate_value_float ===\n" RESET);
	int failed = 0;
	int test_num = 0;

	typedef struct {
		float *coefs;
		int degree;
		float x;
		float expected;
	} value_test_case_t;

	float c1[] = {1.0f, 2.0f, 3.0f};
	float c2[] = {5.5f};
	float c3[] = {-1.5f, 2.5f, -3.5f};
	float c4[] = {0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
	float c5[] = {1.0f, 1.0f, 1.0f, 1.0f, 1.0f};
	float c6[] = {1.0f, -1.0f, 1.0f, -1.0f};
	float c7[] = {0.0f};
	float c8[] = {2.0f, 0.0f, 3.0f, 0.0f, 0.0f, 1.0f};
	float c9[] = {0.0f, 1.0f, 0.0f, 2.0f};
	float c10[] = {1.5f, 2.5f, 3.5f};
	float c11[] = {0.0f, 1.0f, 0.0f, 2.0f};
	float c12[] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
				   0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
	float c13[] = {100.0f};

	value_test_case_t cases[] = {
		{c1, 2, 2.0f, 1.0f + 2.0f * 2.0f + 3.0f * 4.0f},
		{c2, 0, 10.0f, 5.5f},
		{c3, 2, -1.0f, -1.5f + 2.5f * (-1.0f) - 3.5f * 1.0f},
		{c4, 4, 2.0f, 16.0f},
		{c5, 4, 1.0f, 5.0f},
		{c6, 3, -1.0f, 1.0f - (-1.0f) + 1.0f - (-1.0f)},
		{c7, 0, 999.0f, 0.0f},
		{c8, 5, 2.0f, 2.0f + 3.0f * 4.0f + 1.0f * 32.0f},
		{c9, 3, 1.5f, 1.5f + 2.0f * 1.5f * 1.5f * 1.5f},
		{c10, 2, 0.0f, 1.5f},
		{c11, 3, 1.5f, 1.5f + 2.0f * 3.375f},
		{c12, 10, 2.0f, 1024.0f},
		{c13, 0, 5.0f, 100.0f}};
	int num_cases = sizeof(cases) / sizeof(cases[0]);

	for (int i = 0; i < num_cases; i++) {
		test_num++;
		polynom *p = create_polynom_float(cases[i].coefs, cases[i].degree);
		float result;
		int error = p->type->calculate_value(p, &cases[i].x, &result);
		if (!error) {
			failed += assert_value_equal_float(cases[i].expected, result,
											   "test_calculate_value_float",
											   test_num);
		} else {
			total_tests++;
			tests_failed++;
			failed++;
			printf("test_calculate_value_float_%d: " RED
				   "ОШИБКА (ошибка выполнения)\n" RESET,
				   test_num);
			printf("\n");
		}
		free_polynom(p);
	}
	return failed;
}

int test_multiply_polynoms_float(void)
{
	printf(MAGENTA "\n=== Тестирование multiply_polynoms_float ===\n" RESET);
	int failed = 0;
	int test_num = 0;

	typedef struct {
		float *coefs1;
		int deg1;
		float *coefs2;
		int deg2;
		float *expected_coefs;
		int exp_deg;
	} mul_poly_test_case_t;

	float a1[] = {1.0f, 1.0f};
	float b1[] = {1.0f, 1.0f};
	float e1[] = {1.0f, 2.0f, 1.0f};
	float a2[] = {1.5f, 2.5f};
	float b2[] = {3.5f, 4.5f};
	float e2[] = {5.25f, 15.5f, 11.25f};
	float a3[] = {5.0f};
	float b3[] = {1.0f, 2.0f, 3.0f};
	float e3[] = {5.0f, 10.0f, 15.0f};
	float a4[] = {0.0f, 0.0f, 1.0f};
	float b4[] = {0.0f, 1.0f, 0.0f, 2.0f};
	float e4[] = {0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 2.0f};
	float a5[] = {1.0f, 1.0f, 1.0f};
	float b5[] = {1.0f, -1.0f};
	float e5[] = {1.0f, 0.0f, 0.0f, -1.0f};
	float a6[] = {2.5f, 0.0f, 1.5f};
	float b6[] = {0.0f, 3.0f, 0.0f, 2.0f};
	float e6[] = {0.0f, 7.5f, 0.0f, 9.5f, 0.0f, 3.0f};
	float a7[] = {1.0f, 0.0f, 0.0f, 1.0f};
	float b7[] = {1.0f, 0.0f, 0.0f, 1.0f};
	float e7[] = {1.0f, 0.0f, 0.0f, 2.0f, 0.0f, 0.0f, 1.0f};
	float a8[] = {0.0f, 1.0f};
	float b8[] = {0.0f, 1.0f};
	float e8[] = {0.0f, 0.0f, 1.0f};
	float a9[] = {-1.0f, 2.0f};
	float b9[] = {3.0f, 4.0f};
	float e9[] = {-3.0f, 2.0f, 8.0f};

	mul_poly_test_case_t cases[] = {
		{a1, 1, b1, 1, e1, 2}, {a2, 1, b2, 1, e2, 2}, {a3, 0, b3, 2, e3, 2},
		{a4, 2, b4, 3, e4, 5}, {a5, 2, b5, 1, e5, 3}, {a6, 2, b6, 3, e6, 5},
		{a7, 3, b7, 3, e7, 6}, {a8, 1, b8, 1, e8, 2}, {a9, 1, b9, 1, e9, 2}};
	int num_cases = sizeof(cases) / sizeof(cases[0]);

	for (int i = 0; i < num_cases; i++) {
		test_num++;
		polynom *p1 = create_polynom_float(cases[i].coefs1, cases[i].deg1);
		polynom *p2 = create_polynom_float(cases[i].coefs2, cases[i].deg2);
		polynom *expected =
			create_polynom_float(cases[i].expected_coefs, cases[i].exp_deg);
		polynom *result = NULL;
		int error = p1->type->multiply_polynoms(p1, p2, &result);
		if (!error) {
			failed += assert_polynoms_equal_float(
				expected, result, "test_multiply_polynoms_float", test_num);
		} else {
			total_tests++;
			tests_failed++;
			failed++;
			printf("test_multiply_polynoms_float_%d: " RED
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

int test_composition_polynoms_float(void)
{
	printf(MAGENTA "\n=== Тестирование composition_polynoms_float ===\n" RESET);
	int failed = 0;
	int test_num = 0;

	typedef struct {
		float *coefs1;
		int deg1;
		float *coefs2;
		int deg2;
		float *expected_coefs;
		int exp_deg;
	} comp_test_case_t;

	float a1[] = {1.0f, 1.0f};
	float b1[] = {0.0f, 1.0f};
	float e1[] = {1.0f, 1.0f};
	float a2[] = {0.0f, 0.0f, 1.0f};
	float b2[] = {1.0f, 1.0f};
	float e2[] = {1.0f, 2.0f, 1.0f};
	float a3[] = {1.0f, 2.0f, 1.0f};
	float b3[] = {2.0f};
	float e3[] = {9.0f};
	float a4[] = {1.0f, 1.0f};
	float b4[] = {2.0f, 3.0f};
	float e4[] = {3.0f, 3.0f};
	float a5[] = {0.0f, 1.0f, 0.0f, 2.0f};
	float b5[] = {0.0f, 1.0f};
	float e5[] = {0.0f, 1.0f, 0.0f, 2.0f};
	float a6[] = {2.0f, 0.0f, 3.0f};
	float b6[] = {1.0f, 2.0f};
	float e6[] = {5.0f, 12.0f, 12.0f};
	float a7[] = {0.0f, 0.0f, 0.0f};
	float b7[] = {5.0f, -2.0f};
	float e7[] = {0.0f, 0.0f, 0.0f};
	float a8[] = {3.0f};
	float b8[] = {1.0f, 2.0f, 3.0f};
	float e8[] = {3.0f};
	float a9[] = {1.0f, -1.0f};
	float b9[] = {2.0f, 3.0f};
	float e9[] = {-1.0f, -3.0f};
	float a10[] = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
	float b10[] = {2.0f};
	float e10[] = {33.0f};
	float a11[] = {0.0f, 0.0f, 1.0f};
	float b11[] = {0.0f, 0.0f, 0.0f, 1.0f};
	float e11[] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
	float a12[] = {1.0f, 0.5f, 0.25f};
	float b12[] = {2.0f};
	float e12[] = {3.0f};

	comp_test_case_t cases[] = {
		{a1, 1, b1, 1, e1, 1},	  {a2, 2, b2, 1, e2, 2},
		{a3, 2, b3, 0, e3, 0},	  {a4, 1, b4, 1, e4, 1},
		{a5, 3, b5, 1, e5, 3},	  {a6, 2, b6, 1, e6, 2},
		{a7, 2, b7, 1, e7, 2},	  {a8, 0, b8, 2, e8, 0},
		{a9, 1, b9, 1, e9, 1},	  {a10, 5, b10, 0, e10, 0},
		{a11, 2, b11, 3, e11, 6}, {a12, 2, b12, 0, e12, 0}};
	int num_cases = sizeof(cases) / sizeof(cases[0]);

	for (int i = 0; i < num_cases; i++) {
		test_num++;
		polynom *p1 = create_polynom_float(cases[i].coefs1, cases[i].deg1);
		polynom *p2 = create_polynom_float(cases[i].coefs2, cases[i].deg2);
		polynom *expected =
			create_polynom_float(cases[i].expected_coefs, cases[i].exp_deg);
		polynom *result = NULL;
		int error = p1->type->composition_polynoms(p1, p2, &result);
		if (!error) {
			failed += assert_polynoms_equal_float(
				expected, result, "test_composition_polynoms_float", test_num);
		} else {
			total_tests++;
			tests_failed++;
			failed++;
			printf("test_composition_polynoms_float_%d: " RED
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

int run_float_tests(void)
{
	printf(MAGENTA "\n=== ТЕСТИРОВАНИЕ float_poly ===\n" RESET);
	int total_failed = 0;
	total_failed += test_len_poly_float();
	total_failed += test_multiplication_float();
	total_failed += test_fold_polynoms_float();
	total_failed += test_calculate_value_float();
	total_failed += test_multiply_polynoms_float();
	total_failed += test_composition_polynoms_float();
	return total_failed;
}