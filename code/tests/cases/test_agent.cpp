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
#include <fossil/si/framework.h>
#include <fossil/maip/framework.h>

// * * * * * * * * * * * * * * * * * * * * * * * *
// * Fossil Logic Test Utilities
// * * * * * * * * * * * * * * * * * * * * * * * *
// Setup steps for things like test fixtures and
// mock objects are set here.
// * * * * * * * * * * * * * * * * * * * * * * * *

// Define the test suite and add test cases
FOSSIL_SUITE(cpp_agent_suite);

// Setup function for the test suite
FOSSIL_SETUP(cpp_agent_suite)
{
    // Setup code here
}

// Teardown function for the test suite
FOSSIL_TEARDOWN(cpp_agent_suite)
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

typedef struct cpp_agent_test_context {
    size_t calls;
    size_t stop_after;
    int stop_status;
} cpp_agent_test_context_t;

static int cpp_agent_test_step(fossil_si_chat_history_t *history,
                                             void *user_data)
{
    cpp_agent_test_context_t *context = (cpp_agent_test_context_t *)user_data;
    (void)history;
    context->calls++;
    if (context->stop_after != 0 && context->calls >= context->stop_after)
        return context->stop_status;
    return 0;
}

FOSSIL_TEST(cpp_test_si_agent_runs_to_max_steps)
{
    cpp_agent_test_context_t context = {0, 0, 0};
    fossil_si_agent_t agent;
    int status = fossil::si::Agent::init(
        &agent, "You are a test agent.", cpp_agent_test_step, &context, 3);
    ASSUME_ITS_TRUE(status == 0);

    status = fossil::si::Agent::run(&agent, "Run the test loop.");
    ASSUME_ITS_TRUE(status == 0);
    ASSUME_ITS_TRUE(context.calls == 3);
    fossil::si::Agent::free(&agent);
}

FOSSIL_TEST(cpp_test_si_agent_stops_on_step_status)
{
    int stop_status = (int)1;
    cpp_agent_test_context_t context = {0, 2, stop_status};
    fossil_si_agent_t agent;
    int status = fossil::si::Agent::init(
        &agent, NULL, cpp_agent_test_step, &context, 5);
    ASSUME_ITS_TRUE(status == 0);

    status = fossil::si::Agent::run(&agent, "Stop after two steps.");
    ASSUME_ITS_TRUE(status == stop_status);
    ASSUME_ITS_TRUE(context.calls == 2);
    fossil::si::Agent::free(&agent);
}

// * * * * * * * * * * * * * * * * * * * * * * * *
// * Fossil Logic Test Pool
// * * * * * * * * * * * * * * * * * * * * * * * *

FOSSIL_TEST_GROUP(cpp_agent_tests)
{
    FOSSIL_ADD_TEST(cpp_agent_suite, cpp_test_si_agent_runs_to_max_steps);
    FOSSIL_ADD_TEST(cpp_agent_suite, cpp_test_si_agent_stops_on_step_status);

    FOSSIL_ADD_SUITE(cpp_agent_suite);
}
