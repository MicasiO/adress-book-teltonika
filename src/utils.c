#include "../include/utils.h"
#include <stdio.h>
#include <stdlib.h>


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
