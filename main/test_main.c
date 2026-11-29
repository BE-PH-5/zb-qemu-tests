#include <stdio.h>          // printf
#include "unity.h"          // TEST_ASSERT_... macros, RUN_TEST
#include "zb_logic.h"       // the functions under test

void setUp(void) {}         // Unity runs this before each test (nothing needed)
void tearDown(void) {}      // and this after each test

static void test_hx711_positive(void)       { TEST_ASSERT_EQUAL_INT32(0x7FFFFF, zb_hx711_sign_extend(0x7FFFFF)); }   // largest positive
static void test_hx711_minus_one(void)      { TEST_ASSERT_EQUAL_INT32(-1, zb_hx711_sign_extend(0xFFFFFF)); }         // all 24 bits set = -1
static void test_hx711_most_negative(void)  { TEST_ASSERT_EQUAL_INT32(-8388608, zb_hx711_sign_extend(0x800000)); }   // -2^23
static void test_hx711_ignores_upper_byte(void) { TEST_ASSERT_EQUAL_INT32(5, zb_hx711_sign_extend(0xAB000005)); }   // junk in the top byte is dropped

static void test_hx711_units(void)
{   /* 10000 counts above tare at 420 counts/gram = 23.8095 g */
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 23.8095f, zb_hx711_units(12000, 2000, 420.0f));
}

static void test_sonar_cm(void)
{
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 10.0f, zb_sonar_cm(580));      // 580 us -> 10 cm
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 400.0f, zb_sonar_cm(23200));   // 23200 us -> 400 cm (sensor max)
}

static void test_mcp_reg_bank1(void)
{
    TEST_ASSERT_EQUAL_HEX8(0x0A, zb_mcp_reg(0, 0x0A));   /* OLATA */
    TEST_ASSERT_EQUAL_HEX8(0x19, zb_mcp_reg(1, 0x09));   /* GPIOB */
}

static void test_mcp_pulse_high_3_ticks(void)
{
    uint8_t buf[31];                                      // room for 30 ticks + 1 rest byte
    const uint8_t expect[] = {0x05, 0x05, 0x05, 0x04};   /* GPA0 high x3, GPA2 stays high */
    size_t n = zb_mcp_pulse_bytes(0x04, 0x01, true, 3, buf, sizeof buf);
    TEST_ASSERT_EQUAL_UINT32(4, n);                       // 3 active bytes + 1 rest byte
    TEST_ASSERT_EQUAL_HEX8_ARRAY(expect, buf, 4);         // and they're the right bytes
}

static void test_mcp_pulse_rejects_too_long(void)
{
    uint8_t buf[31];
    TEST_ASSERT_EQUAL_UINT32(0, zb_mcp_pulse_bytes(0, 1, true, 30, buf, 30));  /* needs 31 */
    TEST_ASSERT_EQUAL_UINT32(0, zb_mcp_pulse_bytes(0, 1, true, 0, buf, 31));   // 0 ticks is refused too
}

void app_main(void)
{
    printf("ZB_TESTS_START\n");                   // marker pytest waits for
    UNITY_BEGIN();                                // start counting tests
    RUN_TEST(test_hx711_positive);
    RUN_TEST(test_hx711_minus_one);
    RUN_TEST(test_hx711_most_negative);
    RUN_TEST(test_hx711_ignores_upper_byte);
    RUN_TEST(test_hx711_units);
    RUN_TEST(test_sonar_cm);
    RUN_TEST(test_mcp_reg_bank1);
    RUN_TEST(test_mcp_pulse_high_3_ticks);
    RUN_TEST(test_mcp_pulse_rejects_too_long);
    int failures = UNITY_END();                   // prints "N Tests F Failures I Ignored"
    printf("ZB_TESTS_DONE failures=%d\n", failures);   // marker pytest checks last
}