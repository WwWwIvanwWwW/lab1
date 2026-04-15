#include <stdio.h>
#include <stdlib.h>

#pragma region colors
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN "\033[36m"
#define RESET "\033[0m"
#pragma endregion

int tests_passed = 0;
int tests_failed = 0;
int total_tests = 0;

void run_int_tests(void);
void run_float_tests(void);

int main(void)
{
	printf("========================================\n");
	printf("    ПОЛНОЕ ТЕСТИРОВАНИЕ ПОЛИНОМОВ\n");
	printf("========================================\n");

	run_int_tests();
	run_float_tests();

	int success = total_tests > 0 ? tests_passed * 100 / total_tests : 0;

	printf(YELLOW "\n==========================================\n" RESET);
	printf(BLUE "         ОБЩИЕ РЕЗУЛЬТАТЫ ТЕСТИРОВАНИЯ\n\n" RESET);
	printf(CYAN " Всего тестов: %d\n" RESET, total_tests);
	printf(GREEN "Успешно пройдено: %d\n" RESET, tests_passed);

	if (success == 100) {
		printf(GREEN "Провалено: %d\n" RESET, tests_failed);
		printf(GREEN "Успешность: %d%%\n" RESET, success);
	} else {
		printf(RED "Провалено: %d\n" RESET, tests_failed);
		printf(YELLOW "Успешность: %d%%\n" RESET, success);
	}

	printf(YELLOW "==========================================\n" RESET);

	return tests_failed > 0 ? 1 : 0;
}