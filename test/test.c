#include <stdio.h>
#include <pico/stdlib.h>
#include <stdint.h>
#include <unity.h>

/** @brief Unity hook called before each test. */
void setUp(void) {}

/** @brief Unity hook called after each test. */
void tearDown(void) {}

/** @brief Check that an integer holds its assigned value. */
void test_variable_assignment()
{
    int x = 1;
    TEST_ASSERT_TRUE_MESSAGE(x == 1,"Variable assignment failed.");
}

/** @brief Check that integer multiplication produces the expected result. */
void test_multiplication(void)
{
    int x = 30;
    int y = 6;
    int z = x / y;
    TEST_ASSERT_TRUE_MESSAGE(z == 5, "Multiplication of two integers returned incorrect value.");
}

/** @brief Initialize serial output and run the Unity tests repeatedly. */
int main (void)
{
    stdio_init_all();
    while (1) {
        sleep_ms(5000); // Give time for TTY to attach.
        printf("Start tests\n");
        UNITY_BEGIN();
        RUN_TEST(test_variable_assignment);
        RUN_TEST(test_multiplication);
        sleep_ms(5000);
        UNITY_END();
    }
}
