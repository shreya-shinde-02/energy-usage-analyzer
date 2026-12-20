#include <gtest/gtest.h>

extern "C" {
#include "record.h"
#include "report.h"
}

TEST(AddRecord, ValidRecordIsAddedWithCalculatedValues)
{
    RecordList list;
    initRecordList(&list);

    EXPECT_EQ(OK, addRecord(&list, "MTR001", "Lab-1", 1000, 1150));
    ASSERT_EQ(1, list.count);
    EXPECT_EQ(150, list.items[0].unitsConsumed);
    EXPECT_EQ(STATUS_NORMAL, list.items[0].status);
}

TEST(AddRecord, DuplicateIdIsRejected)
{
    RecordList list;
    initRecordList(&list);
    addRecord(&list, "MTR001", "Lab-1", 0, 50);

    EXPECT_EQ(ERR_DUPLICATE_ID, addRecord(&list, "MTR001", "Lab-2", 0, 60));
    EXPECT_EQ(1, list.count);
}

TEST(AddRecord, InvalidReadingsAreRejected)
{
    RecordList list;
    initRecordList(&list);

    EXPECT_EQ(ERR_INVALID_INPUT, addRecord(&list, "MTR001", "Lab-1", 500, 100));
    EXPECT_EQ(0, list.count);
}

TEST(FindRecordById, ExistingIdReturnsItsIndex)
{
    RecordList list;
    initRecordList(&list);
    addRecord(&list, "MTR001", "Lab-1", 0, 50);
    addRecord(&list, "MTR002", "Lab-2", 0, 80);

    EXPECT_EQ(1, findRecordById(&list, "MTR002"));
}

TEST(FindRecordById, MissingIdReturnsMinusOne)
{
    RecordList list;
    initRecordList(&list);
    addRecord(&list, "MTR001", "Lab-1", 0, 50);

    EXPECT_EQ(-1, findRecordById(&list, "MTR999"));
}

TEST(FindRecordById, EmptyListReturnsMinusOne)
{
    RecordList list;
    initRecordList(&list);

    EXPECT_EQ(-1, findRecordById(&list, "MTR001"));
}
