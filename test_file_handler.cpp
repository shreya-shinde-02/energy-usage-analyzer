#include <cstdio>
#include <gtest/gtest.h>

extern "C" {
#include "file_handler.h"
#include "record.h"
}

static const char *TEST_FILE = "build/test_records.tmp";

TEST(FileHandler, SaveThenLoadKeepsRecords)
{
    RecordList saved;
    RecordList loaded;
    initRecordList(&saved);
    addRecord(&saved, "MTR001", "Lab-1", 1000, 1080);
    addRecord(&saved, "MTR002", "Block A", 200, 900);

    ASSERT_EQ(OK, saveRecordsToFile(&saved, TEST_FILE));
    ASSERT_EQ(OK, loadRecordsFromFile(&loaded, TEST_FILE));

    EXPECT_EQ(2, loaded.count);
    EXPECT_STREQ("Block A", loaded.items[1].unitName);
    EXPECT_EQ(700, loaded.items[1].unitsConsumed);
    std::remove(TEST_FILE);
}

TEST(FileHandler, LoadingMissingFileReturnsFileError)
{
    RecordList list;

    EXPECT_EQ(ERR_FILE_IO, loadRecordsFromFile(&list, "build/no_such_file.tmp"));
    EXPECT_EQ(0, list.count);
}
