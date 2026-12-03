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
#include <string.h>

// * * * * * * * * * * * * * * * * * * * * * * * *
// * Fossil Logic Test Utilities
// * * * * * * * * * * * * * * * * * * * * * * * *
// Setup steps for things like test fixtures and
// mock objects are set here.
// * * * * * * * * * * * * * * * * * * * * * * * *

// Define the test suite and add test cases
FOSSIL_SUITE(cpp_prompt_suite);

// Setup function for the test suite
FOSSIL_SETUP(cpp_prompt_suite)
{
    // Setup code here
}

// Teardown function for the test suite
FOSSIL_TEARDOWN(cpp_prompt_suite)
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

FOSSIL_TEST(cpp_test_si_prompt_render_substitutes_values)
{
    const char *keys[] = {"name", "task"};
    const char *values[] = {"Ada", "compute"};
    const char *tmpl = "Hello, {{name}}. Please {{task}}.";
    char out[64];
    size_t out_needed = 0;
    int status = fossil::si::Prompt::render(
        tmpl, keys, values, 2, out, sizeof(out), &out_needed);

    ASSUME_ITS_TRUE(status == 0);
    ASSUME_ITS_TRUE(strcmp(out, "Hello, Ada. Please compute.") == 0);
    ASSUME_ITS_TRUE(out_needed == strlen(out) + 1);
}

FOSSIL_TEST(cpp_test_si_prompt_render_queries_required_size)
{
    const char *keys[] = {"item"};
    const char *values[] = {"book"};
    size_t out_needed = 0;
    int status = fossil::si::Prompt::render(
        "A {{item}}", keys, values, 1, NULL, 0, &out_needed);

    ASSUME_ITS_TRUE(status == 0);
    ASSUME_ITS_TRUE(out_needed == strlen("A book") + 1);
}

// * * * * * * * * * * * * * * * * * * * * * * * *
// * Fossil Logic Test Pool
// * * * * * * * * * * * * * * * * * * * * * * * *

FOSSIL_TEST_GROUP(cpp_prompt_tests)
{
    FOSSIL_ADD_TEST(cpp_prompt_suite, cpp_test_si_prompt_render_substitutes_values);
    FOSSIL_ADD_TEST(cpp_prompt_suite, cpp_test_si_prompt_render_queries_required_size);

    FOSSIL_ADD_SUITE(cpp_prompt_suite);
}
