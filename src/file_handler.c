#include <stdio.h>
#include <string.h>

#include "file_handler.h"

#define LINE_SIZE 128

ErrorCode saveRecordsToFile(const RecordList *list, const char *path)
{
    FILE *file = NULL;
    int i = 0;

    if (list == NULL || path == NULL) {
        return ERR_NULL_POINTER;
    }

    file = fopen(path, "w");
    if (file == NULL) {
        return ERR_FILE_IO;
    }

    for (i = 0; i < list->count; i++) {
        const EnergyRecord *record = &list->items[i];
        if (fprintf(file, "%s,%s,%d,%d\n", record->meterId, record->unitName,
                    record->previousReading, record->currentReading) < 0) {
            fclose(file);
            return ERR_FILE_IO;
        }
    }

    if (fclose(file) != 0) {
        return ERR_FILE_IO;
    }
    return OK;
}

ErrorCode loadRecordsFromFile(RecordList *list, const char *path)
{
    FILE *file = NULL;
    char line[LINE_SIZE];
    char meterId[METER_ID_MAX_LEN + 1];
    char unitName[UNIT_NAME_MAX_LEN + 1];
    int previousReading = 0;
    int currentReading = 0;
    ErrorCode code = OK;

    if (list == NULL || path == NULL) {
        return ERR_NULL_POINTER;
    }
    initRecordList(list);

    file = fopen(path, "r");
    if (file == NULL) {
        return ERR_FILE_IO;
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        if (line[0] == '\n' || line[0] == '\r' || line[0] == '#') {
            continue;
        }
        /* The field widths match METER_ID_MAX_LEN and UNIT_NAME_MAX_LEN. */
        if (sscanf(line, "%15[^,],%31[^,],%d,%d", meterId, unitName,
                   &previousReading, &currentReading) != 4) {
            code = ERR_INVALID_INPUT;
            break;
        }
        code = addRecord(list, meterId, unitName, previousReading, currentReading);
        if (code != OK) {
            break;
        }
    }

    if (ferror(file)) {
        code = ERR_FILE_IO;
    }
    fclose(file);

    if (code != OK) {
        initRecordList(list);
    }
    return code;
}
