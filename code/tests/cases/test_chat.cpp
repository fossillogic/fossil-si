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
FOSSIL_SUITE(cpp_chat_suite);

// Setup function for the test suite
FOSSIL_SETUP(cpp_chat_suite)
{
    // Setup code here
}

// Teardown function for the test suite
FOSSIL_TEARDOWN(cpp_chat_suite)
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

FOSSIL_TEST(cpp_test_si_chat_role_strings)
{
    ASSUME_ITS_TRUE(strcmp(fossil_si_chat_role_str(FOSSIL_SI_CHAT_ROLE_SYSTEM),
                           "system") == 0);
    ASSUME_ITS_TRUE(strcmp(fossil_si_chat_role_str(FOSSIL_SI_CHAT_ROLE_USER),
                           "user") == 0);
    ASSUME_ITS_TRUE(strcmp(fossil_si_chat_role_str(FOSSIL_SI_CHAT_ROLE_ASSISTANT),
                           "assistant") == 0);
    ASSUME_ITS_TRUE(strcmp(fossil_si_chat_role_str(FOSSIL_SI_CHAT_ROLE_TOOL),
                           "tool") == 0);
    ASSUME_ITS_TRUE(fossil_si_chat_role_str(FOSSIL_SI_CHAT_ROLE_UNKNOWN) != NULL);
}

FOSSIL_TEST(cpp_test_si_chat_message_create_and_free)
{
    const char *text = "Hello from chat.";
    fossil_si_chat_message_t message;
    int status = fossil_si_chat_message_create(
        FOSSIL_SI_CHAT_ROLE_USER, text, &message);
    ASSUME_ITS_TRUE(status == 0);
    ASSUME_ITS_TRUE(message.role == FOSSIL_SI_CHAT_ROLE_USER);
    ASSUME_ITS_TRUE(message.length == strlen(text));
    ASSUME_ITS_TRUE(message.text != NULL);
    ASSUME_ITS_TRUE(message.text != text);
    ASSUME_ITS_TRUE(strcmp(message.text, text) == 0);

    fossil_si_chat_message_free(&message);
    ASSUME_ITS_TRUE(message.text == NULL);
    ASSUME_ITS_TRUE(message.length == 0);
}

FOSSIL_TEST(cpp_test_si_chat_history_append_format_and_clear)
{
    fossil_si_chat_history_t history;
    int status = fossil_si_chat_history_init(&history, 1);
    ASSUME_ITS_TRUE(status == 0);

    status = fossil_si_chat_history_append(
        &history, FOSSIL_SI_CHAT_ROLE_USER, "What is the answer?");
    ASSUME_ITS_TRUE(status == 0);
    status = fossil_si_chat_history_append(
        &history, FOSSIL_SI_CHAT_ROLE_ASSISTANT, "The answer is 42.");
    ASSUME_ITS_TRUE(status == 0);
    ASSUME_ITS_TRUE(history.count == 2);
    ASSUME_ITS_TRUE(history.messages[0].role == FOSSIL_SI_CHAT_ROLE_USER);
    ASSUME_ITS_TRUE(history.messages[1].role == FOSSIL_SI_CHAT_ROLE_ASSISTANT);

    size_t needed = 0;
    status = fossil_si_chat_history_format(&history, NULL, 0, &needed);
    ASSUME_ITS_TRUE(status == 0);
    ASSUME_ITS_TRUE(needed > 1);

    char *formatted = (char *)malloc(needed);
    ASSUME_ITS_TRUE(formatted != NULL);
    status = fossil_si_chat_history_format(&history, formatted, needed, &needed);
    ASSUME_ITS_TRUE(status == 0);
    ASSUME_ITS_TRUE(strstr(formatted, "What is the answer?") != NULL);
    ASSUME_ITS_TRUE(strstr(formatted, "The answer is 42.") != NULL);
    free(formatted);

    size_t capacity = history.capacity;
    fossil_si_chat_history_clear(&history);
    ASSUME_ITS_TRUE(history.count == 0);
    ASSUME_ITS_TRUE(history.capacity == capacity);
    status = fossil_si_chat_history_append(
        &history, FOSSIL_SI_CHAT_ROLE_SYSTEM, "Reusable history.");
    ASSUME_ITS_TRUE(status == 0);
    ASSUME_ITS_TRUE(history.count == 1);

    fossil_si_chat_history_free(&history);
}

// * * * * * * * * * * * * * * * * * * * * * * * *
// * Fossil Logic Test Pool
// * * * * * * * * * * * * * * * * * * * * * * * *

FOSSIL_TEST_GROUP(cpp_chat_tests)
{
    FOSSIL_ADD_TEST(cpp_chat_suite, cpp_test_si_chat_role_strings);
    FOSSIL_ADD_TEST(cpp_chat_suite, cpp_test_si_chat_message_create_and_free);
    FOSSIL_ADD_TEST(cpp_chat_suite, cpp_test_si_chat_history_append_format_and_clear);

    FOSSIL_ADD_SUITE(cpp_chat_suite);
}
