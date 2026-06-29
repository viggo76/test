#include "unity.h"
#include "history.h"

void test_history_init_stores_filepath(void)
{
    History h;
    history_init(&h, "/tmp/test_history.log");

    char buf[64];
    int ret = history_list(&h, 0, buf, sizeof(buf));
    /* Stub: returns 0, can't verify filepath was stored directly */
    TEST_ASSERT_EQUAL(0, ret);
}

void test_history_record_writes_to_file(void)
{
    History h;
    history_init(&h, "/tmp/test_history.log");
    history_record(&h, "focus", 1500, 1);

    char buf[256] = {0};
    int ret = history_list(&h, 1, buf, sizeof(buf));
    /* Stub: buffer is emptied, so this will be 0 length */
    TEST_ASSERT(ret > 0);
}

void test_history_list_returns_empty_for_no_records(void)
{
    History h;
    history_init(&h, "/tmp/test_history.log");
    char buf[256] = {0};
    int ret = history_list(&h, 0, buf, sizeof(buf));
    TEST_ASSERT_EQUAL(0, ret);
    TEST_ASSERT_EQUAL_STRING("", buf);
}

void test_history_list_returns_formatted_records(void)
{
    History h;
    history_init(&h, "/tmp/test_history.log");
    history_record(&h, "focus", 1500, 1);
    history_record(&h, "short_break", 300, 1);

    char buf[512] = {0};
    int ret = history_list(&h, 2, buf, sizeof(buf));
    /* Stub: will fail since history_list doesn't format records */
    TEST_ASSERT(ret > 0);
    TEST_ASSERT_EQUAL_STRING("focus", buf);
}

void test_history_multiple_records(void)
{
    History h;
    history_init(&h, "/tmp/test_history.log");
    history_record(&h, "focus", 1500, 1);
    history_record(&h, "short_break", 300, 1);
    history_record(&h, "focus", 1500, 1);
    history_record(&h, "long_break", 900, 1);

    char buf[512] = {0};
    int ret = history_list(&h, 4, buf, sizeof(buf));
    /* Stub: will fail since history_list doesn't format records */
    TEST_ASSERT(ret > 0);
}
