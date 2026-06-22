#include <stdlib.h>
#include <signal.h>
#include <strings.h>
#include "../include/linked_list.h"
#include "../include/interface.h"
#include "../include/utils.h"

// TODO: SIGTERM, SIGINT, SIGQUIT


volatile sig_atomic_t running = 1;

void signal_handler(int signum)
{
	running = 0;
}

int main(void)
{

	struct sigaction act;
	bzero(&act, sizeof(act));

	act.sa_handler = signal_handler;

	if (sigaction(SIGINT, &act, NULL) == -1) {
		die("sigaction");
	}
	if (sigaction(SIGTERM, &act, NULL) == -1) {
		die("sigaction");
	}
	if (sigaction(SIGQUIT, &act, NULL) == -1) {
		die("sigaction");
	}

	struct Node *data = NULL;

	load_default_data(&data);

	show_interface(&data, running);

	linked_list_free(data);
	return EXIT_SUCCESS;
}
