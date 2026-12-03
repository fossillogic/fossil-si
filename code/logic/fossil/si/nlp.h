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
#ifndef FOSSIL_SI_NLP_H
#define FOSSIL_SI_NLP_H

#include <stddef.h>
#include <stdint.h>

/* Available before framework.h includes search.h. */
typedef struct fossil_si_nlp_token {
    const char *start;   /* pointer into original text */
    size_t      length;  /* byte length */
} fossil_si_nlp_token_t;

#include "framework.h"

#ifdef __cplusplus
extern "C" {
#endif

/* -------------------------------------------------------------------------- */
/* Tokenization (simple whitespace + punctuation splitter)                    */
/* -------------------------------------------------------------------------- */

/**
 * @brief Maximum number of tokens supported by the simple tokenizer.
 * @note Callers may request fewer tokens through max_tokens.
 */
#define FOSSIL_SI_NLP_MAX_TOKENS 4096

/**
 * @brief Split text into tokens without allocating token data.
 * @param text        Null-terminated input (must remain valid while tokens are used).
 * @param tokens      Output array (caller-owned).
 * @param max_tokens  Capacity of tokens array.
 * @param out_count   Number of tokens written (may be NULL).
 * @return 0 or an error code.
 * @note Token views refer directly to the original text.
 */
int fossil_si_nlp_tokenize(const char *text,
                                          fossil_si_nlp_token_t *tokens,
                                          size_t max_tokens,
                                          size_t *out_count);

/**
 * @brief Convert ASCII uppercase letters in a buffer to lowercase in place.
 * @param buf Buffer to modify.
 * @param len Number of bytes in the buffer.
 * @return 0 or an error code.
 * @note Non-ASCII bytes are left unchanged.
 */
int fossil_si_nlp_tolower_ascii(char *buf, size_t len);

/**
 * @brief Compute a 256-bin histogram of the bytes in text.
 * @param text Null-terminated input text.
 * @param hist Output array of 256 counters.
 * @return 0 or an error code.
 * @note Each byte value indexes its corresponding histogram bin.
 */
int fossil_si_nlp_char_histogram(const char *text,
                                                uint32_t hist[256]);

/**
 * @brief Calculate Jaccard similarity between two token sets.
 * @param a First token array.
 * @param a_count Number of tokens in the first array.
 * @param b Second token array.
 * @param b_count Number of tokens in the second array.
 * @return Similarity in the range [0.0, 1.0].
 * @note Matching is order-insensitive and uses exact token-view contents.
 */
double fossil_si_nlp_jaccard(const fossil_si_nlp_token_t *a, size_t a_count,
                             const fossil_si_nlp_token_t *b, size_t b_count);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

namespace fossil {
namespace si {

class Nlp {
public:
    /**
     * @brief Tokenize text into non-owning token views.
     * @param text Null-terminated input text.
     * @param tokens Caller-owned output array.
     * @param max_tokens Capacity of the output array.
     * @param out_count Receives the number of tokens written; may be NULL.
     * @return 0 or an error code.
     * @note Token views refer to text, which must remain valid while in use.
     */
    static int tokenize(const char *text,
                                       fossil_si_nlp_token_t *tokens,
                                       size_t max_tokens,
                                       size_t *out_count) {
        return fossil_si_nlp_tokenize(text, tokens, max_tokens, out_count);
    }

    /**
     * @brief Convert ASCII uppercase letters to lowercase in place.
     * @param buf Buffer to modify.
     * @param len Number of bytes in the buffer.
     * @return 0 or an error code.
     * @note Non-ASCII bytes are left unchanged.
     */
    static int tolower_ascii(char *buf, size_t len) {
        return fossil_si_nlp_tolower_ascii(buf, len);
    }

    /**
     * @brief Compute a histogram of the bytes in text.
     * @param text Null-terminated input text.
     * @param hist Output array of 256 counters.
     * @return 0 or an error code.
     * @note Each byte value indexes its corresponding histogram bin.
     */
    static int char_histogram(const char *text, uint32_t hist[256]) {
        return fossil_si_nlp_char_histogram(text, hist);
    }

    /**
     * @brief Calculate Jaccard similarity between two token sets.
     * @param a First token array.
     * @param a_count Number of tokens in the first array.
     * @param b Second token array.
     * @param b_count Number of tokens in the second array.
     * @return Similarity in the range [0.0, 1.0].
     * @note Matching is order-insensitive and uses exact token-view contents.
     */
    static double jaccard(const fossil_si_nlp_token_t *a, size_t a_count,
                          const fossil_si_nlp_token_t *b, size_t b_count) {
        return fossil_si_nlp_jaccard(a, a_count, b, b_count);
    }
};

} // namespace si
} // namespace fossil

#endif /* __cplusplus */

#endif /* FOSSIL_SI_NLP_H */
