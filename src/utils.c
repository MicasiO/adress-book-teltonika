#include "../include/utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>


void load_default_data(struct Node **book)
{
	char *filename = getenv("HOME");
	if (filename == NULL) {
		return;
	}

	strcat(filename, "/addresses.csv");

	FILE *file = fopen(filename, "r");
	if (file == NULL) {
		return;
	}


	char line[256];
	while (fgets(line, sizeof(line), file)) {
		char *rest = line;
		char *name = strtok_r(line, ",", &rest);
		char *surname = strtok_r(NULL, ",", &rest);
		char *email = strtok_r(NULL, ",", &rest);
		char *phone = strtok_r(NULL, ",", &rest);

		struct AddressEntry *address =
			address_entry_new(name, surname, email, phone);

		linked_list_insert_end(book, address);
	}

	fclose(file);
}


void die(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

void mfree(void *ptr)
{
	if (ptr != NULL) {
		free(ptr);
		ptr = NULL;
	}
}

void *mcalloc(size_t nmemb, size_t size)
{
	void *ptr = calloc(nmemb, size);
	if (ptr == NULL) {
		die("calloc");
	}

	return ptr;
}
