#include <stdio.h>

#include "file_handler.h"
#include "record.h"
#include "report.h"
#include "ui.h"

/* Returns 1 if it is safe to save over the data file later, 0 otherwise. */
static int loadSavedData(RecordList *list)
{
    ErrorCode code = loadRecordsFromFile(list, DATA_FILE_PATH);

    if (code == OK) {
        printf("Loaded %d record(s) from %s\n", list->count, DATA_FILE_PATH);
        return 1;
    }
    if (code == ERR_FILE_IO) {
        printf("No saved data found. Starting with an empty list.\n");
        return 1;
    }
    printf("Saved data file is invalid or too large. Starting with an empty list.\n");
    printf("It will not be overwritten on exit. Use option 9 to save over it.\n");
    return 0;
}

static void saveData(const RecordList *list)
{
    ErrorCode code = saveRecordsToFile(list, DATA_FILE_PATH);

    if (code == OK) {
        printf("Saved %d record(s) to %s\n", list->count, DATA_FILE_PATH);
    } else {
        printError(code);
    }
}

int main(void)
{
    RecordList list;
    int choice = 0;
    int saveOnExit = 0;

    initRecordList(&list);
    saveOnExit = loadSavedData(&list);

    do {
        displayMenu();
        choice = readMenuChoice();

        switch (choice) {
        case 1:
            handleAddRecord(&list);
            break;
        case 2:
            handleSearchRecord(&list);
            break;
        case 3:
            handleUpdateRecord(&list);
            break;
        case 4:
            handleDeleteRecord(&list);
            break;
        case 5:
            printRecordTable(&list);
            break;
        case 6:
            handleSortAndList(&list);
            break;
        case 7:
            handleFilterByStatus(&list);
            break;
        case 8:
            printSummaryReport(&list);
            break;
        case 9:
            saveData(&list);
            break;
        case 0:
        case MENU_EOF:
            break;
        default:
            printf("Invalid choice. Please enter a number from 0 to 9.\n");
            break;
        }
    } while (choice != 0 && choice != MENU_EOF);

    if (saveOnExit) {
        saveData(&list);
    }
    printf("Goodbye!\n");
    return 0;
}
