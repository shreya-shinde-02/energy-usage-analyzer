#include <ctype.h>
#include <string.h>

#include "validation.h"

int isValidMeterId(const char *meterId)
{
    size_t length = 0;
    size_t i = 0;

    if (meterId == NULL) {
        return 0;
    }

    length = strlen(meterId);
    if (length == 0 || length > METER_ID_MAX_LEN) {
        return 0;
    }

    for (i = 0; i < length; i++) {
        unsigned char ch = (unsigned char)meterId[i];
        if (!isalnum(ch) && ch != '-' && ch != '_') {
            return 0;
        }
    }
    return 1;
}

int isValidUnitName(const char *unitName)
{
    size_t length = 0;
    size_t i = 0;

    if (unitName == NULL) {
        return 0;
    }

    length = strlen(unitName);
    if (length == 0 || length > UNIT_NAME_MAX_LEN || unitName[0] == ' ') {
        return 0;
    }

    for (i = 0; i < length; i++) {
        unsigned char ch = (unsigned char)unitName[i];
        if (!isalnum(ch) && ch != ' ' && ch != '-' && ch != '_') {
            return 0;
        }
    }
    return 1;
}

ErrorCode validateMeterReadings(int previousReading, int currentReading)
{
    if (previousReading < 0 || currentReading < 0) {
        return ERR_INVALID_INPUT;
    }
    if (previousReading > MAX_READING || currentReading > MAX_READING) {
        return ERR_INVALID_INPUT;
    }
    if (currentReading < previousReading) {
        return ERR_INVALID_INPUT;
    }
    return OK;
}
