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
#include "fossil/si/nlp.h"
#include <string.h>

static int is_token_char(unsigned char c)
{
    return (c >= '0' && c <= '9') ||
           (c >= 'A' && c <= 'Z') ||
           (c >= 'a' && c <= 'z') ||
           c == '_' || c == '-' || c == '\'';
}

static int token_eq(const fossil_si_nlp_token_t *a, const fossil_si_nlp_token_t *b)
{
    return a->length == b->length &&
           (a->length == 0 || memcmp(a->start, b->start, a->length) == 0);
}

/* Return 1 if tokens[0..idx-1] already contains the same token as tokens[idx]. */
static int token_seen_before(const fossil_si_nlp_token_t *tokens, size_t idx)
{
    for (size_t i = 0; i < idx; i++) {
        if (token_eq(&tokens[i], &tokens[idx])) {
            return 1;
        }
    }
    return 0;
}

/*
 * Tokenize text into non-owning views: each token's start points into text.
 * The caller retains ownership of text and must keep it allocated and
 * unchanged for as long as any returned token is used. These tokens must not
 * be freed separately; copy their contents when independent ownership is
 * needed.
 */
int fossil_si_nlp_tokenize(const char *text,
                                          fossil_si_nlp_token_t *tokens,
                                          size_t max_tokens,
                                          size_t *out_count)
{
    if (!text || !tokens) {
        return -1;
    }
    if (max_tokens == 0) {
        if (out_count) {
            *out_count = 0;
        }
        return 0;
    }

    size_t count = 0;
    const char *p = text;

    while (*p && count < max_tokens) {
        while (*p && !is_token_char((unsigned char)*p)) {
            p++;
        }
        if (!*p) {
            break;
        }

        const char *start = p;
        while (*p && is_token_char((unsigned char)*p)) {
            p++;
        }

        tokens[count].start  = start;
        tokens[count].length = (size_t)(p - start);
        count++;
    }

    if (out_count) {
        *out_count = count;
    }
    return 0;
}

int fossil_si_nlp_tolower_ascii(char *buf, size_t len)
{
    if (!buf && len > 0) {
        return -1;
    }
    for (size_t i = 0; i < len; i++) {
        unsigned char c = (unsigned char)buf[i];
        if (c >= 'A' && c <= 'Z') {
            buf[i] = (char)(c + 32);
        }
    }
    return 0;
}

int fossil_si_nlp_char_histogram(const char *text, uint32_t hist[256])
{
    if (!text || !hist) {
        return -1;
    }
    memset(hist, 0, 256 * sizeof(uint32_t));
    for (const unsigned char *p = (const unsigned char *)text; *p; p++) {
        hist[*p]++;
    }
    return 0;
}

/*
 * Set Jaccard similarity over unique tokens (order-insensitive).
 * O(n*m); suitable for modest CLI token counts and fully auditable.
 */
double fossil_si_nlp_jaccard(const fossil_si_nlp_token_t *a, size_t a_count,
                             const fossil_si_nlp_token_t *b, size_t b_count)
{
    if ((a_count > 0 && !a) || (b_count > 0 && !b)) {
        return 0.0;
    }
    if (a_count == 0 && b_count == 0) {
        return 1.0;
    }
    if (a_count == 0 || b_count == 0) {
        return 0.0;
    }

    size_t unique_a = 0;
    size_t unique_b = 0;
    size_t intersection = 0;

    for (size_t i = 0; i < a_count; i++) {
        if (token_seen_before(a, i)) {
            continue;
        }
        unique_a++;
        for (size_t j = 0; j < b_count; j++) {
            if (token_eq(&a[i], &b[j])) {
                intersection++;
                break;
            }
        }
    }

    for (size_t j = 0; j < b_count; j++) {
        if (token_seen_before(b, j)) {
            continue;
        }
        unique_b++;
    }

    size_t union_size = unique_a + unique_b - intersection;
    if (union_size == 0) {
        return 0.0;
    }
    return (double)intersection / (double)union_size;
}
