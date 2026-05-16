#include "polynomial.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int choose_number_type();
int scan_poly(polynom **head, int num_type);
int print_poly(polynom *head, int num_type);

int main()
{
	polynom *head1 = NULL;
	polynom *head2 = NULL;
	polynom *head_result = NULL;

	int error, ch = -1, num_type;
	num_type = choose_number_type();
	while (1) {
		puts("\n1. Ввести многочлен");
		puts("2. Умножить многочлен на число");
		puts("3. Сложить многочлены");
		puts("4. Перемножить многочлены");
		puts("5. Вычеслить значение");
		puts("6. Композиция");
		puts("9. Поменять тип чисел");
		puts("0. Выход");
		if (scanf("%d", &ch) == EOF)
			ch = 0;
		switch (ch) {
		case 0:
			free_poly(head1);
			free_poly(head_result);
			exit(0);
		case 1:
			if (head1) {
				free_poly(head1);
				head1 = NULL;
			}
			scan_poly(&head1, num_type);
			print_poly(head1, num_type);
			continue;
		case 2:
			if (!head1) {
				puts("Введите многочлен.");
				scan_poly(&head1, num_type);
			}
			if (head_result) {
				free_poly(head_result);
				head_result = NULL;
			}
			while (1) {
				int multiplier;
				puts("Введите целый множитель.");
				if (scanf("%d", &multiplier)) {
					head1->type->multiplication(head1, &multiplier,
												&head_result);
					while (getchar() != '\n')
						;
					break;
				}
				while (getchar() != '\n')
					;
			}
			print_poly(head_result, num_type);
			continue;
		case 3:
			if (!head1) {
				puts("Введите первый многочлен.");
				scan_poly(&head1, num_type);
			}
			if (head2) {
				free_poly(head2);
				head2 = NULL;
			}
			if (head_result) {
				free_poly(head_result);
				head_result = NULL;
			}
			puts("Введите второй многочлен.");
			scan_poly(&head2, num_type);

			error = head1->type->fold_polynoms(head1, head2, &head_result);
			if (!error) {
				print_poly(head_result, num_type);
				free_poly(head_result);
				head_result = NULL;
			} else {
				puts("Ошибка выделения памяти для нового коэффициента.");
			}
			free_poly(head2);
			head2 = NULL;
			continue;
		case 4:
			if (!head1) {
				puts("Введите первый многочлен.");
				scan_poly(&head1, num_type);
			}
			if (head2) {
				free_poly(head2);
				head2 = NULL;
			}
			if (head_result) {
				free_poly(head_result);
				head_result = NULL;
			}
			puts("Введите второй многочлен.");
			scan_poly(&head2, num_type);
			if (head1)
				print_poly(head1, num_type);
			if (head2)
				print_poly(head2, num_type);
			puts("\n");
			error = head1->type->multiply_polynoms(head1, head2, &head_result);
			if (!error) {
				print_poly(head_result, num_type);
				free_poly(head_result);
				head_result = NULL;
			} else {
				puts("Ошибка вычисления.");
			}
			free_poly(head2);
			head2 = NULL;
			continue;
		case 5:
			if (!head1) {
				puts("Введите первый многочлен.");
				scan_poly(&head1, num_type);
			}

			if (num_type == POLY_INT) {
				int result, value;
				while (1) {
					printf("Введите x. x=");
					if (scanf("%d", &value)) {
						break;
					}
					puts("Ошибка. Введите целое число.");
					while (getchar() != '\n')
						;
				}
				error = head1->type->calculate_value(head1, &value, &result);
				if (!error)
					printf("Результат: %d\n", result);
			} else {
				float result, value;
				while (1) {
					printf("Введите x. x=");
					if (scanf("%f", &value)) {
						break;
					}
					puts("Ошибка. Введите вещественное число.");
					while (getchar() != '\n')
						;
				}
				error = head1->type->calculate_value(head1, &value, &result);
				if (!error)
					printf("Результат: %.3f\n", result);
			}
			if (error)
				puts("Ошибка вычисления.");
			continue;
		case 6:
			if (!head1) {
				puts("Введите первый многочлен.");
				scan_poly(&head1, num_type);
			}
			if (head2) {
				free_poly(head2);
				head2 = NULL;
			}
			if (head_result) {
				free_poly(head_result);
				head_result = NULL;
			}
			puts("Введите второй многочлен.");
			scan_poly(&head2, num_type);
			if (head1)
				print_poly(head1, num_type);
			if (head2)
				print_poly(head2, num_type);
			puts("\n");
			error =
				head1->type->composition_polynoms(head1, head2, &head_result);
			if (!error) {
				print_poly(head_result, num_type);
				free_poly(head_result);
				head_result = NULL;
			} else {
				puts("Ошибка вычисления.");
			}
			free_poly(head2);
			head2 = NULL;
			continue;
		case 9:
			num_type = choose_number_type();
			continue;
		default:
			while (getchar() != '\n')
				;
			continue;
		}
		while (getchar() != '\n')
			;
	}
	return 0;
}

int choose_number_type()
{
	int ch = -1, result;
	puts("С каким типом чисел работать?");

	while (1) {
		puts("1. Целые числа");
		puts("2. Вещественные числа");
		result = scanf("%d", &ch);
		if (result == EOF)
			exit(0);
		if (result) {
			if (ch > 2 || ch < 1) {
				puts("Выберите 1 или 2.");
			} else
				return ch;
		} else
			puts("Выберите 1 или 2.");
		while (getchar() != '\n')
			;
	}
}

int scan_poly(polynom **head, int num_type)
{
	int result;
	int poly_degree = -1;
	while (1) {
		printf("Введите степень многочлена: ");
		result = scanf("%d", &poly_degree);
		if (result == EOF)
			exit(0);
		if (result) {
			if (poly_degree < 0) {
				puts("Степень многочлена не может быть отрицательна.");
				continue;
			} else {
				break;
			}
		} else {
			while (getchar() != '\n')
				;
			puts("Введите целое неотрицательное число.");
			continue;
		}
	}

	const Typeinfo *type =
		(num_type == POLY_INT) ? get_typeinfo_int() : get_typeinfo_float();
	polynom *p = create_polynomial((Typeinfo *)type);
	if (!p) {
		puts("Ошибка создания полинома.");
		exit(1);
	}

	int *coeffs_int = NULL;
	float *coeffs_float = NULL;
	if (num_type == POLY_INT) {
		coeffs_int = (int *)malloc((poly_degree + 1) * sizeof(int));
		if (!coeffs_int) {
			free_poly(p);
			exit(1);
		}
	} else {
		coeffs_float = (float *)malloc((poly_degree + 1) * sizeof(float));
		if (!coeffs_float) {
			free_poly(p);
			exit(1);
		}
	}

	for (int i = poly_degree; i >= 0; i--) {
		if (i == 0)
			printf("Введите свободный коэффициент: ");
		else
			printf("Введите коэффициент при x^%d: ", i);
		if (num_type == POLY_INT) {
			int coeff;
			while (1) {
				result = scanf("%d", &coeff);
				if (result == EOF) {
					free(coeffs_int);
					free_poly(p);
					exit(0);
				}
				if (result > 0)
					break;
				printf("Введите целое число: ");
				while (getchar() != '\n')
					;
			}
			coeffs_int[i] = coeff;
		} else {
			float coeff;
			while (1) {
				result = scanf("%f", &coeff);
				if (result == EOF) {
					free(coeffs_float);
					free_poly(p);
					exit(0);
				}
				if (result > 0)
					break;
				printf("Введите вещественное число: ");
				while (getchar() != '\n')
					;
			}
			coeffs_float[i] = coeff;
		}
	}

	for (int i = 0; i <= poly_degree; i++) {
		if (num_type == POLY_INT) {
			int *new_coeff = (int *)malloc(sizeof(int));
			if (!new_coeff) {
				free(coeffs_int);
				free_poly(p);
				exit(1);
			}
			*new_coeff = coeffs_int[i];
			if (polynomial_append(p, new_coeff)) {
				free(new_coeff);
				free(coeffs_int);
				free_poly(p);
				exit(1);
			}
		} else {
			float *new_coeff = (float *)malloc(sizeof(float));
			if (!new_coeff) {
				free(coeffs_float);
				free_poly(p);
				exit(1);
			}
			*new_coeff = coeffs_float[i];
			if (polynomial_append(p, new_coeff)) {
				free(new_coeff);
				free(coeffs_float);
				free_poly(p);
				exit(1);
			}
		}
	}

	if (num_type == POLY_INT)
		free(coeffs_int);
	else
		free(coeffs_float);

	*head = p;
	return 0;
}

int print_poly(polynom *head, int num_type)
{
	if (!head)
		return 0;
	int n = len_poly(head);
	if (n == 0) {
		printf("0\n");
		return 1;
	}
	if (num_type == POLY_INT) {
		for (int i = n - 1; i >= 0; i--) {
			int *coeff = (int *)polynomial_get(head, i);
			if (!coeff)
				continue;
			if (i == 0) {
				printf("%d", *coeff);
			} else {
				printf("%dx^%d", *coeff, i);
				if (i > 0 && i - 1 >= 0) {
					int *next_coeff = (int *)polynomial_get(head, i - 1);
					if (next_coeff && *next_coeff >= 0)
						printf("+");
				}
			}
		}
		printf("\n");
	} else {
		for (int i = n - 1; i >= 0; i--) {
			float *coeff = (float *)polynomial_get(head, i);
			if (!coeff)
				continue;
			if (i == 0) {
				printf("%.3f", *coeff);
			} else {
				printf("%.3fx^%d", *coeff, i);
				if (i > 0 && i - 1 >= 0) {
					float *next_coeff = (float *)polynomial_get(head, i - 1);
					if (next_coeff && *next_coeff >= 0)
						printf("+");
				}
			}
		}
		printf("\n");
	}
	return 1;
}