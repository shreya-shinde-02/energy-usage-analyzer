#ifndef REPORT_H
#define REPORT_H

#include "record.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Usage status limits (kWh). */
#define LOW_LIMIT      100   /* below this is LOW       */
#define NORMAL_LIMIT   300   /* up to this is NORMAL    */
#define HIGH_LIMIT     500   /* up to this is HIGH      */

/* Tiered tariff: units in each slab and the price per unit (Rs). */
#define TIER1_LIMIT    100
#define TIER2_LIMIT    300
#define TIER3_LIMIT    500
#define TIER1_RATE     5.0
#define TIER2_RATE     7.0
#define TIER3_RATE     10.0
#define TIER4_RATE     12.0

/* currentReading - previousReading. */
int calculateUnitsConsumed(int previousReading, int currentReading);

/* Tiered cost for the given units. Returns -1.0 if units is negative. */
double calculateCost(int units);

/* LOW (<100), NORMAL (100-300), HIGH (301-500), CRITICAL (>500). */
UsageStatus determineUsageStatus(int units);

/* Text name of a status, e.g. "CRITICAL". */
const char *statusToString(UsageStatus status);

int calculateTotalUnits(const RecordList *list);

/* Average units per meter. Returns 0.0 for an empty list. */
double calculateAverageUnits(const RecordList *list);

/* Index of the record with the most units, or -1 for an empty list. */
int findHighestConsumerIndex(const RecordList *list);

int countRecordsByStatus(const RecordList *list, UsageStatus status);

void printRecord(const EnergyRecord *record);
void printRecordTable(const RecordList *list);
void printRecordsByStatus(const RecordList *list, UsageStatus status);
void printSummaryReport(const RecordList *list);

#ifdef __cplusplus
}
#endif

#endif
