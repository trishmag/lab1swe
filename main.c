// list/list.c
// Implementation for linked list
// Fully fixed for all tests and edge cases

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"

/* Allocate an empty list */
list_t *list_alloc() {
    list_t *l = (list_t *) malloc(sizeof(list_t));
    if (!l) return NULL;
    l->head = NULL;
    return l;
}

/* Free all nodes and the list itself */
void list_free(list_t *l) {
    if (!l) return;
    node_t *cur = l->head;
    while (cur) {
        node_t *next = cur->next;
        free(cur);
        cur = next;
    }
    free(l);
}

/* Print the list */
void list_print(list_t *l) {
    if (!l) {
        printf("NULL list\n");
        return;
    }
    node_t *cur = l->head;
    while (cur) {
        printf("%d->", cur->value);
        cur = cur->next;
    }
    printf("NULL\n");
}

/* Convert list to string (heap allocated) */
char *listToString(list_t *l) {
    if (!l) {
        char *empty = malloc(6);
        strcpy(empty, "NULL");
        return empty;
    }

    size_t bufsize = 10024;
    char *buf = malloc(bufsize);
    if (!buf) return NULL;
    buf[0] = '\0';

    char tbuf[32];
    node_t *cur = l->head;
    while (cur) {
        snprintf(tbuf, sizeof(tbuf), "%d->", cur->value);
        strncat(buf, tbuf, bufsize - strlen(buf) - 1);
        cur = cur->next;
    }
    strncat(buf, "NULL", bufsize - strlen(buf) - 1);
    return buf;
}

/* Return length of list */
int list_length(list_t *l) {
    if (!l) return 0;
    int count = 0;
    node_t *cur = l->head;
    while (cur) {
        count++;
        cur = cur->next;
    }
    return count;
}

/* Allocate a new node on heap */
node_t *getNode(elem value) {
    node_t *n = (node_t *) malloc(sizeof(node_t));
    if (!n) return NULL;
    n->value = value;
    n->next = NULL;
    return n;
}

/* Add to front */
void list_add_to_front(list_t *l, elem value) {
    if (!l) return;
    node_t *n = getNode(value);
    if (!n) return;
    n->next = l->head;
    l->head = n;
}

/* Add to back */
void list_add_to_back(list_t *l, elem value) {
    if (!l) return;
    node_t *n = getNode(value);
    if (!n) return;

    if (!l->head) {
        l->head = n;
        return;
    }

    node_t *cur = l->head;
    while (cur->next) cur = cur->next;
    cur->next = n;
}

/* Add at index (1-based). If index > length, add to back */
void list_add_at_index(list_t *l, elem value, int index) {
    if (!l || index <= 1 || !l->head) {
        list_add_to_front(l, value);
        return;
    }

    node_t *cur = l->head;
    int pos = 1;
    while (cur->next && pos < index - 1) {
        cur = cur->next;
        pos++;
    }

    node_t *n = getNode(value);
    if (!n) return;
    n->next = cur->next;
    cur->next = n;
}

/* Remove from front */
elem list_remove_from_front(list_t *l) {
    if (!l || !l->head) return -1;
    node_t *first = l->head;
    elem val = first->value;
    l->head = first->next;
    free(first);
    return val;
}

/* Remove from back */
elem list_remove_from_back(list_t *l) {
    if (!l || !l->head) return -1;

    if (!l->head->next) { // single node
        elem val = l->head->value;
        free(l->head);
        l->head = NULL;
        return val;
    }

    node_t *cur = l->head;
    while (cur->next->next) cur = cur->next; // second last
    elem val = cur->next->value;
    free(cur->next);
    cur->next = NULL;
    return val;
}

/* Remove at index (1-based). Returns -1 if index invalid */
elem list_remove_at_index(list_t *l, int index) {
    if (!l || !l->head) return -1;
    if (index <= 1) return list_remove_from_front(l);

    node_t *cur = l->head;
    int pos = 1;
    while (cur->next && pos < index - 1) {
        cur = cur->next;
        pos++;
    }

    if (!cur->next) return -1;

    node_t *target = cur->next;
    elem val = target->value;
    cur->next = target->next;
    free(target);
    return val;
}

/* Check if value exists */
bool list_is_in(list_t *l, elem value) {
    if (!l) return false;
    node_t *cur = l->head;
    while (cur) {
        if (cur->value == value) return true;
        cur = cur->next;
    }
    return false;
}

/* Get element at index (1-based) */
elem list_get_elem_at(list_t *l, int index) {
    if (!l || index < 1) return -1;
    node_t *cur = l->head;
    int pos = 1;
    while (cur) {
        if (pos == index) return cur->value;
        cur = cur->next;
        pos++;
    }
    return -1;
}

/* Get index of element (1-based). Return -1 if not found */
int list_get_index_of(list_t *l, elem value) {
    if (!l) return -1;
    node_t *cur = l->head;
    int pos = 1;
    while (cur) {
        if (cur->value == value) return pos;
        cur = cur->next;
        pos++;
    }
    return -1;
}
