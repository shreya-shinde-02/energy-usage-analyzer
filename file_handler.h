#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H

#include "record.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Writes all records to a text file, one per line:
   meterId,unitName,previousReading,currentReading
   Returns OK, ERR_NULL_POINTER or ERR_FILE_IO. */
ErrorCode saveRecordsToFile(const RecordList *list, const char *path);

/* Reads records from a file written by saveRecordsToFile.
   Lines that are empty or start with '#' are skipped.
   Returns OK, ERR_NULL_POINTER, ERR_FILE_IO (cannot open the file) or the
   error of the first bad line (the list is left empty in that case). */
ErrorCode loadRecordsFromFile(RecordList *list, const char *path);

#ifdef __cplusplus
}
#endif

#endif
