#include <stdlib.h>
#include "../include/address_entry.h"

int main(void)
{
	struct AddressEntry *address =
		address_entry_new("Mikas", "Tsodikov", NULL, "123210392019323");

	address_entry_print(address);

	address_entry_free(address);
	return EXIT_SUCCESS;
}
