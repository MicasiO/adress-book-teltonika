#ifndef ADDRESS_ENTRY_H
#define ADDRESS_ENTRY_H

struct AddressEntry {
	char *name;
	char *surname;
	char *email;
	char *phone;
};

struct AddressEntry *address_entry_new(char *name, char *surname, char *email,
				       char *phone);

void address_entry_print(struct AddressEntry *entry);

void address_entry_free(struct AddressEntry *entry);


#endif
