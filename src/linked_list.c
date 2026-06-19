#include "../include/linked_list.h"
#include <stdio.h>
#include <stdlib.h>
#include "../include/utils.h"


struct Node *linked_list_create(struct AddressEntry *entry)
{
	struct Node *node = (struct Node *)calloc(1, sizeof(struct Node));
	if (node == NULL)
		die("calloc");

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

void linked_list_insert_at(struct Node **head, struct AddressEntry *entry,
			   int pos)
{
	struct Node *node = linked_list_create(entry);

	if (pos == 0) {
		linked_list_insert_first(head, entry);
		return;
	}

	struct Node *temp = *head;

	for (int i = 0; temp != NULL && i < pos - 1; i++) {
		temp = temp->next;
	}

	if (temp == NULL) {
		printf("Linked list insert_at: position out of range\n");
		mfree(node);
		return;
	}

	node->next = temp->next;
	temp->next = node;
}


void linked_list_delete_first(struct Node **head)
{
	if (*head == NULL) {
		printf("Linked list delete_first: list is empty\n");
		return;
	}

	struct Node *temp = *head;
	*head = temp->next;
	address_entry_free(temp->data);
	mfree(temp);
}

void linked_list_delete_end(struct Node **head)
{
	if (*head == NULL) {
		printf("Linked list delete_end: list is empty\n");
		return;
	}

	struct Node *temp = *head;
	if (temp->next == NULL) {
		address_entry_free(temp->data);
		mfree(temp);
		*head = NULL;
		return;
	}

	while (temp->next->next != NULL) {
		temp = temp->next;
	}

	address_entry_free(temp->next->data);
	mfree(temp->next);
	temp->next = NULL;
}

void linked_list_delete_at(struct Node **head, int pos)
{
	if (*head == NULL) {
		printf("Linked list delete_at: list is empty\n");
		return;
	}

	struct Node *temp = *head;
	if (pos == 0) {
		linked_list_delete_first(head);
		return;
	}

	for (int i = 0; temp != NULL && i < pos - 1; i++) {
		temp = temp->next;
	}

	if (temp == NULL || temp->next == NULL) {
		printf("Linked list delete_at: position out of range\n");
		return;
	}

	struct Node *next = temp->next->next;
	address_entry_free(temp->next->data);
	mfree(temp->next);
	temp->next = next;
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
		mfree(temp);
	}
}

void linked_list_print(struct Node *head)
{
	printf(BOLD "ADDRESS BOOK:\n\n" RESET);
	if (head == NULL) {
		printf("Empty\n");
		return;
	}

	struct Node *temp = head;
	while (temp != NULL) {
		address_entry_print(temp->data);

		temp = temp->next;

		if (temp != NULL)
			printf("\n");
	}
}
