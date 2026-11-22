#include <cps/console.h>
#include <cps/mem.h>
#include <cps/str.h>

static char col_buff[16384] = {0};
static CPSConsole *entries = NULL;

void cps_console_register(CPSConsole *entry) {
    if (!entry) return;

    entries->next = NULL;
    
    if (!entries) {
        entries = entry;
        return;
    }

    CPSConsole* node = entries;
    while (node->next) node = node->next;
    node->next = entry;
}

void cps_console_flush() {
    if (!entries) return;

    for (CPSConsole* node = entries; 
            node != NULL; 
            node = node->next
    ) {
        if (!node->writable || !(*node->writable)->write) continue;
        (*node->writable)->write(node->writable, col_buff, 16384);
    }
}

void cps_console_write(const char *str) {
    memcpy(col_buff, str, strlen(str));
}