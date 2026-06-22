#ifndef INTERFACE_H
#define INTERFACE_H

#include "../include/linked_list.h"
#include <signal.h>

// clear display and move cursor to home (0, 0)
#define CLEAR_SCREEN() printf("\x1B[2J\x1B[H")

void show_interface(struct Node **book, volatile sig_atomic_t running);


#endif
