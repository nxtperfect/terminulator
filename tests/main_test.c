#include "../src/output/command.h"
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>

#include <cmocka.h>
#include <stdio.h>

static void test_basic_assertion(void **state) {
    (void)state;
    assert_string_not_equal("hello", "world");

    assert_int_equal(7 * 6, 42);
}

static void test_basic_ls(void **state) {
    (void)state;

    assert_string_equal(
        "bin\nboot\nbtrbk_snapshots\n@cache\ncache\ndev\nefi\netc\ngnu\n@"
        "home\nhome\nlib\nlib64\n@log\nlog\nmedia\nmnt\nopt\nproc\n@"
        "root\nroot\nrun\nsbin\nsrv\nsys\ntmp\nusr\nvar\n",
        run_command_get_output((char *)"ls /"));
}

static void test_fetch(void **state) {

    (void)state;

    assert_string_not_equal("Command failed to execute.",
                            run_command_get_output((char *)"pfetch"));
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_basic_assertion),
        cmocka_unit_test(test_basic_ls),
        cmocka_unit_test(test_fetch),
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}
