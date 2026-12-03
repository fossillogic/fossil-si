/**
 * -----------------------------------------------------------------------------
 * Project: Fossil Logic
 *
 * This file is part of the Fossil Logic project, which aims to develop
 * high-performance, cross-platform applications and libraries. The code
 * contained herein is licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License. You may obtain
 * a copy of the License at:
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied. See the
 * License for the specific language governing permissions and limitations
 * under the License.
 *
 * Author: Michael Gene Brockus (Dreamer)
 * Date: 04/05/2013
 *
 * Copyright (C) 2013-Current Fossil Logic. All rights reserved.
 * -----------------------------------------------------------------------------
 */
#include <fossil/maip/framework.h>
#include <fossil/si/framework.h>

// * * * * * * * * * * * * * * * * * * * * * * * *
// * Fossil Logic Test Utilities
// * * * * * * * * * * * * * * * * * * * * * * * *
// Setup steps for things like test fixtures and
// mock objects are set here.
// * * * * * * * * * * * * * * * * * * * * * * * *

// Define the test suite and add test cases
FOSSIL_SUITE(cpp_nlp_suite);

// Setup function for the test suite
FOSSIL_SETUP(cpp_nlp_suite)
{
    // Setup code here
}

// Teardown function for the test suite
FOSSIL_TEARDOWN(cpp_nlp_suite)
{
    // Teardown code here
}

// * * * * * * * * * * * * * * * * * * * * * * * *
// * Fossil Logic Test Cases
// * * * * * * * * * * * * * * * * * * * * * * * *
// The test cases below are provided as samples, inspired
// by the Meson build system's approach of using test cases
// as samples for library usage.
// * * * * * * * * * * * * * * * * * * * * * * * *

FOSSIL_TEST(cpp_test_si_nlp_tolower_ascii)
{
    char text[] = "Fossil Logic 123!";
    int status = fossil_si_nlp_tolower_ascii(text, sizeof(text) - 1);

    ASSUME_ITS_TRUE(status == 0);
    ASSUME_ITS_TRUE(strcmp(text, "fossil logic 123!") == 0);
}

FOSSIL_TEST(cpp_test_si_nlp_char_histogram)
{
    uint32_t histogram[256] = {0};
    int status = fossil_si_nlp_char_histogram("abaca", histogram);

    ASSUME_ITS_TRUE(status == 0);
    ASSUME_ITS_TRUE(histogram[(unsigned char)'a'] == 3);
    ASSUME_ITS_TRUE(histogram[(unsigned char)'b'] == 1);
    ASSUME_ITS_TRUE(histogram[(unsigned char)'c'] == 1);
    ASSUME_ITS_TRUE(histogram[(unsigned char)'z'] == 0);
}

FOSSIL_TEST(cpp_test_si_nlp_jaccard)
{
    fossil_si_nlp_token_t tokens_a[4];
    fossil_si_nlp_token_t tokens_b[4];
    size_t count_a = 0;
    size_t count_b = 0;
    int status = fossil_si_nlp_tokenize(
        "red blue", tokens_a, 4, &count_a);
    ASSUME_ITS_TRUE(status == 0);

    status = fossil_si_nlp_tokenize("blue green", tokens_b, 4, &count_b);
    ASSUME_ITS_TRUE(status == 0);

    double similarity = fossil_si_nlp_jaccard(tokens_a, count_a,
                                               tokens_b, count_b);
    ASSUME_ITS_TRUE(similarity > 0.32 && similarity < 0.34);
}

// * * * * * * * * * * * * * * * * * * * * * * * *
// * Fossil Logic Test Pool
// * * * * * * * * * * * * * * * * * * * * * * * *

FOSSIL_TEST_GROUP(cpp_nlp_tests)
{
    FOSSIL_ADD_TEST(cpp_nlp_suite, cpp_test_si_nlp_tolower_ascii);
    FOSSIL_ADD_TEST(cpp_nlp_suite, cpp_test_si_nlp_char_histogram);
    FOSSIL_ADD_TEST(cpp_nlp_suite, cpp_test_si_nlp_jaccard);

    FOSSIL_ADD_SUITE(cpp_nlp_suite);
}
