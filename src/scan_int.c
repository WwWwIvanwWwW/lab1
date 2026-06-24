#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define SIZE_BUFFER 25
int scan_int()
{
	char buffer[SIZE_BUFFER];
	long num_long;
	char *end_ptr;
	int ch;

	while (1) {
		if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
			exit(0);
		}

		if (strchr(buffer, '\n') == NULL) {
			while ((ch = getchar()) != '\n' && ch != EOF)
				;
			if (ch == EOF)
				exit(0);
		}

		errno = 0;
		num_long = strtol(buffer, &end_ptr, 10);

		if (errno == ERANGE || num_long > INT_MAX || num_long < INT_MIN) {
			continue;
		} else if (end_ptr == buffer) {
			continue;
		} else if ('\n' != *end_ptr && '\0' != *end_ptr) {
			while ((ch = getchar()) != '\n' && ch != EOF)
				;
			continue;
		}

		return (int)num_long;
	}
}