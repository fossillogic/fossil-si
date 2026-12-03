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
#ifndef FOSSIL_SI_CHAT_H
#define FOSSIL_SI_CHAT_H

#include "framework.h"
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* -------------------------------------------------------------------------- */
/* Message roles                                                              */
/* -------------------------------------------------------------------------- */

typedef enum fossil_si_chat_role {
    FOSSIL_SI_CHAT_ROLE_SYSTEM = 0,
    FOSSIL_SI_CHAT_ROLE_USER,
    FOSSIL_SI_CHAT_ROLE_ASSISTANT,
    FOSSIL_SI_CHAT_ROLE_TOOL,
    FOSSIL_SI_CHAT_ROLE_UNKNOWN
} fossil_si_chat_role_t;

/**
 * @brief Get the string representation of a chat role.
 * @param role Role to convert.
 * @return Role name, or an unknown-role string for unsupported values.
 * @note The returned string is statically allocated and must not be freed.
 */
const char *fossil_si_chat_role_str(fossil_si_chat_role_t role);

/* -------------------------------------------------------------------------- */
/* Single message (caller owns the text buffer)                               */
/* -------------------------------------------------------------------------- */

typedef struct fossil_si_chat_message {
    fossil_si_chat_role_t role;
    char                 *text;   /* owned by this message when created via helpers */
    size_t                length;
} fossil_si_chat_message_t;

/**
 * @brief Create a chat message with a copy of the supplied text.
 * @param role Role assigned to the message.
 * @param text Text to copy into the message.
 * @param out Destination for the created message.
 * @return Status indicating success or failure.
 * @note Free a successfully created message with fossil_si_chat_message_free.
 */
int fossil_si_chat_message_create(fossil_si_chat_role_t role,
                                                 const char *text,
                                                 fossil_si_chat_message_t *out);

/**
 * @brief Release the text owned by a chat message and reset its fields.
 * @param msg Message to release.
 * @return None.
 * @note Intended for messages created by fossil_si_chat_message_create.
 */
void fossil_si_chat_message_free(fossil_si_chat_message_t *msg);

/* -------------------------------------------------------------------------- */
/* Conversation history (dynamic array of messages)                           */
/* -------------------------------------------------------------------------- */

typedef struct fossil_si_chat_history {
    fossil_si_chat_message_t *messages;
    size_t                    count;
    size_t                    capacity;
} fossil_si_chat_history_t;

/**
 * @brief Initialize a conversation history.
 * @param hist History object to initialize.
 * @param initial_capacity Requested initial message capacity.
 * @return Status indicating success or failure.
 * @note A capacity of zero may be used when storage should grow on append.
 */
int fossil_si_chat_history_init(fossil_si_chat_history_t *hist,
                                               size_t initial_capacity);

/**
 * @brief Copy a message into the conversation history.
 * @param hist History to append to.
 * @param role Role assigned to the new message.
 * @param text Text to copy into the new message.
 * @return Status indicating success or failure.
 * @note The history owns the copied text until it is cleared or freed.
 */
int fossil_si_chat_history_append(fossil_si_chat_history_t *hist,
                                                 fossil_si_chat_role_t role,
                                                 const char *text);

/**
 * @brief Remove all messages from a conversation history.
 * @param hist History to clear.
 * @return None.
 * @note The history allocation is retained for reuse.
 */
void fossil_si_chat_history_clear(fossil_si_chat_history_t *hist);

/**
 * @brief Release all messages and storage owned by a conversation history.
 * @param hist History to release.
 * @return None.
 * @note The history should be initialized again before reuse.
 */
void fossil_si_chat_history_free(fossil_si_chat_history_t *hist);

/**
 * @brief Format the conversation history into a linear text buffer.
 * @param hist History to format.
 * @param buf Destination buffer, or NULL to query required size.
 * @param buf_size Size of the destination buffer in bytes.
 * @param out_needed Optional destination for the required buffer size.
 * @return Status indicating success or failure.
 * @note Reports the required size when the buffer is NULL or too small.
 */
int fossil_si_chat_history_format(const fossil_si_chat_history_t *hist,
                                                 char *buf, size_t buf_size,
                                                 size_t *out_needed);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

namespace fossil {
namespace si {

class Chat {
public:
    /**
     * @brief Get the string representation of a chat role.
     * @param role Role to convert.
     * @return Role name, or an unknown-role string for unsupported values.
     * @note The returned string is statically allocated and must not be freed.
     */
    static const char *role_str(fossil_si_chat_role_t role) {
        return fossil_si_chat_role_str(role);
    }

    /**
     * @brief Create a chat message with a copy of the supplied text.
     * @param role Role assigned to the message.
     * @param text Text to copy into the message.
     * @param out Destination for the created message.
     * @return Status indicating success or failure.
     * @note Free a successfully created message with message_free.
     */
    static int message_create(fossil_si_chat_role_t role,
                                             const char *text,
                                             fossil_si_chat_message_t *out) {
        return fossil_si_chat_message_create(role, text, out);
    }

    /**
     * @brief Release a chat message and reset its fields.
     * @param msg Message to release.
     * @return None.
     * @note Intended for messages created by message_create.
     */
    static void message_free(fossil_si_chat_message_t *msg) {
        fossil_si_chat_message_free(msg);
    }

    /**
     * @brief Initialize a conversation history.
     * @param hist History object to initialize.
     * @param initial_capacity Requested initial message capacity.
     * @return Status indicating success or failure.
     * @note A capacity of zero may be used when storage should grow on append.
     */
    static int history_init(fossil_si_chat_history_t *hist,
                                           size_t initial_capacity) {
        return fossil_si_chat_history_init(hist, initial_capacity);
    }

    /**
     * @brief Copy a message into the conversation history.
     * @param hist History to append to.
     * @param role Role assigned to the new message.
     * @param text Text to copy into the new message.
     * @return Status indicating success or failure.
     * @note The history owns the copied text until cleared or freed.
     */
    static int history_append(fossil_si_chat_history_t *hist,
                                             fossil_si_chat_role_t role,
                                             const char *text) {
        return fossil_si_chat_history_append(hist, role, text);
    }

    /**
     * @brief Remove all messages from a conversation history.
     * @param hist History to clear.
     * @return None.
     * @note The history allocation is retained for reuse.
     */
    static void history_clear(fossil_si_chat_history_t *hist) {
        fossil_si_chat_history_clear(hist);
    }

    /**
     * @brief Release all messages and storage owned by a conversation history.
     * @param hist History to release.
     * @return None.
     * @note The history should be initialized again before reuse.
     */
    static void history_free(fossil_si_chat_history_t *hist) {
        fossil_si_chat_history_free(hist);
    }

    /**
     * @brief Format the conversation history into a linear text buffer.
     * @param hist History to format.
     * @param buf Destination buffer, or NULL to query required size.
     * @param buf_size Size of the destination buffer in bytes.
     * @param out_needed Optional destination for the required buffer size.
     * @return Status indicating success or failure.
     * @note Reports the required size when the buffer is NULL or too small.
     */
    static int history_format(const fossil_si_chat_history_t *hist,
                                             char *buf, size_t buf_size,
                                             size_t *out_needed) {
        return fossil_si_chat_history_format(hist, buf, buf_size, out_needed);
    }
};

} // namespace si
} // namespace fossil

#endif /* __cplusplus */

#endif /* FOSSIL_SI_CHAT_H */
