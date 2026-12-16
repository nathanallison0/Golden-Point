#ifndef _GPOINT_LLIST_H_
#define _GPOINT_LLIST_H_

#include <stdlib.h>

#define __linked_list_init__(typename, attributes) \
typedef struct typename {struct typename* next; attributes; } typename;

#define __linked_list_head__(typename) typename *typename##_head = NULL;

#define __linked_list_head_getter__(typename) \
typename *get_##typename##_head(void) { \
    return typename##_head; \
}

#define __linked_list_creator__(typename, arguments, set_attrs) \
typename *typename##_create arguments { \
    typename *item = (typename *) malloc(sizeof(*item)); \
    if (item) { \
        item->next = NULL; \
        set_attrs; \
    } \
    return item; \
}

#define __linked_list_creator_add__(typename, arguments, set_attrs) \
typename *typename##_create arguments { \
    typename *item = (typename *) malloc(sizeof(*item)); \
    if (item) { \
        item->next = typename##_head; \
        typename##_head = item; \
        set_attrs; \
    } \
    return item; \
}

#define __linked_list_destroy_all__(typename) \
void typename##_destroy_all(void) { \
    typename *temp = typename##_head; \
    typename *next; \
    while (temp) { \
        next = temp->next; \
        free(temp); \
        temp = next; \
    } \
    typename##_head = NULL; \
}

#define __linked_list_destroy_all_head__(typename) \
void typename##_destroy_all(typename *head) { \
    typename *temp = head; \
    typename *next; \
    while (temp) { \
        next = temp->next; \
        free(temp); \
        temp = next; \
    } \
}

#define __linked_list_all_add__(typename, attributes, creator_arguments, creator_set_attrs) \
__linked_list_init__(typename, attributes) \
__linked_list_head__(typename) \
__linked_list_creator_add__(typename, creator_arguments, creator_set_attrs) \
__linked_list_destroy_all__(typename)

#define __linked_list_all__(typename, attributes, creator_arguments, creator_set_attrs) \
__linked_list_init__(typename, attributes) \
__linked_list_head__(typename) \
__linked_list_creator__(typename, creator_arguments, creator_set_attrs) \
__linked_list_destroy_all__(typename)

#define __doubly_linked_list_init__(typename, attributes) \
typedef struct typename {struct typename *next; struct typename *prev; attributes; } typename;

#define __doubly_linked_list_creator__(typename, creator_arguments, set_attrs) \
typename *typename##_create creator_arguments { \
    typename *item = (typename *) malloc(sizeof(*item)); \
    if (item) { \
        set_attrs; \
        item->next = NULL; \
        item->prev = NULL; \
    } \
    return item; \
}

#define __doubly_linked_list_creator_add__(typename, creator_arguments, set_attrs) \
typename *typename##_create creator_arguments { \
    typename *item = (typename *) malloc(sizeof(*item)); \
    if (item) { \
        item->next = typename##_head; \
        item->prev = NULL; \
        if (typename##_head) { \
            typename##_head->prev = item; \
        } \
        typename##_head = item; \
        set_attrs; \
    } \
    return item; \
}

#define __doubly_linked_list_destroyer__(typename, code) \
void typename##_destroy(typename *item) { \
    code \
    if (item == typename##_head) { \
        typename##_head = item->next; \
        if (typename##_head) { \
            typename##_head->prev = NULL; \
        } \
    } else { \
        item->prev->next = item->next; \
        if (item->next) { \
            item->next->prev = item->prev; \
        } \
    } \
    free(item); \
}

#define __doubly_linked_list_all__(typename, attributes, creator_arguments, creator_set_attrs, destroyer_code) \
__doubly_linked_list_init__(typename, attributes) \
__doubly_linked_list_creator__(typename, creator_arguments, creator_set_attrs) \
__doubly_linked_list_destroyer__(typename, destroyer_code) \
__linked_list_destroy_all_head__(typename)

#define __doubly_linked_list_all_add__(typename, attributes, creator_arguments, creator_set_attrs, destroyer_code) \
__doubly_linked_list_init__(typename, attributes) \
__linked_list_head__(typename) \
__doubly_linked_list_creator_add__(typename, creator_arguments, creator_set_attrs) \
__doubly_linked_list_destroyer__(typename, destroyer_code) \
__linked_list_destroy_all__(typename)

#endif