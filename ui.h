#ifndef UI_H
#define UI_H

#include "record.h"

#define MENU_EOF      (-1)
#define MENU_INVALID  (-2)

void displayMenu(void);

/* Returns the menu number, MENU_INVALID for bad input or MENU_EOF at end of input. */
int readMenuChoice(void);

void handleAddRecord(RecordList *list);
void handleSearchRecord(const RecordList *list);
void handleUpdateRecord(RecordList *list);
void handleDeleteRecord(RecordList *list);
void handleSortAndList(RecordList *list);
void handleFilterByStatus(const RecordList *list);

/* Prints a readable message for an error code. */
void printError(ErrorCode code);

#endif
