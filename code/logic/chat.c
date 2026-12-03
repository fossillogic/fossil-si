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
#include "fossil/si/chat.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#define FOSSIL_SI_CHAT_MAX_MESSAGE_LENGTH (1024U * 1024U)
#define FOSSIL_SI_CHAT_MAX_HISTORY_LENGTH (16U * 1024U * 1024U)
#define FOSSIL_SI_CHAT_MAX_HISTORY_MESSAGES 1024U

/* Return -4 for input exceeding the configured limit. */
static int fossil_si_chat_message_length(const char *text, size_t *length)
{
    for (size_t i = 0; i <= FOSSIL_SI_CHAT_MAX_MESSAGE_LENGTH; i++) {
        if (text[i] == '\0') {
            *length = i;
            return 0;
        }
    }
    return -4;
}

const char *fossil_si_chat_role_str(fossil_si_chat_role_t role)
{
    switch (role) {
        case FOSSIL_SI_CHAT_ROLE_SYSTEM:    return "system";
        case FOSSIL_SI_CHAT_ROLE_USER:      return "user";
        case FOSSIL_SI_CHAT_ROLE_ASSISTANT: return "assistant";
        case FOSSIL_SI_CHAT_ROLE_TOOL:      return "tool";
        default:                            return "unknown";
    }
}

int fossil_si_chat_message_create(fossil_si_chat_role_t role,
                                                 const char *text,
                                                 fossil_si_chat_message_t *out)
{
    if (!text || !out) return -1;

    size_t len;
    int st = fossil_si_chat_message_length(text, &len);
    if (st != 0) return st;

    char *copy = (char *)malloc(len + 1);
    if (!copy) return -3;

    memcpy(copy, text, len + 1);
    out->role   = role;
    out->text   = copy;
    out->length = len;
    return 0;
}

void fossil_si_chat_message_free(fossil_si_chat_message_t *msg)
{
    if (!msg) return;
    free(msg->text);
    msg->text   = NULL;
    msg->length = 0;
}

int fossil_si_chat_history_init(fossil_si_chat_history_t *hist,
                                               size_t initial_capacity)
{
    if (!hist) return -1;
    hist->messages = NULL;
    hist->count    = 0;
    hist->capacity = 0;

    if (initial_capacity == 0) initial_capacity = 8;

    hist->messages = (fossil_si_chat_message_t *)calloc(initial_capacity,
                                                        sizeof(fossil_si_chat_message_t));
    if (!hist->messages) return -3;
    hist->capacity = initial_capacity;
    return 0;
}

int fossil_si_chat_history_append(fossil_si_chat_history_t *hist,
                                                 fossil_si_chat_role_t role,
                                                 const char *text)
{
    if (!hist || !text) return -1;

    size_t text_length;
    int st = fossil_si_chat_message_length(text, &text_length);
    if (st != 0) return st;

    if (hist->count >= FOSSIL_SI_CHAT_MAX_HISTORY_MESSAGES) return -4;

    size_t history_length = 0;
    for (size_t i = 0; i < hist->count; i++) {
        if (hist->messages[i].length > FOSSIL_SI_CHAT_MAX_HISTORY_LENGTH - history_length) {
            return -4;
        }
        history_length += hist->messages[i].length;
    }
    if (text_length > FOSSIL_SI_CHAT_MAX_HISTORY_LENGTH - history_length) return -4;

    if (hist->count >= hist->capacity) {
        if (hist->capacity > SIZE_MAX / 2) return -2;
        size_t new_cap = hist->capacity ? hist->capacity * 2 : 8;
        if (new_cap > SIZE_MAX / sizeof(*hist->messages)) return -2;
        fossil_si_chat_message_t *n = (fossil_si_chat_message_t *)realloc(
            hist->messages, new_cap * sizeof(fossil_si_chat_message_t));
        if (!n) return -3;
        hist->messages = n;
        hist->capacity = new_cap;
    }

    st = fossil_si_chat_message_create(role, text,
                                       &hist->messages[hist->count]);
    if (st != 0) return st;
    hist->count++;
    return 0;
}

void fossil_si_chat_history_clear(fossil_si_chat_history_t *hist)
{
    if (!hist) return;
    for (size_t i = 0; i < hist->count; i++) {
        fossil_si_chat_message_free(&hist->messages[i]);
    }
    hist->count = 0;
}

void fossil_si_chat_history_free(fossil_si_chat_history_t *hist)
{
    if (!hist) return;
    fossil_si_chat_history_clear(hist);
    free(hist->messages);
    hist->messages = NULL;
    hist->capacity = 0;
}

int fossil_si_chat_history_format(const fossil_si_chat_history_t *hist,
                                                 char *buf, size_t buf_size,
                                                 size_t *out_needed)
{
    if (!hist) return -1;

    /* Reserve the terminating null byte before accumulating message sizes. */
    size_t needed = 1;
    for (size_t i = 0; i < hist->count; i++) {
        const fossil_si_chat_message_t *m = &hist->messages[i];
        /* "role: text\n" */
        size_t role_length = strlen(fossil_si_chat_role_str(m->role));
        if (needed > SIZE_MAX - role_length) return -2;
        needed += role_length;
        if (needed > SIZE_MAX - 2) return -2;
        needed += 2;
        size_t text_length = m->text ? m->length : 0;
        if (needed > SIZE_MAX - text_length) return -2;
        needed += text_length;
        if (needed > SIZE_MAX - 1) return -2;
        needed++;
    }

    if (out_needed) *out_needed = needed;

    if (!buf || buf_size < needed) {
        return -2;
    }

    char *p = buf;
    for (size_t i = 0; i < hist->count; i++) {
        const fossil_si_chat_message_t *m = &hist->messages[i];
        const char *role = fossil_si_chat_role_str(m->role);
        size_t role_length = strlen(role);
        size_t text_length = m->text ? m->length : 0;

        memcpy(p, role, role_length);
        p += role_length;
        memcpy(p, ": ", 2);
        p += 2;
        if (text_length != 0) {
            memcpy(p, m->text, text_length);
            p += text_length;
        }
        *p++ = '\n';
    }
    *p = '\0';
    return 0;
}
