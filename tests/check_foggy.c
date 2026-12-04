#include <stdlib.h>
#include <check.h>

#include "foggy.h"

START_TEST(test_corners) {
    char forest[][5] = {
        {'#', '.', '.', '.', '#'},
        {'.', '.', '.', '.', '.'},
        {'.', '.', '.', '.', '.'},
        {'.', '.', '.', '.', '.'},
        {'#', '.', '.', '.', '#'}
    };
    unsigned int actual = num_squares(5, forest);
    unsigned int expected = 1;
    ck_assert_uint_eq(actual, expected);
} END_TEST


START_TEST(test_four_by_four) {
    char forest[][5] = {
        {'.', '#', '.', '.', '#'},
        {'.', '.', '.', '.', '.'},
        {'.', '.', '.', '.', '.'},
        {'.', '#', '.', '.', '#'},
        {'.', '.', '.', '.', '.'}
    };
    unsigned int actual = num_squares(5, forest);
    unsigned int expected = 1;
    ck_assert_uint_eq(actual, expected);
} END_TEST

START_TEST(test_smallest_square) {
    char forest[][5] = {
        {'.', '.', '.', '.', '.'},
        {'.', '.', '.', '.', '.'},
        {'.', '#', '#', '.', '.'},
        {'.', '#', '#', '.', '.'},
        {'.', '.', '.', '.', '.'}
    };

    unsigned int actual = num_squares(5, forest);
    unsigned int expected = 1;
    ck_assert_uint_eq(actual, expected);
} END_TEST

START_TEST(test_random_trees) {
    char forest[][5] = {
        {'#', '.', '#', '#', '#'},
        {'.', '#', '#', '.', '#'},
        {'#', '#', '.', '#', '#'},
        {'.', '#', '.', '#', '.'},
        {'.', '#', '#', '.', '#'}
    };

    unsigned int actual = num_squares(5, forest);
    unsigned int expected = 1;
    ck_assert_uint_eq(actual, expected);
} END_TEST

START_TEST(test_rotated_six_total_x_two_y_four) {
    char forest[][7] = {
        {'.', '.', '.', '.', '#', '.', '.'},
        {'.', '.', '.', '.', '.', '.', '.'},
        {'#', '.', '.', '.', '.', '.', '.'},
        {'.', '.', '.', '.', '.', '.', '.'},
        {'.', '.', '.', '.', '.', '.', '#'},
        {'.', '.', '.', '.', '.', '.', '.'},
        {'.', '.', '#', '.', '.', '.', '.'}
    };

    unsigned int actual = num_rotated_squares(7, forest);
    unsigned int expected = 1;
    ck_assert_uint_eq(actual, expected);
} END_TEST

START_TEST(test_rotated_six_filled) {
    char forest[][7] = {
        {'#', '#', '#', '#', '#', '#', '#'},
        {'#', '#', '#', '#', '#', '#', '#'},
        {'#', '#', '#', '#', '#', '#', '#'},
        {'#', '#', '#', '#', '#', '#', '#'},
        {'#', '#', '#', '#', '#', '#', '#'},
        {'#', '#', '#', '#', '#', '#', '#'},
        {'#', '#', '#', '#', '#', '#', '#'}
    };

    unsigned int actual = num_rotated_squares(7, forest);
    unsigned int expected = 196;
    ck_assert_uint_eq(actual, expected);
} END_TEST

Suite * Foggy_suite(void) {
    Suite *s = suite_create("Day 3");
    // Core test case
    TCase *tc_core = tcase_create("Core");

    tcase_add_test(tc_core, test_corners);
    tcase_add_test(tc_core, test_four_by_four);
    tcase_add_test(tc_core, test_smallest_square);
    tcase_add_test(tc_core, test_random_trees);

    tcase_add_test(tc_core, test_rotated_six_total_x_two_y_four);
    tcase_add_test(tc_core, test_rotated_six_filled);

    suite_add_tcase(s, tc_core);

    return s;
}

int main(void) {
    int num_failed;
    Suite *s;
    SRunner *sr;

    s = Foggy_suite();
    sr = srunner_create(s);

    srunner_run_all(sr, CK_VERBOSE);
    num_failed = srunner_ntests_failed(sr);
    srunner_free(sr);
    return num_failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}

