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
FOSSIL_SUITE(c_agent_suite);

// Setup function for the test suite
FOSSIL_SETUP(c_agent_suite)
{
    // Setup code here
}

// Teardown function for the test suite
FOSSIL_TEARDOWN(c_agent_suite)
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

typedef struct c_agent_test_context {
    size_t calls;
    size_t stop_after;
    int stop_status;
} c_agent_test_context_t;

static int c_agent_test_step(fossil_si_chat_history_t *history,
                                             void *user_data)
{
    c_agent_test_context_t *context = (c_agent_test_context_t *)user_data;
    (void)history;
    context->calls++;
    if (context->stop_after != 0 && context->calls >= context->stop_after)
        return context->stop_status;
    return 0;
}

FOSSIL_TEST(c_test_si_agent_runs_to_max_steps)
{
    c_agent_test_context_t context = {0, 0, 0};
    fossil_si_agent_t agent;
    int status = fossil_si_agent_init(
        &agent, "You are a test agent.", c_agent_test_step, &context, 3);
    ASSUME_ITS_TRUE(status == 0);

    status = fossil_si_agent_run(&agent, "Run the test loop.");
    ASSUME_ITS_TRUE(status == 0);
    ASSUME_ITS_TRUE(context.calls == 3);
    fossil_si_agent_free(&agent);
}

FOSSIL_TEST(c_test_si_agent_stops_on_step_status)
{
    int stop_status = (int)1;
    c_agent_test_context_t context = {0, 2, stop_status};
    fossil_si_agent_t agent;
    int status = fossil_si_agent_init(
        &agent, NULL, c_agent_test_step, &context, 5);
    ASSUME_ITS_TRUE(status == 0);

    status = fossil_si_agent_run(&agent, "Stop after two steps.");
    ASSUME_ITS_TRUE(status == stop_status);
    ASSUME_ITS_TRUE(context.calls == 2);
    fossil_si_agent_free(&agent);
}

// * * * * * * * * * * * * * * * * * * * * * * * *
// * Fossil Logic Test Pool
// * * * * * * * * * * * * * * * * * * * * * * * *

FOSSIL_TEST_GROUP(c_agent_tests)
{
    FOSSIL_ADD_TEST(c_agent_suite, c_test_si_agent_runs_to_max_steps);
    FOSSIL_ADD_TEST(c_agent_suite, c_test_si_agent_stops_on_step_status);

    FOSSIL_ADD_SUITE(c_agent_suite);
}
