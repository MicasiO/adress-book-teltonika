#include "../include/interface.h"
#include "../include/utils.h"
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_INPUT_LEN 50

static const char *logo =
	"           _     _                  _                 _    \n"
	"  __ _  __| | __| |_ __ ___ ___ ___| |__   ___   ___ | | __\n"
	" / _` |/ _` |/ _` | '__/ _ / __/ __| '_ \\ / _ \\ / _ \\| |/ /\n"
	"| (_| | (_| | (_| | | |  __\\__ \\__ | |_) | (_) | (_) |   <\n"
	" \\__,_|\\__,_|\\__,_|_|  \\___|___|___|_.__/ \\___/ \\___/|_|\\_\\\n";


static void show_controls(void);
static int get_command_input(struct Node **book);
static int get_add_input(struct Node **book);
static void get_delete_input(struct Node **book);
static void get_find_input(struct Node **book);

static char *get_input_str(const char *prompt, bool allow_empty);


void show_interface(struct Node **book, volatile sig_atomic_t running)
{
	while (running) {
		CLEAR_SCREEN();
		printf(BOLD "%s\n\n" RESET, logo);

		linked_list_print(book);
		show_controls();

		// quit program if 'quit' command used
		if (!get_command_input(book))
			running = 0;
	}
}

static void show_controls(void)
{
	printf(ITALIC "\nCommands:\n" RESET);
	printf("\"add\" - add an address\n");
	printf("\"find\" - find an address\n");
	printf("\"delete\" - remove an address\n");
	printf("\"quit\" - exit program\n");
}

static int get_command_input(struct Node **book)
{

	char input[10];

	printf("\n> ");
	if (fgets(input, sizeof(input), stdin) == NULL) {
		die("fgets");
	}

	// remove newline or any trailing spaces for comfort,
	// none of the possible inputs permit spaces anyways
	input[strcspn(input, "\n ")] = '\0';

	if (strcmp(input, "add") == 0) {
		get_add_input(book);
	} else if (strcmp(input, "delete") == 0) {
		get_delete_input(book);
	} else if (strcmp(input, "find") == 0) {
		get_find_input(book);
	} else if (strcmp(input, "quit") == 0) {
		return 0;
	}

	return 1;
}


static int get_add_input(struct Node **book)
{
	CLEAR_SCREEN();

	printf(BOLD "%s\n\n" RESET, logo);

	printf(ITALIC "Add an address\n\n" RESET);

	char *name = get_input_str("Name: ", false);
	char *surname = get_input_str("Surname: ", false);
	char *email = get_input_str("Email: ", false);
	char *phone = get_input_str("Phone number: ", false);

	struct AddressEntry *new_entry =
		address_entry_new(name, surname, email, phone);


	int pos = -1;
	while (pos < 1) {
		char *pos_str = get_input_str(
			"Position of the list to add the address [range: 1-end] ('ENTER' to add to the end): ",
			true);

		if (strlen(pos_str) == 0) {
			pos = 0;
			mfree(pos_str);
			break;
		}

		pos = atoi(pos_str);
		mfree(pos_str);
	}


	if (pos == 0 || pos > linked_list_len(book)) {
		linked_list_insert_end(book, new_entry);
	} else {
		linked_list_insert_at(book, new_entry, pos - 1);
	}


	mfree(name);
	mfree(surname);
	mfree(email);
	mfree(phone);

	return 0;
}

static void get_delete_input(struct Node **book)
{
	CLEAR_SCREEN();

	printf(BOLD "%s\n\n" RESET, logo);

	printf(ITALIC "Delete an address\n\n" RESET);


	int pos = -1;
	while (pos < 1) {
		char *pos_str = get_input_str(
			"Index of address to delete (or 'ALL' to delete the whole address book) ['ENTER' to cancel]: ",
			true);

		if (strlen(pos_str) == 0) {
			pos = -1;
			mfree(pos_str);
			break;
		}

		if (strcmp(pos_str, "ALL") == 0) {
			pos = 0;
			mfree(pos_str);
			break;
		}

		pos = atoi(pos_str);
		if (pos > linked_list_len(book)) {
			printf("Index out of range\n");
			pos = -1;
		}
		mfree(pos_str);
	}

	if (linked_list_len(book) == 0) {
		return;
	}

	if (pos == 0) { // delete ALL
		linked_list_free(*book);
		*book = NULL;
	} else if (pos == -1) { // canceled
		return;
	} else { // position
		linked_list_delete_at(book, pos - 1);
	}
}

static void get_find_input(struct Node **book)
{
	CLEAR_SCREEN();

	printf(BOLD "%s\n\n" RESET, logo);

	printf(ITALIC "Find an address\n\n" RESET);


	struct Node *result = NULL;

	char *option = NULL;
	char *query = NULL;
	char *next = NULL;

	while (1) {
		option = get_input_str(
			"Search option ('index' to find by index | 'query' to find by query) ['ENTER' to cancel]: ",
			true);

		if (strlen(option) == 0) {
			goto done;
		}

		if (strcmp(option, "index") == 0
		    || strcmp(option, "query") == 0) {
			break;
		}

		mfree(option);
	}

	query = get_input_str("Query ['ENTER to cancel']: ", true);

	if (strcmp(option, "index") == 0) {

		int pos = atoi(query);
		if (pos < 1)
			goto done;

		struct Node *node = linked_list_find_pos(book, pos - 1);
		if (node != NULL) {
			struct AddressEntry *address = address_entry_new(
				node->data->name, node->data->surname,
				node->data->email, node->data->phone);
			linked_list_insert_first(&result, address);
		}
	} else if (strcmp(option, "query") == 0) {
		linked_list_find_str(&result, book, query);
	} else {
		goto done;
	}

	linked_list_print(&result);

	next = get_input_str("Press 'ENTER' to continue...", true);

done:
	linked_list_free(result);
	mfree(option);
	mfree(next);
	mfree(query);
}


static char *get_input_str(const char *prompt, bool allow_empty)
{
	char *input = mcalloc(MAX_INPUT_LEN, sizeof(char));
	while (1) {
		printf("%s", prompt);
		if (fgets(input, MAX_INPUT_LEN, stdin) == NULL) {
			die("fgets");
		}

		if (strchr(input, '\n') == NULL) {
			// flush the overflowed characters
			int c;
			while ((c = getchar() != '\n' && c != EOF)) {
			}
		}

		input[strcspn(input, "\n ")] = '\0';

		if (!allow_empty) {
			if (strlen(input) != 0) {
				break;
			}
		} else {
			break;
		}
	}

	return input;
}
