#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include "address_entry.h"

struct Node {
	struct AddressEntry *data;
	struct Node *next;
};

struct Node *linked_list_create(struct AddressEntry *entry);

void linked_list_insert_first(struct Node **head, struct AddressEntry *entry);

// will return position that entry was inserted at; -1 on error
int linked_list_insert_at(struct Node **head, struct AddressEntry *entry,
			  int pos);
void linked_list_insert_end(struct Node **head, struct AddressEntry *entry);

// returns head ptr; NULL on error
struct Node **linked_list_delete_first(struct Node **head);

// will return position that entry was deleted at; -1 on error
int linked_list_delete_at(struct Node **head, int pos);

// returns head ptr; NULL on error
struct Node **linked_list_delete_end(struct Node **head);

void linked_list_print(struct Node **head);
int linked_list_len(struct Node **head);
struct Node *linked_list_find_pos(struct Node **head, int pos);
void linked_list_find_str(struct Node **result, struct Node **head, char *str);

void linked_list_free(struct Node *head);


#endif
