#include <stdlib.h>
#include "../include/linked_list.h"
#include "../include/interface.h"
#include "../include/utils.h"

int main(void)
{
	struct Node *data = NULL;

	load_default_data(&data);
	show_interface(&data);

	linked_list_free(data);
	return EXIT_SUCCESS;
}
