#include "../include/polynomial.h"
int len_poly(void *head)
{
	if (!head) {
		printf("0\n");
		return -1;
	}
	polynom *head1 = (polynom *)(head);
	if (!head1) {
		printf("0\n");
		return -1;
	}
	int n = 1;
	while (head1->next) {
		n++;
		head1 = head1->next;
	}
	return n;
}
int free_poly(polynom *head)
{
	while (head) {
		polynom *temp = head;
		head = head->next;
		free(temp->coef);
		free(temp);
	}
	return 0;
}
