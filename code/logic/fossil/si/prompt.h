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
#ifndef FOSSIL_SI_PROMPT_H
#define FOSSIL_SI_PROMPT_H

#include "framework.h"
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Render a template using simple mustache-like substitutions.
 * Replaces occurrences of {{key}} with the corresponding value.
 *
 * @param tmpl        Template string.
 * @param keys        Array of key names.
 * @param values      Array of replacement values (same length as keys).
 * @param pair_count  Number of key/value pairs.
 * @param out         Output buffer (may be NULL to query size).
 * @param out_size    Capacity of out.
 * @param out_needed  Required size including null terminator (may be NULL).
 * @return Status of the rendering operation.
 * @note Keys and values are plain C strings; no escaping is performed.
 */
int fossil_si_prompt_render(const char *tmpl,
                                           const char *const *keys,
                                           const char *const *values,
                                           size_t pair_count,
                                           char *out, size_t out_size,
                                           size_t *out_needed);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

namespace fossil {
namespace si {

class Prompt {
public:
    /**
     * @brief Render a template using simple mustache-like substitutions.
     * @param tmpl        Template string.
     * @param keys        Array of key names.
     * @param values      Array of replacement values (same length as keys).
     * @param pair_count  Number of key/value pairs.
     * @param out         Output buffer (may be NULL to query size).
     * @param out_size    Capacity of out.
     * @param out_needed  Required size including null terminator (may be NULL).
     * @return Status of the rendering operation.
     * @note Keys and values are plain C strings; no escaping is performed.
     */
    static int render(const char *tmpl,
                                     const char *const *keys,
                                     const char *const *values,
                                     size_t pair_count,
                                     char *out, size_t out_size,
                                     size_t *out_needed) {
        return fossil_si_prompt_render(tmpl, keys, values, pair_count,
                                       out, out_size, out_needed);
    }
};

} // namespace si
} // namespace fossil

#endif /* __cplusplus */

#endif /* FOSSIL_SI_PROMPT_H */
