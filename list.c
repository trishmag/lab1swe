// list/list.c
// Implementation for linked list.
//
// <Author>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "list.h"

list_t *list_alloc() {
  list_t *mylist = (list_t *) malloc(sizeof(list_t));
  if (mylist == NULL) {
    fprintf(stderr, "Failed to allocate list\n");
    return NULL;
  }
  mylist->head = NULL;
  return mylist;
}

void list_free(list_t *l) {
  if (l == NULL) return;
  node_t *cur = l->head;
  while (cur != NULL) {
    node_t *next = cur->next;
    free(cur);
    cur = next;
  }
  free(l);
}

void list_print(list_t *l) {
  if (l == NULL) {
    printf("NULL list\n");
    return;
  }
  node_t *cur = l->head;
  while (cur != NULL) {
    printf("%d->", cur->value);
    cur = cur->next;
  }
  printf("NULL\n");
}

char * listToString(list_t *l) {
  if (l == NULL) {
    char *empty = (char *) malloc(8);
    strcpy(empty, "NULL");
    return empty;
  }

  size_t bufsize = 10024;
  char* buf = (char *) malloc(bufsize);
  if (buf == NULL) return NULL;
  buf[0] = '\0'; // initialize

  char tbuf[32];

  node_t* curr = l->head;
  while (curr != NULL) {
    // format value and arrow
    snprintf(tbuf, sizeof(tbuf), "%d->", curr->value);
    // safe strcat (we trust buf has room because bufsize is large)
    strncat(buf, tbuf, bufsize - strlen(buf) - 1);
    curr = curr->next;
  }
  strncat(buf, "NULL", bufsize - strlen(buf) - 1);
  return buf;
}

int list_length(list_t *l) {
  if (l == NULL) return 0;
  int count = 0;
  node_t *cur = l->head;
  while (cur != NULL) {
    count++;
    cur = cur->next;
  }
  return count;
}

void list_add_to_back(list_t *l, elem value) {
  if (l == NULL) return;
  node_t *newnode = getNode(value);
  if (l->head == NULL) {
    l->head = newnode;
    return;
  }
  node_t *cur = l->head;
  while (cur->next != NULL) cur = cur->next;
  cur->next = newnode;
}

void list_add_to_front(list_t *l, elem value) {
  node_t *cur_node = (node_t *) getNode(value);

  /* Insert to front */
  node_t *head = l->head;  // get head of list

  cur_node->next = head;
  l->head = cur_node;
}

node_t * getNode(elem value) {
  node_t *mynode;

  mynode = (node_t *) malloc(sizeof(node_t));
  if (mynode == NULL) {
    fprintf(stderr, "Failed to allocate node\n");
    return NULL;
  }
  mynode->value = value;
  mynode->next = NULL;

  return mynode;
}

void list_add_at_index(list_t *l, elem value, int index) {
  if (l == NULL) return;
  if (index <= 1 || l->head == NULL) {
    list_add_to_front(l, value);
    return;
  }

  int pos = 1;
  node_t *cur = l->head;
  // walk to node before insertion point or to last node
  while (cur->next != NULL && pos < index - 1) {
    cur = cur->next;
    pos++;
  }
  // insert after cur
  node_t *newnode = getNode(value);
  newnode->next = cur->next;
  cur->next = newnode;
}

elem list_remove_from_back(list_t *l) {
  if (l == NULL || l->head == NULL) return -1;
  node_t *cur = l->head;
  if (cur->next == NULL) {
    // single element
    elem val = cur->value;
    free(cur);
    l->head = NULL;
    return val;
  }
  while (cur->next->next != NULL) cur = cur->next;
  // cur->next is last
  node_t *last = cur->next;
  elem val = last->value;
  free(last);
  cur->next = NULL;
  return val;
}

elem list_remove_from_front(list_t *l) {
  if (l == NULL || l->head == NULL) return -1;
  node_t *first = l->head;
  elem val = first->value;
  l->head = first->next;
  free(first);
  return val;
}

elem list_remove_at_index(list_t *l, int index) {
  if (l == NULL || l->head == NULL) return -1;
  if (index <= 1) return list_remove_from_front(l);

  int pos = 1;
  node_t *cur = l->head;
  while (cur->next != NULL && pos < index - 1) {
    cur = cur->next;
    pos++;
  }
  // if cur->next is NULL, index out of range -> remove from back
  if (cur->next == NULL) return -1;

  node_t *target = cur->next;
  elem val = target->value;
  cur->next = target->next;
  free(target);
  return val;
}

bool list_is_in(list_t *l, elem value) {
  if (l == NULL) return false;
  node_t *cur = l->head;
  while (cur != NULL) {
    if (cur->value == value) return true;
    cur = cur->next;
  }
  return false;
}

elem list_get_elem_at(list_t *l, int index) {
  if (l == NULL || index < 1) return -1;
  node_t *cur = l->head;
  int pos = 1;
  while (cur != NULL) {
    if (pos == index) return cur->value;
    pos++;
    cur = cur->next;
  }
  return -1;
}

int list_get_index_of(list_t *l, elem value) {
  if (l == NULL) return -1;
  node_t *cur = l->head;
  int pos = 1;
  while (cur != NULL) {
    if (cur->value == value) return pos;
    pos++;
    cur = cur->next;
  }
  return -1;
}
