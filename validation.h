#ifndef VALIDATION_H
#define VALIDATION_H

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Meter id: 1 to METER_ID_MAX_LEN characters, letters, digits, '-' or '_'.
   Returns 1 if valid, 0 otherwise. */
int isValidMeterId(const char *meterId);

/* Unit name: 1 to UNIT_NAME_MAX_LEN characters, letters, digits, space,
   '-' or '_'. It must not start with a space. Returns 1 if valid, 0 otherwise. */
int isValidUnitName(const char *unitName);

/* Readings must be 0..MAX_READING and current must not be less than previous.
   Returns OK or ERR_INVALID_INPUT. */
ErrorCode validateMeterReadings(int previousReading, int currentReading);

#ifdef __cplusplus
}
#endif

#endif
