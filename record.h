#ifndef RECORD_H
#define RECORD_H

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    STATUS_LOW,
    STATUS_NORMAL,
    STATUS_HIGH,
    STATUS_CRITICAL
} UsageStatus;

typedef struct {
    char meterId[METER_ID_MAX_LEN + 1];
    char unitName[UNIT_NAME_MAX_LEN + 1];
    int previousReading;
    int currentReading;
    int unitsConsumed;
    double estimatedCost;
    UsageStatus status;
} EnergyRecord;

typedef struct {
    EnergyRecord items[MAX_RECORDS];
    int count;
} RecordList;

/* Makes the list empty. */
void initRecordList(RecordList *list);

/* Validates the inputs, calculates units/cost/status and appends a record.
   Returns OK, ERR_NULL_POINTER, ERR_INVALID_INPUT, ERR_DUPLICATE_ID
   or ERR_STORAGE_FULL. */
ErrorCode addRecord(RecordList *list, const char *meterId, const char *unitName,
                    int previousReading, int currentReading);

/* Returns the index of the record with this meter id, or -1 if not found. */
int findRecordById(const RecordList *list, const char *meterId);

/* Replaces the readings of an existing record and recalculates its values. */
ErrorCode updateRecordReadings(RecordList *list, const char *meterId,
                               int previousReading, int currentReading);

/* Removes a record. Returns OK or ERR_NOT_FOUND. */
ErrorCode deleteRecord(RecordList *list, const char *meterId);

/* Sorts the list from highest to lowest unitsConsumed. */
void sortByConsumptionDescending(RecordList *list);

#ifdef __cplusplus
}
#endif

#endif
