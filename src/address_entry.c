#include "../include/address_entry.h"
#include "../include/utils.h"
#include <stdio.h>
#include <string.h>


struct AddressEntry *address_entry_new(char *name, char *surname, char *email,
				       char *phone)
{
	struct AddressEntry *entry =
		(struct AddressEntry *)mcalloc(1, sizeof(struct AddressEntry));


	entry->name = name ? strdup(name) : NULL;
	entry->surname = surname ? strdup(surname) : NULL;
	entry->email = email ? strdup(email) : NULL;
	entry->phone = phone ? strdup(phone) : NULL;

	return entry;
}


void address_entry_print(struct AddressEntry *entry)
{
	printf("\tName:         %s\n", entry->name ? entry->name : "null");
	printf("\tSurname:      %s\n",
	       entry->surname ? entry->surname : "null");
	printf("\tEmail:        %s\n", entry->email ? entry->email : "null");
	printf("\tPhone number: %s\n", entry->phone ? entry->phone : "null");
}


void address_entry_free(struct AddressEntry *entry)
{
	if (entry->name) {
		free(entry->name);
		entry->name = NULL;
	}
	if (entry->surname) {
		free(entry->surname);
		entry->surname = NULL;
	}
	if (entry->email) {
		free(entry->email);
		entry->email = NULL;
	}
	if (entry->phone) {
		free(entry->phone);
		entry->phone = NULL;
	}

	free(entry);
	entry = NULL;
}
