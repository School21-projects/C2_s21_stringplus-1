#ifndef STRING_SUITE_H
#define STRING_SUITE_H

#include <check.h>
#include <errno.h>
#include <stddef.h>

Suite *string_suite(void);
Suite *sprintf_suite(void);
Suite *sscanf_suite(void);
Suite *bonus_suite(void);

#endif
