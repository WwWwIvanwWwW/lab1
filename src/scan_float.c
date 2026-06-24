#include <errno.h>
#include <float.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define SIZE_BUFFER 25
int scan_float()
{
	char buffer[SIZE_BUFFER];
	double num_double;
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
		num_double = strtod(buffer, &end_ptr);

		if (errno == ERANGE || num_double > FLT_MAX || num_double < -FLT_MAX) {
			continue;
		} else if (end_ptr == buffer) {
			continue;
		} else if ('\n' != *end_ptr && '\0' != *end_ptr) {
			while ((ch = getchar()) != '\n' && ch != EOF)
				;
			continue;
		}

		return (float)num_double;
	}
}