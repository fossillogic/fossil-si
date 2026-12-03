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
#include "fossil/si/prompt.h"
#include <string.h>
#include <stdio.h>

static int add_size(size_t *total, size_t amount)
{
    if (amount > (size_t)-1 - *total) {
        return 0;
    }
    *total += amount;
    return 1;
}

static const char *lookup(const char *key, size_t key_len,
                          const char *const *keys,
                          const char *const *values,
                          size_t pair_count)
{
    while (key_len > 0 && (*key == ' ' || *key == '\t' ||
                           *key == '\r' || *key == '\n')) {
        key++;
        key_len--;
    }
    while (key_len > 0 && (key[key_len - 1] == ' ' ||
                           key[key_len - 1] == '\t' ||
                           key[key_len - 1] == '\r' ||
                           key[key_len - 1] == '\n')) {
        key_len--;
    }

    for (size_t i = 0; i < pair_count; i++) {
        if (keys[i]) {
            size_t candidate_len = strlen(keys[i]);

            while (candidate_len > 0 &&
                   (keys[i][candidate_len - 1] == ' ' ||
                    keys[i][candidate_len - 1] == '\t' ||
                    keys[i][candidate_len - 1] == '\r' ||
                    keys[i][candidate_len - 1] == '\n')) {
                candidate_len--;
            }

            const char *candidate = keys[i];
            while (candidate_len > 0 &&
                   (*candidate == ' ' || *candidate == '\t' ||
                    *candidate == '\r' || *candidate == '\n')) {
                candidate++;
                candidate_len--;
            }

            if (candidate_len == key_len &&
                memcmp(candidate, key, key_len) == 0) {
                return values[i] ? values[i] : "";
            }
        }
    }
    return NULL; /* leave placeholder untouched */
}

int fossil_si_prompt_render(const char *tmpl,
                                           const char *const *keys,
                                           const char *const *values,
                                           size_t pair_count,
                                           char *out, size_t out_size,
                                           size_t *out_needed)
{
    if (!tmpl) return -1;
    if (pair_count > 0 && (!keys || !values)) return -1;

    /* First pass: compute required size */
    size_t needed = 0;
    const char *p = tmpl;
    while (*p) {
        if (p[0] == '{' && p[1] == '{') {
            const char *start = p + 2;
            const char *end = strstr(start, "}}");
            if (end) {
                size_t klen = (size_t)(end - start);
                const char *val = lookup(start, klen, keys, values, pair_count);
                if (val) {
                    if (!add_size(&needed, strlen(val))) return -1;
                } else {
                    /* Keep the original {{key}} without overflowing. */
                    if (!add_size(&needed, klen) ||
                        !add_size(&needed, 4)) return -1;
                }
                p = end + 2;
                continue;
            }
        }
        if (!add_size(&needed, 1)) return -1;
        p++;
    }
    if (!add_size(&needed, 1)) return -1; /* null */

    if (out_needed) *out_needed = needed;

    if (!out || out_size < needed) {
        return -2;
    }

    /* Second pass: write */
    char *dst = out;
    p = tmpl;
    while (*p) {
        if (p[0] == '{' && p[1] == '{') {
            const char *start = p + 2;
            const char *end = strstr(start, "}}");
            if (end) {
                size_t klen = (size_t)(end - start);
                const char *val = lookup(start, klen, keys, values, pair_count);
                if (val) {
                    size_t vlen = strlen(val);
                    memcpy(dst, val, vlen);
                    dst += vlen;
                } else {
                    /* copy original placeholder */
                    *dst++ = '{'; *dst++ = '{';
                    memcpy(dst, start, klen);
                    dst += klen;
                    *dst++ = '}'; *dst++ = '}';
                }
                p = end + 2;
                continue;
            }
        }
        *dst++ = *p++;
    }
    *dst = '\0';
    return 0;
}
