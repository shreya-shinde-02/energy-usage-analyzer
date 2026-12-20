#ifndef COMMON_H
#define COMMON_H

/* Shared constants and the error codes used by every module. */

#define MAX_RECORDS        100
#define METER_ID_MAX_LEN   15
#define UNIT_NAME_MAX_LEN  31
#define MAX_READING        1000000
#define DATA_FILE_PATH     "data/energy_records.txt"

typedef enum {
    OK = 0,
    ERR_INVALID_INPUT,
    ERR_DUPLICATE_ID,
    ERR_NOT_FOUND,
    ERR_STORAGE_FULL,
    ERR_FILE_IO,
    ERR_NULL_POINTER
} ErrorCode;

#endif
