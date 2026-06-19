#include "../include/address_entry.h"
#include "../include/utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


struct AddressEntry *address_entry_new(char *name, char *surname, char *email,
				       char *phone)
{
	struct AddressEntry *entry =
		(struct AddressEntry *)calloc(1, sizeof(struct AddressEntry));

	if (entry == NULL)
		die("calloc");


	entry->name = name ? strdup(name) : NULL;
	entry->surname = surname ? strdup(surname) : NULL;
	entry->email = email ? strdup(email) : NULL;
	entry->phone = phone ? strdup(phone) : NULL;

	return entry;
}


void address_entry_print(struct AddressEntry *entry)
{
	printf("Name:         %s\n", entry->name ? entry->name : "null");
	printf("Surname:      %s\n", entry->surname ? entry->surname : "null");
	printf("Email:        %s\n", entry->email ? entry->email : "null");
	printf("Phone number: %s\n", entry->phone ? entry->phone : "null");
}


void address_entry_free(struct AddressEntry *entry)
{
	if (entry->name)
		mfree(entry->name);
	if (entry->surname)
		mfree(entry->surname);
	if (entry->email)
		mfree(entry->email);
	if (entry->phone)
		mfree(entry->phone);

	mfree(entry);
}
