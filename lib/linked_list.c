#include "../include/linked_list.h"
#include <stdio.h>
#include <string.h>
#include "../include/utils.h"


struct Node *linked_list_create(struct AddressEntry *entry)
{
	struct Node *node = (struct Node *)mcalloc(1, sizeof(struct Node));

	node->data = entry;
	node->next = NULL;

	return node;
}

void linked_list_insert_first(struct Node **head, struct AddressEntry *entry)
{
	struct Node *node = linked_list_create(entry);
	node->next = *head;
	*head = node;
}


void linked_list_insert_end(struct Node **head, struct AddressEntry *entry)
{
	struct Node *node = linked_list_create(entry);

	if (*head == NULL) {
		*head = node;
		return;
	}

	struct Node *temp = *head;
	while (temp->next != NULL) {
		temp = temp->next;
	}

	temp->next = node;
}

int linked_list_insert_at(struct Node **head, struct AddressEntry *entry,
			  int pos)
{
	struct Node *node = linked_list_create(entry);

	if (pos == 0) {
		linked_list_insert_first(head, entry);
		return 0;
	}

	struct Node *temp = *head;

	for (int i = 0; temp != NULL && i < pos - 1; i++) {
		temp = temp->next;
	}

	if (temp == NULL)
		return -1;

	node->next = temp->next;
	temp->next = node;

	return pos;
}


struct Node **linked_list_delete_first(struct Node **head)
{
	if (*head == NULL)
		return NULL;

	struct Node *temp = *head;
	*head = temp->next;
	address_entry_free(temp->data);
	free(temp);
	temp = NULL;

	return head;
}

struct Node **linked_list_delete_end(struct Node **head)
{
	if (*head == NULL)
		return NULL;

	struct Node *temp = *head;
	if (temp->next == NULL) {
		address_entry_free(temp->data);
		free(temp);
		temp = NULL;
		*head = NULL;
		return head;
	}

	while (temp->next->next != NULL) {
		temp = temp->next;
	}

	address_entry_free(temp->next->data);
	free(temp->next);
	temp->next = NULL;

	return head;
}

int linked_list_delete_at(struct Node **head, int pos)
{
	if (*head == NULL)
		return -1;

	struct Node *temp = *head;
	if (pos == 0) {
		linked_list_delete_first(head);
		return 0;
	}

	for (int i = 0; temp != NULL && i < pos - 1; i++) {
		temp = temp->next;
	}

	if (temp == NULL || temp->next == NULL)
		return -1;

	struct Node *next = temp->next->next;
	address_entry_free(temp->next->data);
	free(temp->next);
	temp->next = next;

	return pos;
}

void linked_list_free(struct Node *head)
{
	if (head == NULL)
		return;

	struct Node *temp = NULL;
	while (head != NULL) {
		temp = head;
		head = head->next;
		address_entry_free(temp->data);
		free(temp);
		temp = NULL;
	}
}

void linked_list_print(struct Node **head)
{
	printf("-----------------------------------------------------------\n\n");
	if (head == NULL || *head == NULL) {
		printf("Empty\n");
		goto done;
	}


	unsigned int i = 1;
	struct Node *temp = *head;
	while (temp != NULL) {
		printf(ITALIC "%d." RESET, i);
		address_entry_print(temp->data);

		temp = temp->next;

		i++;
		if (temp != NULL)
			printf("\n");
	}

done:

	printf("\n-----------------------------------------------------------\n");
}

int linked_list_len(struct Node **head)
{
	int len = 0;

	struct Node *temp = *head;

	while (temp != NULL) {
		len += 1;
		temp = temp->next;
	}

	return len;
}

struct Node *linked_list_find_pos(struct Node **head, int pos)
{
	if (*head == NULL) {
		return NULL;
	}

	struct Node *temp = *head;
	for (int i = 0; i < pos; i++) {
		temp = temp->next;
		if (temp == NULL) {
			return NULL;
		}
	}

	return temp;
}

void linked_list_find_str(struct Node **result, struct Node **head, char *str)
{

	if (*head == NULL) {
		return;
	}

	struct Node *temp = *head;
	while (temp != NULL) {

		if (strstr(temp->data->name, str)
		    || strstr(temp->data->surname, str)
		    || strstr(temp->data->email, str)
		    || strstr(temp->data->phone, str)) {
			struct AddressEntry *address = address_entry_new(
				temp->data->name, temp->data->surname,
				temp->data->email, temp->data->phone);
			linked_list_insert_first(result, address);
		}
		temp = temp->next;
	}
}
