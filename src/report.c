#include <stdio.h>

#include "report.h"

int calculateUnitsConsumed(int previousReading, int currentReading)
{
    return currentReading - previousReading;
}

double calculateCost(int units)
{
    double cost = 0.0;

    if (units < 0) {
        return -1.0;
    }

    if (units <= TIER1_LIMIT) {
        cost = units * TIER1_RATE;
    } else if (units <= TIER2_LIMIT) {
        cost = TIER1_LIMIT * TIER1_RATE
             + (units - TIER1_LIMIT) * TIER2_RATE;
    } else if (units <= TIER3_LIMIT) {
        cost = TIER1_LIMIT * TIER1_RATE
             + (TIER2_LIMIT - TIER1_LIMIT) * TIER2_RATE
             + (units - TIER2_LIMIT) * TIER3_RATE;
    } else {
        cost = TIER1_LIMIT * TIER1_RATE
             + (TIER2_LIMIT - TIER1_LIMIT) * TIER2_RATE
             + (TIER3_LIMIT - TIER2_LIMIT) * TIER3_RATE
             + (units - TIER3_LIMIT) * TIER4_RATE;
    }
    return cost;
}

UsageStatus determineUsageStatus(int units)
{
    if (units < LOW_LIMIT) {
        return STATUS_LOW;
    }
    if (units <= NORMAL_LIMIT) {
        return STATUS_NORMAL;
    }
    if (units <= HIGH_LIMIT) {
        return STATUS_HIGH;
    }
    return STATUS_CRITICAL;
}

const char *statusToString(UsageStatus status)
{
    switch (status) {
    case STATUS_LOW:
        return "LOW";
    case STATUS_NORMAL:
        return "NORMAL";
    case STATUS_HIGH:
        return "HIGH";
    case STATUS_CRITICAL:
        return "CRITICAL";
    }
    return "UNKNOWN";
}

int calculateTotalUnits(const RecordList *list)
{
    int total = 0;
    int i = 0;

    if (list == NULL) {
        return 0;
    }
    for (i = 0; i < list->count; i++) {
        total += list->items[i].unitsConsumed;
    }
    return total;
}

double calculateAverageUnits(const RecordList *list)
{
    if (list == NULL || list->count == 0) {
        return 0.0;
    }
    return (double)calculateTotalUnits(list) / list->count;
}

int findHighestConsumerIndex(const RecordList *list)
{
    int best = 0;
    int i = 0;

    if (list == NULL || list->count == 0) {
        return -1;
    }
    for (i = 1; i < list->count; i++) {
        if (list->items[i].unitsConsumed > list->items[best].unitsConsumed) {
            best = i;
        }
    }
    return best;
}

int countRecordsByStatus(const RecordList *list, UsageStatus status)
{
    int count = 0;
    int i = 0;

    if (list == NULL) {
        return 0;
    }
    for (i = 0; i < list->count; i++) {
        if (list->items[i].status == status) {
            count++;
        }
    }
    return count;
}

static void printTableHeader(void)
{
    printf("%-16s %-20s %8s %8s %8s %10s %-9s\n",
           "Meter ID", "Unit Name", "Prev", "Curr", "Units", "Cost(Rs)", "Status");
    printf("--------------------------------------------------------------------------------\n");
}

static void printTableRow(const EnergyRecord *record)
{
    printf("%-16s %-20s %8d %8d %8d %10.2f %-9s\n",
           record->meterId, record->unitName, record->previousReading,
           record->currentReading, record->unitsConsumed,
           record->estimatedCost, statusToString(record->status));
}

void printRecord(const EnergyRecord *record)
{
    if (record == NULL) {
        return;
    }
    printTableHeader();
    printTableRow(record);
}

void printRecordTable(const RecordList *list)
{
    int i = 0;

    if (list == NULL || list->count == 0) {
        printf("No records to display.\n");
        return;
    }
    printTableHeader();
    for (i = 0; i < list->count; i++) {
        printTableRow(&list->items[i]);
    }
}

void printRecordsByStatus(const RecordList *list, UsageStatus status)
{
    int i = 0;
    int shown = 0;

    if (list == NULL) {
        return;
    }
    for (i = 0; i < list->count; i++) {
        if (list->items[i].status == status) {
            if (shown == 0) {
                printTableHeader();
            }
            printTableRow(&list->items[i]);
            shown++;
        }
    }
    if (shown == 0) {
        printf("No meters with status %s.\n", statusToString(status));
    }
}

void printSummaryReport(const RecordList *list)
{
    int highest = findHighestConsumerIndex(list);

    if (highest < 0) {
        printf("No records available for a report.\n");
        return;
    }

    printf("\n===== ENERGY USAGE SUMMARY =====\n");
    printf("Total meters          : %d\n", list->count);
    printf("Total units (kWh)     : %d\n", calculateTotalUnits(list));
    printf("Average units (kWh)   : %.2f\n", calculateAverageUnits(list));
    printf("Highest consumer      : %s (%s) - %d kWh\n",
           list->items[highest].meterId, list->items[highest].unitName,
           list->items[highest].unitsConsumed);
    printf("LOW / NORMAL / HIGH   : %d / %d / %d\n",
           countRecordsByStatus(list, STATUS_LOW),
           countRecordsByStatus(list, STATUS_NORMAL),
           countRecordsByStatus(list, STATUS_HIGH));
    printf("CRITICAL alerts       : %d\n",
           countRecordsByStatus(list, STATUS_CRITICAL));
    printf("================================\n");
}
