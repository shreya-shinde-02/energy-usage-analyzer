#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "report.h"
#include "ui.h"
#include "validation.h"

#define INPUT_SIZE 64

/* Reads one line without the newline. Returns 1 on success, 0 at end of input. */
static int readLine(const char *prompt, char *buffer, int size)
{
    size_t length = 0;

    printf("%s", prompt);
    if (fgets(buffer, size, stdin) == NULL) {
        return 0;
    }
    length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';
    } else {
        /* Line was longer than the buffer: throw away the rest of it. */
        int ch = 0;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }
    return 1;
}

/* Converts text to an int. Returns 1 if the whole text is a valid number. */
static int parseInt(const char *text, int *value)
{
    char *end = NULL;
    long number = 0;

    if (text[0] == '\0') {
        return 0;
    }
    errno = 0;
    number = strtol(text, &end, 10);
    if (errno != 0 || *end != '\0' || number < INT_MIN || number > INT_MAX) {
        return 0;
    }
    *value = (int)number;
    return 1;
}

/* Asks until a valid whole number is typed. Returns 0 at end of input. */
static int readInt(const char *prompt, int *value)
{
    char buffer[INPUT_SIZE];

    while (readLine(prompt, buffer, INPUT_SIZE)) {
        if (parseInt(buffer, value)) {
            return 1;
        }
        printf("Please enter a whole number.\n");
    }
    return 0;
}

void printError(ErrorCode code)
{
    switch (code) {
    case OK:
        printf("Done.\n");
        break;
    case ERR_INVALID_INPUT:
        printf("Error: invalid input (check id, name and readings).\n");
        break;
    case ERR_DUPLICATE_ID:
        printf("Error: a meter with this id already exists.\n");
        break;
    case ERR_NOT_FOUND:
        printf("Error: meter not found.\n");
        break;
    case ERR_STORAGE_FULL:
        printf("Error: storage is full (%d records).\n", MAX_RECORDS);
        break;
    case ERR_FILE_IO:
        printf("Error: file could not be read or written.\n");
        break;
    case ERR_NULL_POINTER:
        printf("Error: internal null pointer.\n");
        break;
    }
}

void displayMenu(void)
{
    printf("\n===== ENERGY CONSUMPTION & USAGE ANALYZER =====\n");
    printf("1. Add meter record\n");
    printf("2. Search meter by id\n");
    printf("3. Update meter readings\n");
    printf("4. Delete meter record\n");
    printf("5. List all records\n");
    printf("6. Sort by consumption (high to low) and list\n");
    printf("7. Filter by usage status\n");
    printf("8. Summary report\n");
    printf("9. Save data\n");
    printf("0. Exit\n");
}

int readMenuChoice(void)
{
    char buffer[INPUT_SIZE];
    int choice = 0;

    if (!readLine("Enter choice: ", buffer, INPUT_SIZE)) {
        return MENU_EOF;
    }
    if (!parseInt(buffer, &choice) || choice < 0 || choice > 9) {
        return MENU_INVALID;
    }
    return choice;
}

void handleAddRecord(RecordList *list)
{
    char meterId[INPUT_SIZE];
    char unitName[INPUT_SIZE];
    int previousReading = 0;
    int currentReading = 0;

    if (!readLine("Meter id (letters/digits/-/_): ", meterId, INPUT_SIZE) ||
        !readLine("Unit name (e.g. Lab-1): ", unitName, INPUT_SIZE) ||
        !readInt("Previous reading (kWh): ", &previousReading) ||
        !readInt("Current reading (kWh): ", &currentReading)) {
        return;
    }
    printError(addRecord(list, meterId, unitName, previousReading, currentReading));
}

void handleSearchRecord(const RecordList *list)
{
    char meterId[INPUT_SIZE];
    int index = 0;

    if (!readLine("Meter id to search: ", meterId, INPUT_SIZE)) {
        return;
    }
    index = findRecordById(list, meterId);
    if (index < 0) {
        printError(ERR_NOT_FOUND);
        return;
    }
    printRecord(&list->items[index]);
}

void handleUpdateRecord(RecordList *list)
{
    char meterId[INPUT_SIZE];
    int previousReading = 0;
    int currentReading = 0;

    if (!readLine("Meter id to update: ", meterId, INPUT_SIZE) ||
        !readInt("New previous reading (kWh): ", &previousReading) ||
        !readInt("New current reading (kWh): ", &currentReading)) {
        return;
    }
    printError(updateRecordReadings(list, meterId, previousReading, currentReading));
}

void handleDeleteRecord(RecordList *list)
{
    char meterId[INPUT_SIZE];

    if (!readLine("Meter id to delete: ", meterId, INPUT_SIZE)) {
        return;
    }
    printError(deleteRecord(list, meterId));
}

void handleSortAndList(RecordList *list)
{
    sortByConsumptionDescending(list);
    printRecordTable(list);
}

void handleFilterByStatus(const RecordList *list)
{
    int choice = 0;

    printf("1=LOW  2=NORMAL  3=HIGH  4=CRITICAL\n");
    if (!readInt("Status to show: ", &choice)) {
        return;
    }
    if (choice < 1 || choice > 4) {
        printError(ERR_INVALID_INPUT);
        return;
    }
    printRecordsByStatus(list, (UsageStatus)(choice - 1));
}
