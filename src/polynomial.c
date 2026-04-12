#include "../include/polynomial.h"
int len_poly(void *head)
{
	if (!head) {
		return -1;
	}
	polynom *head1 = (polynom *)(head);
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
