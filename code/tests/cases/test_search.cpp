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
FOSSIL_SUITE(cpp_search_suite);

// Setup function for the test suite
FOSSIL_SETUP(cpp_search_suite)
{
    // Setup code here
}

// Teardown function for the test suite
FOSSIL_TEARDOWN(cpp_search_suite)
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

FOSSIL_TEST(cpp_test_si_search_vector_metrics)
{
    const float a[] = {1.0f, 2.0f, 3.0f};
    const float b[] = {4.0f, -5.0f, 6.0f};
    const float orthogonal[] = {2.0f, -1.0f, 0.0f};
    const float zero[] = {0.0f, 0.0f, 0.0f};

    ASSUME_ITS_TRUE(fossil_si_search_dot(a, b, 3) == 12.0);
    ASSUME_ITS_TRUE(fossil_si_search_cosine(a, a, 3) > 0.999999);
    ASSUME_ITS_TRUE(fossil_si_search_cosine(a, orthogonal, 3) > -0.000001);
    ASSUME_ITS_TRUE(fossil_si_search_cosine(a, orthogonal, 3) < 0.000001);
    ASSUME_ITS_TRUE(fossil_si_search_cosine(zero, a, 3) == 0.0);
    ASSUME_ITS_TRUE(fossil_si_search_l2(a, b, 3) == 11.0);
}

FOSSIL_TEST(cpp_test_si_search_index_lifecycle)
{
    fossil_si_search_index_t index;
    int status = fossil_si_search_index_init(&index, 4);
    ASSUME_ITS_TRUE(status == 0);
    fossil_si_search_index_free(&index);
}

// * * * * * * * * * * * * * * * * * * * * * * * *
// * Fossil Logic Test Pool
// * * * * * * * * * * * * * * * * * * * * * * * *

FOSSIL_TEST_GROUP(cpp_search_tests)
{
    FOSSIL_ADD_TEST(cpp_search_suite, cpp_test_si_search_vector_metrics);
    FOSSIL_ADD_TEST(cpp_search_suite, cpp_test_si_search_index_lifecycle);

    FOSSIL_ADD_SUITE(cpp_search_suite);
}
