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
		polynom *t = p;
		for (int j = 0; j < i; j++)
			t = t->next;
		char num[32];
		snprintf(num, sizeof(num), "%d", *(int *)t->coef);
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
	polynom *cur1 = p1, *cur2 = p2;
	while (cur1 && cur2) {
		if (*(int *)cur1->coef != *(int *)cur2->coef)
			return 0;
		cur1 = cur1->next;
		cur2 = cur2->next;
	}
	return 1;
}

static polynom *create_polynom_int(int *coefs, int degree)
{
	polynom *head = NULL, *last = NULL;
	for (int i = 0; i <= degree; i++) {
		polynom *node = malloc(sizeof(polynom));
		if (!node)
			return NULL;
		node->coef = malloc(sizeof(int));
		if (!node->coef) {
			free(node);
			return NULL;
		}
		*(int *)node->coef = coefs[i];
		node->next = NULL;
		node->type = (Typeinfo *)get_typeinfo_int();
		if (!head)
			head = node;
		else
			last->next = node;
		last = node;
	}
	return head;
}

static void free_polynom(polynom *p) { free_poly(p); }

static void assert_polynoms_equal(polynom *expected, polynom *actual,
								  const char *test_group,
								  const char *input_desc)
{
	total_tests++;
	if (compare_polynoms_int(expected, actual)) {
		tests_passed++;
		return;
	}
	tests_failed++;
	char exp_str[SIZEBUFFERPOLYNOM], act_str[SIZEBUFFERPOLYNOM];
	polynom_to_str(expected, exp_str, sizeof(exp_str));
	polynom_to_str(actual, act_str, sizeof(act_str));
	printf("%s: " RED "ОШИБКА\n" RESET, test_group);
	printf("  Входные данные: %s\n", input_desc);
	printf("  Ожидалось: %s\n", exp_str);
	printf("  Получено: %s\n\n", act_str);
}

static void assert_value_equal(int expected, int actual, const char *test_group,
							   const char *input_desc)
{
	total_tests++;
	if (expected == actual) {
		tests_passed++;
		return;
	}
	tests_failed++;
	printf("%s: " RED "ОШИБКА\n" RESET, test_group);
	printf("  Входные данные: %s\n", input_desc);
	printf("  Ожидалось: %d\n", expected);
	printf("  Получено: %d\n\n", actual);
}

static void assert_len_equal(int expected, int actual, const char *test_group,
							 const char *input_desc)
{
	total_tests++;
	if (expected == actual) {
		tests_passed++;
		return;
	}
	tests_failed++;
	printf("%s: " RED "ОШИБКА\n" RESET, test_group);
	printf("  Входные данные: %s\n", input_desc);
	printf("  Ожидалось: %d\n", expected);
	printf("  Получено: %d\n\n", actual);
}

void test_len_poly_int()
{
	printf(MAGENTA "\n=== Тестирование len_poly ===\n" RESET);

	typedef struct {
		int *coefs;
		int degree;
		int expected;
		const char *desc;
	} LenTestCase;

	int c1[] = {5};
	int c2[] = {1, 2, 3, 4};
	int c3[] = {0};
	int c4[] = {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 5};
	int c5[] = {1,	2,	3,	4,	5,	6,	7,	8,	9,	10,
				11, 12, 13, 14, 15, 16, 17, 18, 19, 20};
	int c6[] = {0, 0, 0, 0, 0};

	LenTestCase cases[] = {{NULL, -1, -1, "NULL"},
						   {c1, 0, 1, "полином [5]"},
						   {c2, 3, 4, "полином [1,2,3,4]"},
						   {c3, 0, 1, "полином [0]"},
						   {c4, 19, 20, "полином [1,0,...,0,5] (20 элементов)"},
						   {c5, 19, 20, "полином [1..20] (20 элементов)"},
						   {c6, 4, 5, "полином [0,0,0,0,0]"}};

	for (int i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
		polynom *p = NULL;
		if (cases[i].coefs)
			p = create_polynom_int(cases[i].coefs, cases[i].degree);
		int actual = len_poly(p);
		assert_len_equal(cases[i].expected, actual, "len_poly_int",
						 cases[i].desc);
		if (p)
			free_polynom(p);
	}
}

void test_multiplication_int()
{
	printf(MAGENTA "\n=== Тестирование multiplication_int ===\n" RESET);

	typedef struct {
		int *coefs;
		int degree;
		int multiplier;
		int *expected_coefs;
		int expected_degree;
		const char *desc;
	} MulTestCase;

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

	MulTestCase cases[] = {
		{c1, 2, 2, e1, 2, "полином [1,2,3] * 2"},
		{c2, 2, 0, e2, 2, "полином [5,-3,2] * 0"},
		{c3, 3, -1, e3, 3, "полином [1,-2,3,-4] * -1"},
		{c4, 2, 10, e4, 2, "нулевой полином * 10"},
		{c5, 0, -5, e5, 0, "константа 1 * -5"},
		{c6, 9, 2, e6, 9, "длинный полином (1..10) * 2"},
		{c7, 2, 3, e7, 2, "отрицательный полином [-1,-2,-3] * 3"},
		{c8, 0, 0, e8, 0, "константа 100 * 0"},
		{c9, 1, 3, e9, 1, "полином x * 3"},
		{c10, 1, 0, e10, 1, "ненулевой полином * 0"}};

	for (int i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
		polynom *p = create_polynom_int(cases[i].coefs, cases[i].degree);
		polynom *expected = create_polynom_int(cases[i].expected_coefs,
											   cases[i].expected_degree);
		polynom *result = NULL;

		int error = p->type->multiplication(p, &cases[i].multiplier, &result);

		if (!error) {
			assert_polynoms_equal(expected, result, "multiplication_int",
								  cases[i].desc);
		} else {
			total_tests++;
			tests_failed++;
			printf("multiplication_int: " RED
				   "ОШИБКА (ошибка выполнения)\n" RESET);
			printf("  %s\n\n", cases[i].desc);
		}
		free_polynom(p);
		free_polynom(expected);
		if (result)
			free_polynom(result);
	}
}

void test_fold_polynoms_int()
{
	printf(MAGENTA "\n=== Тестирование fold_polynoms_int ===\n" RESET);

	typedef struct {
		int *coefs1;
		int deg1;
		int *coefs2;
		int deg2;
		int *expected_coefs;
		int exp_deg;
		const char *desc;
	} FoldTestCase;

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

	FoldTestCase cases[] = {
		{a1, 2, b1, 2, e1, 2, "одинаковая степень: [1,2,3] + [4,5,6]"},
		{a2, 1, b2, 3, e2, 3,
		 "разная степень (первый короче): [1,2] + [3,4,5,6]"},
		{a3, 2, b3, 2, e3, 2, "взаимоуничтожение: [1,-2,3] + [-1,2,-3]"},
		{a4, 2, b4, 4, e4, 4,
		 "нулевой полином + полином: [0,0,0] + [1,2,3,4,5]"},
		{a5, 2, b5, 3, e5, 3,
		 "полином + нулевой большей длины: [1,2,3] + [0,0,0,0]"},
		{a6, 0, b6, 0, e6, 0, "константа 5 + -5"},
		{a7, 4, b7, 2, e7, 4, "разная степень 2: [10,20,30,40,50] + [1,2,3]"},
		{a8, 4, b8, 3, e8, 4, "разреженные полиномы: [1,0,2,0,3] + [0,1,0,2]"},
		{a9, 2, b9, 2, e9, 2, "отрицательные оба: [-1,-2,-3] + [-4,-5,-6]"},
		{a10, 2, b10, 0, e10, 2, "полином + константа: [2,0,1] + [5]"},
		{a11, 9, b11, 9, e11, 9, "длинные полиномы (1..10) + (10..1)"},
		{a12, 4, b12, 4, e12, 4, "знакочередующийся + единицы"},
		{a13, 2, b13, 3, e13, 3, "разреженные с большими числами"},
		{a14, 4, b14, 4, e14, 4, "полное взаимное уничтожение"},
		{a15, 0, b15, 0, e15, 0, "0 + 0"},
		{a16, 9, b16, 9, e16, 9, "все единицы + все единицы"},
		{a17, 0, b17, 0, e17, 0, "999 + 1"},
		{a18, 2, b18, 2, e18, 2, "x^2 + x^2"}};

	for (int i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
		polynom *p1 = create_polynom_int(cases[i].coefs1, cases[i].deg1);
		polynom *p2 = create_polynom_int(cases[i].coefs2, cases[i].deg2);
		polynom *expected =
			create_polynom_int(cases[i].expected_coefs, cases[i].exp_deg);
		polynom *result = NULL;

		int error = p1->type->fold_polynoms(p1, p2, &result);

		if (!error) {
			assert_polynoms_equal(expected, result, "fold_polynoms_int",
								  cases[i].desc);
		} else {
			total_tests++;
			tests_failed++;
			printf("fold_polynoms_int: " RED
				   "ОШИБКА (ошибка выполнения)\n" RESET);
			printf("  %s\n\n", cases[i].desc);
		}
		free_polynom(p1);
		free_polynom(p2);
		free_polynom(expected);
		if (result)
			free_polynom(result);
	}
}

void test_calculate_value_int()
{
	printf(MAGENTA "\n=== Тестирование calculate_value_int ===\n" RESET);

	typedef struct {
		int *coefs;
		int degree;
		int x;
		int expected;
		const char *desc;
	} ValueTestCase;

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
	int c15[] = {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}; // степень 11

	ValueTestCase cases[] = {
		{c1, 2, 2, 1 + 2 * 2 + 3 * 4, "полином [1,2,3], x=2"},
		{c2, 0, 10, 5, "константа 5, x=10"},
		{c3, 2, -1, -1 + 2 * (-1) - 3 * 1, "полином [-1,2,-3], x=-1"},
		{c4, 4, 2, 16, "x^4, x=2"},
		{c5, 4, 1, 5, "1+x+x^2+x^3+x^4, x=1"},
		{c6, 3, -1, 1 - (-1) + 1 - (-1), "знакочередующийся, x=-1"},
		{c7, 0, 999, 0, "нулевой полином, x=999"},
		{c8, 5, 2, 2 + 3 * 4 + 1 * 32, "разреженный полином, x=2"},
		{c9, 6, 1, 1 + 2 + 3, "разреженный полином, x=1"},
		{c10, 9, 0, 1, "длинный полином, x=0"},
		{c11, 4, -2, 1 - 2 * (-2) + 4 * 4 - 8 * (-8) + 16 * 16,
		 "степени двойки, x=-2"},
		{c12, 10, 1, 1, "x^10, x=1"},
		{c13, 0, 5, 1000, "константа 1000, x=5"},
		{c14, 2, 100, 0, "нулевой полином степени 2, x=100"},
		{c15, 11, -1, 1, "коэффициент только при x^0"}};

	for (int i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
		polynom *p = create_polynom_int(cases[i].coefs, cases[i].degree);
		int result;
		int error = p->type->calculate_value(p, &cases[i].x, &result);

		if (!error) {
			assert_value_equal(cases[i].expected, result, "calculate_value_int",
							   cases[i].desc);
		} else {
			total_tests++;
			tests_failed++;
			printf("calculate_value_int: " RED
				   "ОШИБКА (ошибка выполнения)\n" RESET);
			printf("  %s\n\n", cases[i].desc);
		}
		free_polynom(p);
	}
}

void test_multiply_polynoms_int()
{
	printf(MAGENTA "\n=== Тестирование multiply_polynoms_int ===\n" RESET);

	typedef struct {
		int *coefs1;
		int deg1;
		int *coefs2;
		int deg2;
		int *expected_coefs;
		int exp_deg;
		const char *desc;
	} MulPolyTestCase;

	int a1[] = {1, 1};
	int b1[] = {1, 1};
	int e1[] = {1, 2, 1};
	int ed1 = 2;
	int a2[] = {1, 2};
	int b2[] = {3, 4};
	int e2[] = {3, 10, 8};
	int ed2 = 2;
	int a3[] = {5};
	int b3[] = {1, 2, 3};
	int e3[] = {5, 10, 15};
	int ed3 = 2;
	int a4[] = {0, 0, 1};
	int b4[] = {0, 1, 0, 2};
	int e4[] = {0, 0, 0, 1, 0, 2};
	int ed4 = 5;
	int a5[] = {1, 2, 3};
	int b5[] = {0};
	int e5[] = {0, 0, 0};
	int ed5 = 2;
	int a6[] = {-1, 1};
	int b6[] = {1, 1, 1};
	int e6[] = {-1, 0, 0, 1};
	int ed6 = 3;
	int a7[] = {2, 0, 3};
	int b7[] = {1, 0, 0, 4};
	int e7[] = {2, 0, 3, 8, 0, 12};
	int ed7 = 5;
	int a8[] = {1, 0, 0, 0};
	int b8[] = {1, 0, 0, 0};
	int e8[] = {1, 0, 0, 0, 0, 0, 0};
	int ed8 = 6;
	int a9[] = {0, 1};
	int b9[] = {0, 1};
	int e9[] = {0, 0, 1};
	int ed9 = 2;
	int a10[] = {1};
	int b10[] = {1};
	int e10[] = {1};
	int ed10 = 0;
	int a11[] = {-1};
	int b11[] = {-1};
	int e11[] = {1};
	int ed11 = 0;
	int a12[] = {1, 0, 0, 0, 1};
	int b12[] = {1, 0, 1};
	int e12[] = {1, 0, 1, 0, 1, 0, 1};
	int ed12 = 6;
	int a13[] = {1, 2, 3, 4};
	int b13[] = {1, 1, 1, 1};
	int e13[] = {1, 3, 6, 10, 9, 7, 4};
	int ed13 = 6;

	MulPolyTestCase cases[] = {
		{a1, 1, b1, 1, e1, ed1, "(1+x)*(1+x) = 1+2x+x^2"},
		{a2, 1, b2, 1, e2, ed2, "(1+2x)*(3+4x) = 3+10x+8x^2"},
		{a3, 0, b3, 2, e3, ed3, "5 * (1+2x+3x^2) = 5+10x+15x^2"},
		{a4, 2, b4, 3, e4, ed4, "x^2 * (x+2x^3) = x^3+2x^5"},
		{a5, 2, b5, 0, e5, ed5, "(1+2x+3x^2)*0 = 0"},
		{a6, 1, b6, 2, e6, ed6, "(-1+x)*(1+x+x^2) = -1 + x^3"},
		{a7, 2, b7, 3, e7, ed7, "(2+3x^2)*(1+4x^3) = 2+3x^2+8x^3+12x^5"},
		{a8, 3, b8, 3, e8, ed8, "x^3 * x^3 = x^6"},
		{a9, 1, b9, 1, e9, ed9, "x * x = x^2"},
		{a10, 0, b10, 0, e10, ed10, "1*1=1"},
		{a11, 0, b11, 0, e11, ed11, "(-1)*(-1)=1"},
		{a12, 4, b12, 2, e12, ed12, "(1+x^4)*(1+x^2)=1+x^2+x^4+x^6"},
		{a13, 3, b13, 3, e13, ed13, "(1+2x+3x^2+4x^3)*(1+x+x^2+x^3)"}};

	for (int i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
		polynom *p1 = create_polynom_int(cases[i].coefs1, cases[i].deg1);
		polynom *p2 = create_polynom_int(cases[i].coefs2, cases[i].deg2);
		polynom *expected =
			create_polynom_int(cases[i].expected_coefs, cases[i].exp_deg);
		polynom *result = NULL;

		int error = p1->type->multiply_polynoms(p1, p2, &result);

		if (!error) {
			assert_polynoms_equal(expected, result, "multiply_polynoms_int",
								  cases[i].desc);
		} else {
			total_tests++;
			tests_failed++;
			printf("multiply_polynoms_int: " RED
				   "ОШИБКА (ошибка выполнения)\n" RESET);
			printf("  %s\n\n", cases[i].desc);
		}
		free_polynom(p1);
		free_polynom(p2);
		free_polynom(expected);
		if (result)
			free_polynom(result);
	}
}

void test_composition_polynoms_int()
{
	printf(MAGENTA "\n=== Тестирование composition_polynoms_int ===\n" RESET);

	typedef struct {
		int *coefs1;
		int deg1;
		int *coefs2;
		int deg2;
		int *expected_coefs;
		int exp_deg;
		const char *desc;
	} CompTestCase;

	int a1[] = {1, 1};
	int b1[] = {0, 1};
	int e1[] = {1, 1};
	int ed1 = 1;
	int a2[] = {0, 0, 1};
	int b2[] = {1, 1};
	int e2[] = {1, 2, 1};
	int ed2 = 2;
	int a3[] = {1, 2, 1};
	int b3[] = {2};
	int e3[] = {9};
	int ed3 = 0;
	int a4[] = {1, 1};
	int b4[] = {2, 3};
	int e4[] = {3, 3};
	int ed4 = 1;
	int a5[] = {0, 1, 0, 2};
	int b5[] = {0, 1};
	int e5[] = {0, 1, 0, 2};
	int ed5 = 3;
	int a6[] = {2, 0, 3};
	int b6[] = {1, 2};
	int e6[] = {5, 12, 12};
	int ed6 = 2;
	int a7[] = {0, 0, 0};
	int b7[] = {5, -2};
	int e7[] = {0, 0, 0};
	int ed7 = 2;
	int a8[] = {3};
	int b8[] = {1, 2, 3};
	int e8[] = {3};
	int ed8 = 0;
	int a9[] = {1, -1};
	int b9[] = {2, 3};
	int e9[] = {-1, -3};
	int ed9 = 1;
	int a10[] = {0, 1};
	int b10[] = {0, 1};
	int e10[] = {0, 1};
	int ed10 = 1;
	int a11[] = {1, 0, 0, 0, 0, 1};
	int b11[] = {2};
	int e11[] = {33};
	int ed11 = 0; // 1+x^5 при x=2 -> 33
	int a12[] = {0, 0, 1};
	int b12[] = {0, 0, 0, 1};
	int e12[] = {0, 0, 0, 0, 0, 0, 1};
	int ed12 = 6; // x^2 composed with x^3 = x^6
	int a13[] = {1, 2, 3};
	int b13[] = {1};
	int e13[] = {6};
	int ed13 = 0; // 1+2+3 =6
	int a14[] = {1, 1, 1, 1, 1};
	int b14[] = {1};
	int e14[] = {5};
	int ed14 = 0;

	CompTestCase cases[] = {
		{a1, 1, b1, 1, e1, ed1, "P(x)=1+x, Q(x)=x => P(Q)=1+x"},
		{a2, 2, b2, 1, e2, ed2, "P(x)=x^2, Q(x)=1+x => (1+x)^2 = 1+2x+x^2"},
		{a3, 2, b3, 0, e3, ed3, "P(x)=1+2x+x^2, Q(x)=2 => 9"},
		{a4, 1, b4, 1, e4, ed4, "P(x)=1+x, Q(x)=2+3x => 3+3x"},
		{a5, 3, b5, 1, e5, ed5, "P(x)=x+2x^3, Q(x)=x => x+2x^3"},
		{a6, 2, b6, 1, e6, ed6, "P(x)=2+3x^2, Q(x)=1+2x => 5+12x+12x^2"},
		{a7, 2, b7, 1, e7, ed7, "P(x)=0, Q(x)=5-2x => 0"},
		{a8, 0, b8, 2, e8, ed8, "P(x)=3, Q(x)=1+2x+3x^2 => 3"},
		{a9, 1, b9, 1, e9, ed9, "P(x)=1-x, Q(x)=2+3x => -1-3x"},
		{a10, 1, b10, 1, e10, ed10, "P(x)=x, Q(x)=x => x"},
		{a11, 5, b11, 0, e11, ed11, "P(x)=1+x^5, Q(x)=2 => 33"},
		{a12, 2, b12, 3, e12, ed12, "P(x)=x^2, Q(x)=x^3 => x^6"},
		{a13, 2, b13, 0, e13, ed13, "P(x)=1+2x+3x^2, Q(x)=1 => 6"},
		{a14, 4, b14, 0, e14, ed14, "P(x)=1+x+x^2+x^3+x^4, Q(x)=1 => 5"}};

	for (int i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
		polynom *p1 = create_polynom_int(cases[i].coefs1, cases[i].deg1);
		polynom *p2 = create_polynom_int(cases[i].coefs2, cases[i].deg2);
		polynom *expected =
			create_polynom_int(cases[i].expected_coefs, cases[i].exp_deg);
		polynom *result = NULL;

		int error = p1->type->composition_polynoms(p1, p2, &result);

		if (!error) {
			assert_polynoms_equal(expected, result, "composition_polynoms_int",
								  cases[i].desc);
		} else {
			total_tests++;
			tests_failed++;
			printf("composition_polynoms_int: " RED
				   "ОШИБКА (ошибка выполнения)\n" RESET);
			printf("  %s\n\n", cases[i].desc);
		}
		free_polynom(p1);
		free_polynom(p2);
		free_polynom(expected);
		if (result)
			free_polynom(result);
	}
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