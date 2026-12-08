#include "../src/output/command.h"
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>

#include <cmocka.h>

// Demonstrate some basic assertions.
static void test_basic_assertion(void **state) {
    (void)state;
    // Expect two strings not to be equal.
    assert_string_not_equal("hello", "world");
    // Expect equality.
    assert_int_equal(7 * 6, 42);
}

// TEST(ShellTest, EchoHelloWorld) {
//     char buffer[2048];
//     EXPECT_STREQ("Hello, World!", run_command_get_output(
//                                       buffer, (char *)"echo 'Hello,
//                                       World!'"));
// }

// TEST(ShellTest, UnexistingCommandError) {
//     char buffer[2048];
//     EXPECT_STREQ("", run_command_get_output(
//                          buffer, (char *)"acommandthatsurelycantexists123"));
// }

// TEST(ShellTest, LsOutput) {
//     char buffer[2048];
//     EXPECT_STREQ("", run_command_get_output(buffer, (char *)"ls
//     /mnt/media"));
// }

// TEST(ShellTest, SudoPrompt) {
//     // TODO: How to test that prompt gets asked?
//     EXPECT_EQ(0, 1);
// }

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_basic_assertion),
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}
