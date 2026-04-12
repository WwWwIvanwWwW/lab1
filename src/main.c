#include "../include/polynomial.h"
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

	int error, ch = -1, num_type; // 1-int 2-complex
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
			exit(0);
		case 1:
			scan_poly(&head1, num_type);
			print_poly(head1, num_type);
			continue;
		case 2:
			if (!head1) {
				puts("Введите многочлен.");
				scan_poly(&head1, num_type);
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
			head2 = NULL;
			head_result = NULL;
			puts("Введите второй многочлен.");
			scan_poly(&head2, num_type);

			head1->type->fold_polynoms(head1, head2, &head_result);
			print_poly(head_result, num_type);
			free_poly(head_result);
			free_poly(head2);
			continue;
		case 4:
			if (!head1) {
				puts("Введите первый многочлен.");
				scan_poly(&head1, num_type);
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
			}
			if (error)
				puts("Ошибка вычисления.");
			free_poly(head_result);
			free_poly(head2);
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
			}
			if (error)
				puts("Ошибка вычисления.");
			free_poly(head_result);
			free_poly(head2);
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
	if (num_type == 1) {
		*head = NULL;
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

		for (int i = poly_degree; i > -1; i--) {
			int coeff;
			polynom *new_node;
			if (i == 0)
				printf("Введите свободный коэффициент: ");
			else
				printf("Введите коэффициент при x^%d: ", i);
			while (1) {
				result = scanf("%d", &coeff);
				if (result == EOF) {
					free_poly(*head);
					exit(0);
				}
				if (result > 0)
					break;
				printf("Введите целое число: ");
				while (getchar() != '\n')
					;
			}
			if (new_node = malloc(sizeof(polynom))) {
				if (new_node->coef = malloc(sizeof(int))) {
					*(int *)new_node->coef = coeff;
					new_node->next = *head;

					if (num_type == 1) {
						new_node->type = &typeinfo_int;
					} else if (num_type == 2) {
						new_node->type = &typeinfo_float;
					} else {
						free(new_node->coef);
						free(new_node);
						fprintf(stderr, "Неизвестный тип чисел\n");
						return 0;
					}

					*head = new_node;
				} else {
					puts("Ошибка выделения памяти для нового коэффициента.");
					free(new_node);
					exit(1);
				}
			} else {
				puts("Ошибка выделения памяти для нового узла.");
				exit(1);
			}
		}
	} else {
		*head = NULL;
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

		for (int i = poly_degree; i > -1; i--) {
			float coeff;
			polynom *new_node;
			if (i == 0)
				printf("Введите свободный коэффициент: ");
			else
				printf("Введите коэффициент при x^%d: ", i);
			while (1) {
				result = scanf("%f", &coeff);
				if (result == EOF) {
					free_poly(*head);
					free_poly(new_node);
					exit(0);
				}
				printf("Введите вещественное число: ");
				while (getchar() != '\n')
					;
			}
			if (new_node = malloc(sizeof(polynom))) {
				if (new_node->coef = malloc(sizeof(float))) {
					*(float *)new_node->coef = coeff;
					new_node->next = *head;

					if (num_type == 1) {
						new_node->type = &typeinfo_int;
					} else if (num_type == 2) {
						new_node->type = &typeinfo_float;
					} else {
						free(new_node->coef);
						free(new_node);
						fprintf(stderr, "Неизвестный тип чисел\n");
						return 0;
					}

					*head = new_node;
				} else {
					puts("Ошибка выделения памяти для нового коэффициента.");
					free(new_node);
					exit(1);
				}
			} else {
				puts("Ошибка выделения памяти для нового узла.");
				exit(1);
			}
		}
	}
}
int print_poly(polynom *head, int num_type)
{
	if (num_type == 1) {
		polynom *head_copy = head;
		int n = len_poly(head_copy) - 1;
		for (int i = n; i >= 1; i--) {
			head_copy = head;
			for (int j = 0; j < i; j++) {
				head_copy = head_copy->next;
			}
			printf("%dx^%d+", *((int *)(head_copy->coef)), i);
		}

		printf("%d ", *((int *)(head->coef)));
		return 1;
	} else {
		polynom *head_copy = head;
		int n = len_poly(head_copy) - 1;
		for (int i = n; i >= 1; i--) {
			head_copy = head;
			for (int j = 0; j < i; j++) {
				head_copy = head_copy->next;
			}
			printf("%.3fx^%d+", *((float *)(head_copy->coef)), i);
		}

		printf("%.3f ", *((float *)(head->coef)));
		return 1;
	}
}