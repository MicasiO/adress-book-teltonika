#include <stdlib.h>
#include "../include/linked_list.h"
#include "../include/interface.h"

int main(void)
{
	struct AddressEntry *address = address_entry_new(
		"Mikas", "Tsodikov", "mikas@gmail.com", "123210392019323");

	struct AddressEntry *address1 = address_entry_new(
		"Neringa", "Tsodikov", "neringa@gmail.com", "123210392019323");

	struct AddressEntry *address2 = address_entry_new(
		"Felix", "Tsodikov", "felix@gmail.com", "123210392019323");


	struct AddressEntry *address3 = address_entry_new(
		"Felix", "Tsodikov", "felix@gmail.com", "123210392019323");


	struct Node *head = NULL;
	linked_list_insert_first(&head, address);
	linked_list_insert_first(&head, address1);
	linked_list_insert_first(&head, address2);
	linked_list_insert_first(&head, address3);

	struct Node *test = linked_list_find_pos(&head, 1);
	address_entry_print(test->data);


	show_interface(&head);

	// linked_list_delete_at(&head, 2);


	// address_entry_free(address);
	linked_list_free(head);
	return EXIT_SUCCESS;
}
