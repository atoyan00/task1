#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int value;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
    size_t size;
} List;

void list_init(List *list) {
    list->head = NULL;
    list->size = 0;
}

void list_clear(List *list) {
    Node *cur = list->head;
    while (cur != NULL) {
        Node *next = cur->next;
        free(cur);
        cur = next;
    }
    list->head = NULL;
    list->size = 0;
}

bool list_push_front(List *list, int value) {
    Node *node = malloc(sizeof(Node));
    if (node == NULL) {
        return false;
    }
    node->value = value;
    node->next = list->head;
    list->head = node;
    list->size++;
    return true;
}

bool list_push_back(List *list, int value) {
    Node *node = malloc(sizeof(Node));
    if (node == NULL) {
        return false;
    }
    node->value = value;
    node->next = NULL;

    if (list->head == NULL) {
        list->head = node;
    } else {
        Node *cur = list->head;
        while (cur->next != NULL) {
            cur = cur->next;
        }
        cur->next = node;
    }

    list->size++;
    return true;
}

bool list_insert_at(List *list, size_t index, int value) {
    if (index > list->size) {
        return false;
    }
    if (index == 0) {
        return list_push_front(list, value);
    }

    Node *node = malloc(sizeof(Node));
    if (node == NULL) {
        return false;
    }
    node->value = value;

    Node *cur = list->head;
    for (size_t i = 0; i < index - 1; i++) {
        cur = cur->next;
    }
    node->next = cur->next;
    cur->next = node;
    list->size++;
    return true;
}

bool list_pop_front(List *list, int *out) {
    if (list->head == NULL) {
        return false;
    }
    Node *old = list->head;
    *out = old->value;
    list->head = old->next;
    free(old);
    list->size--;
    return true;
}

bool list_pop_back(List *list, int *out) {
    if (list->head == NULL) {
        return false;
    }
    if (list->head->next == NULL) {
        *out = list->head->value;
        free(list->head);
        list->head = NULL;
        list->size = 0;
        return true;
    }

    Node *cur = list->head;
    while (cur->next->next != NULL) {
        cur = cur->next;
    }
    *out = cur->next->value;
    free(cur->next);
    cur->next = NULL;
    list->size--;
    return true;
}

bool list_remove_at(List *list, size_t index, int *out) {
    if (index >= list->size) {
        return false;
    }
    if (index == 0) {
        return list_pop_front(list, out);
    }

    Node *cur = list->head;
    for (size_t i = 0; i < index - 1; i++) {
        cur = cur->next;
    }
    Node *del = cur->next;
    *out = del->value;
    cur->next = del->next;
    free(del);
    list->size--;
    return true;
}

bool list_remove_value(List *list, int value) {
    if (list->head == NULL) {
        return false;
    }
    if (list->head->value == value) {
        Node *old = list->head;
        list->head = old->next;
        free(old);
        list->size--;
        return true;
    }

    Node *cur = list->head;
    while (cur->next != NULL && cur->next->value != value) {
        cur = cur->next;
    }
    if (cur->next == NULL) {
        return false;
    }

    Node *del = cur->next;
    cur->next = del->next;
    free(del);
    list->size--;
    return true;
}

int list_find(const List *list, int value) {
    Node *cur = list->head;
    int index = 0;
    while (cur != NULL) {
        if (cur->value == value) {
            return index;
        }
        cur = cur->next;
        index++;
    }
    return -1;
}

void list_print(const List *list) {
    Node *cur = list->head;
    while (cur != NULL) {
        printf("%d -> ", cur->value);
        cur = cur->next;
    }
    printf("NULL\n");
}

int main() {
    List list;
    int out = -1;
    list_init(&list);

    printf("empty: %d %d %d %d\n",
        list_pop_front(&list, &out),
        list_pop_back(&list, &out),
        list_remove_at(&list, 0, &out),
        list_remove_value(&list, 10));

    list_push_back(&list, 10);
    list_pop_front(&list, &out);
    list_push_back(&list, 10);
    list_push_back(&list, 20);
    list_push_front(&list, 5);
    list_insert_at(&list, 1, 7);
    list_insert_at(&list, list.size, 20);
    printf("bad insert: %d\n", list_insert_at(&list, list.size + 1, 99));
    list_print(&list);

    list_remove_value(&list, 20);
    list_remove_value(&list, 999);
    printf("find 20: %d\n", list_find(&list, 20));
    list_remove_at(&list, 2, &out);
    list_pop_front(&list, &out);
    list_pop_back(&list, &out);
    list_print(&list);

    list_clear(&list);
    list_clear(&list);
    list_print(&list);

    return 0;
}
