// main.c
#include <stdio.h>
#include <stdlib.h>
#include "list/list.h"

int main() {
  list_t *l = list_alloc();
  if (l == NULL) return 1;

  printf("Initial length: %d\n", list_length(l));
  list_print(l);

  printf("\nAdd 10 to front\n");
  list_add_to_front(l, 10);
  list_print(l);

  printf("\nAdd 20 to back\n");
  list_add_to_back(l, 20);
  list_print(l);

  printf("\nAdd 5 to front\n");
  list_add_to_front(l, 5);
  list_print(l);

  printf("\nAdd 15 at index 3\n");
  list_add_at_index(l, 15, 3); // list should be 5->10->15->20->NULL
  list_print(l);

  printf("\nLength: %d\n", list_length(l));

  printf("\nIs 15 in list? %s\n", list_is_in(l, 15) ? "yes" : "no");
  printf("Index of 15: %d\n", list_get_index_of(l, 15));
  printf("Element at index 2: %d\n", list_get_elem_at(l, 2));

  char *s = listToString(l);
  printf("\nlistToString: %s\n", s);
  free(s);

  printf("\nRemove from front: %d\n", list_remove_from_front(l));
  list_print(l);

  printf("\nRemove from back: %d\n", list_remove_from_back(l));
  list_print(l);

  printf("\nRemove at index 2: %d\n", list_remove_at_index(l, 2));
  list_print(l);

  printf("\nFinal length: %d\n", list_length(l));

  list_free(l);
  return 0;
}
