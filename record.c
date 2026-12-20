#include <stdio.h>
#include <string.h>

#include "record.h"
#include "report.h"
#include "validation.h"

/* Fills the calculated fields (units, cost, status) of a record. */
static void calculateRecordValues(EnergyRecord *record)
{
    record->unitsConsumed = calculateUnitsConsumed(record->previousReading,
                                                   record->currentReading);
    record->estimatedCost = calculateCost(record->unitsConsumed);
    record->status = determineUsageStatus(record->unitsConsumed);
}

void initRecordList(RecordList *list)
{
    if (list != NULL) {
        list->count = 0;
    }
}

ErrorCode addRecord(RecordList *list, const char *meterId, const char *unitName,
                    int previousReading, int currentReading)
{
    EnergyRecord *record = NULL;

    if (list == NULL || meterId == NULL || unitName == NULL) {
        return ERR_NULL_POINTER;
    }
    if (!isValidMeterId(meterId) || !isValidUnitName(unitName)) {
        return ERR_INVALID_INPUT;
    }
    if (validateMeterReadings(previousReading, currentReading) != OK) {
        return ERR_INVALID_INPUT;
    }
    if (findRecordById(list, meterId) >= 0) {
        return ERR_DUPLICATE_ID;
    }
    if (list->count >= MAX_RECORDS) {
        return ERR_STORAGE_FULL;
    }

    record = &list->items[list->count];
    snprintf(record->meterId, sizeof(record->meterId), "%s", meterId);
    snprintf(record->unitName, sizeof(record->unitName), "%s", unitName);
    record->previousReading = previousReading;
    record->currentReading = currentReading;
    calculateRecordValues(record);
    list->count++;
    return OK;
}

int findRecordById(const RecordList *list, const char *meterId)
{
    int i = 0;

    if (list == NULL || meterId == NULL) {
        return -1;
    }
    for (i = 0; i < list->count; i++) {
        if (strcmp(list->items[i].meterId, meterId) == 0) {
            return i;
        }
    }
    return -1;
}

ErrorCode updateRecordReadings(RecordList *list, const char *meterId,
                               int previousReading, int currentReading)
{
    int index = 0;

    if (list == NULL || meterId == NULL) {
        return ERR_NULL_POINTER;
    }
    index = findRecordById(list, meterId);
    if (index < 0) {
        return ERR_NOT_FOUND;
    }
    if (validateMeterReadings(previousReading, currentReading) != OK) {
        return ERR_INVALID_INPUT;
    }

    list->items[index].previousReading = previousReading;
    list->items[index].currentReading = currentReading;
    calculateRecordValues(&list->items[index]);
    return OK;
}

ErrorCode deleteRecord(RecordList *list, const char *meterId)
{
    int index = 0;
    int i = 0;

    if (list == NULL || meterId == NULL) {
        return ERR_NULL_POINTER;
    }
    index = findRecordById(list, meterId);
    if (index < 0) {
        return ERR_NOT_FOUND;
    }

    for (i = index; i < list->count - 1; i++) {
        list->items[i] = list->items[i + 1];
    }
    list->count--;
    return OK;
}

void sortByConsumptionDescending(RecordList *list)
{
    int i = 0;
    int j = 0;
    EnergyRecord temp;

    if (list == NULL) {
        return;
    }
    for (i = 0; i < list->count - 1; i++) {
        for (j = 0; j < list->count - 1 - i; j++) {
            if (list->items[j].unitsConsumed < list->items[j + 1].unitsConsumed) {
                temp = list->items[j];
                list->items[j] = list->items[j + 1];
                list->items[j + 1] = temp;
            }
        }
    }
}
