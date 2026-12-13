#include <stdlib.h>
#include <check.h>
#include "buf.h"

START_TEST(test_init_free)
{
    float *a = NULL;

    ck_assert_uint_eq(buf_capacity(a), 0);
    ck_assert_uint_eq(buf_size(a), 0);

    buf_push(a, 1.3f);

    ck_assert_uint_eq(buf_size(a), 1);
    ck_assert(a[0] == 1.3f);

    buf_free(a);

    ck_assert(a == NULL);
}
END_TEST

START_TEST(test_clear)
{
    float *a = NULL;

    buf_push(a, 1.3f);

    size_t capacity = buf_capacity(a);

    buf_clear(a);

    ck_assert_uint_eq(buf_size(a), 0);
    ck_assert_uint_eq(buf_capacity(a), capacity);
    ck_assert(a != NULL);

    buf_free(a);

    buf_clear(a);

    ck_assert_uint_eq(buf_size(a), 0);
    ck_assert(a == NULL);
}
END_TEST

START_TEST(test_push)
{
    long *a = NULL;

    for (int i = 0; i < 10000; i++)
        buf_push(a, i);

    ck_assert_uint_eq(buf_size(a), 10000);
    ck_assert(buf_capacity(a) >= 10000);

    for (int i = 0; i < 10000; i++)
        ck_assert(a[i] == i);

    buf_free(a);
}
END_TEST

START_TEST(test_grow)
{
    long *a = NULL;

    buf_grow(a, 1000);

    ck_assert_uint_eq(buf_capacity(a), 1000);
    ck_assert_uint_eq(buf_size(a), 0);

    buf_grow(a, 500);

    ck_assert_uint_eq(buf_capacity(a), 1500);
    ck_assert_uint_eq(buf_size(a), 0);

    buf_free(a);
}
END_TEST

START_TEST(test_trunc)
{
    long *a = NULL;

    buf_grow(a, 1000);
    buf_trunc(a, 100);

    ck_assert_uint_eq(buf_capacity(a), 100);
    ck_assert_uint_eq(buf_size(a), 0);

    for (int i = 0; i < 10; i++)
        buf_push(a, i);

    buf_trunc(a, 5);

    ck_assert_uint_eq(buf_capacity(a), 5);
    ck_assert_uint_eq(buf_size(a), 5);

    for (int i = 0; i < 5; i++)
        ck_assert(a[i] == i);

    buf_free(a);
}
END_TEST

START_TEST(test_pop)
{
    float *a = NULL;

    buf_push(a, 1.1f);
    buf_push(a, 1.2f);
    buf_push(a, 1.3f);
    buf_push(a, 1.4f);

    ck_assert_uint_eq(buf_size(a), 4);

    ck_assert(buf_pop(a) == 1.4f);

    buf_trunc(a, 3);

    ck_assert_uint_eq(buf_size(a), 3);

    ck_assert(buf_pop(a) == 1.3f);
    ck_assert(buf_pop(a) == 1.2f);
    ck_assert(buf_pop(a) == 1.1f);

    ck_assert_uint_eq(buf_size(a), 0);

    buf_free(a);
}
END_TEST

int main(void)
{
    Suite *suite = suite_create("Growable Buffer");

    TCase *basic = tcase_create("Basic operations");

    tcase_add_test(basic, test_init_free);
    tcase_add_test(basic, test_clear);
    tcase_add_test(basic, test_push);
    tcase_add_test(basic, test_pop);

    suite_add_tcase(suite, basic);

    TCase *capacity = tcase_create("Capacity");

    tcase_add_test(capacity, test_grow);
    tcase_add_test(capacity, test_trunc);

    suite_add_tcase(suite, capacity);

    SRunner *runner = srunner_create(suite);

    srunner_run_all(runner, CK_VERBOSE);

    int failed = srunner_ntests_failed(runner);

    srunner_free(runner);

    return failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
