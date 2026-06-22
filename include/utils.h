#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stdlib.h>

#include "../include/linked_list.h"


#define BOLD "\x1B[1m"
#define ITALIC "\x1B[3m"
#define RESET "\x1B[0m"


void load_default_data(struct Node **book);

void die(const char *msg);
void mfree(void *ptr);
void *mcalloc(size_t nmemb, size_t size);

#endif
