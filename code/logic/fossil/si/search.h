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
#ifndef FOSSIL_SI_SEARCH_H
#define FOSSIL_SI_SEARCH_H

#include "nlp.h"
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* -------------------------------------------------------------------------- */
/* Dense vector helpers (caller-owned float arrays)                           */
/* -------------------------------------------------------------------------- */

/**
 * @brief Computes the dot product of two vectors.
 * @param a First vector.
 * @param b Second vector.
 * @param dim Number of elements in each vector.
 * @return The dot product of the vectors.
 * @note Both vectors must contain at least `dim` elements.
 */
double fossil_si_search_dot(const float *a, const float *b, size_t dim);

/**
 * @brief Computes the cosine similarity of two vectors.
 * @param a First vector.
 * @param b Second vector.
 * @param dim Number of elements in each vector.
 * @return Cosine similarity, or 0.0 if either vector has zero magnitude.
 * @note Both vectors must contain at least `dim` elements.
 */
double fossil_si_search_cosine(const float *a, const float *b, size_t dim);

/**
 * @brief Computes the L2 (Euclidean) distance between two vectors.
 * @param a First vector.
 * @param b Second vector.
 * @param dim Number of elements in each vector.
 * @return The L2 distance between the vectors.
 * @note Both vectors must contain at least `dim` elements.
 */
double fossil_si_search_l2(const float *a, const float *b, size_t dim);

/* -------------------------------------------------------------------------- */
/* Minimal inverted index (term → document id list)                           */
/* Intentionally simple and readable for auditability.                        */
/* -------------------------------------------------------------------------- */

typedef struct fossil_si_search_posting {
    uint32_t doc_id;
    uint32_t tf;       /* term frequency in the document */
} fossil_si_search_posting_t;

typedef struct fossil_si_search_term {
    char                       *owned_term;     /* owned */
    fossil_si_search_posting_t *postings;
    size_t                      posting_count;
    size_t                      posting_capacity;
} fossil_si_search_term_t;

typedef struct fossil_si_search_index {
    fossil_si_search_term_t *own_terms;
    size_t                   term_count;
    size_t                   term_capacity;
    uint32_t                 next_doc_id;
} fossil_si_search_index_t;

/**
 * @brief Initializes an inverted search index.
 * @param idx Index to initialize.
 * @param initial_terms Initial capacity for indexed terms.
 * @return Status of the initialization operation.
 * @note Release an initialized index with fossil_si_search_index_free().
 */
int fossil_si_search_index_init(fossil_si_search_index_t *idx,
                                               size_t initial_terms);

/**
 * @brief Adds a document to the index.
 * @param idx Index to update.
 * @param tokens Already-tokenized document terms.
 * @param token_count Number of tokens in the array.
 * @param out_doc_id Optional output for the assigned document ID; may be NULL.
 * @return Status of the add operation.
 * @note Tokens are read from the provided array and are not modified.
 */
int fossil_si_search_index_add(fossil_si_search_index_t *idx,
                                              const fossil_si_nlp_token_t *tokens,
                                              size_t token_count,
                                              uint32_t *out_doc_id);

/**
 * @brief Retrieves postings for an exact term.
 * @param idx Index to search.
 * @param search_term Term to find; matching is case-sensitive.
 * @param out_postings Receives a pointer to the index-owned postings array.
 * @param out_count Receives the number of postings found.
 * @return Status of the lookup operation.
 * @note The returned postings pointer refers to index-owned memory; do not free it.
 */
int fossil_si_search_index_get(const fossil_si_search_index_t *idx,
                                              const char *search_term,
                                              const fossil_si_search_posting_t **out_postings,
                                              size_t *out_count);

/**
 * @brief Releases the resources owned by an index.
 * @param idx Index whose resources are to be released.
 * @return None.
 * @note The index should have been initialized before it is freed.
 */
void fossil_si_search_index_free(fossil_si_search_index_t *idx);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

namespace fossil {
namespace si {

class Search {
public:
    /**
     * @brief Computes the dot product of two vectors.
     * @param a First vector.
     * @param b Second vector.
     * @param dim Number of elements in each vector.
     * @return The dot product of the vectors.
     * @note Both vectors must contain at least `dim` elements.
     */
    static double dot(const float *a, const float *b, size_t dim) {
        return fossil_si_search_dot(a, b, dim);
    }

    /**
     * @brief Computes the cosine similarity of two vectors.
     * @param a First vector.
     * @param b Second vector.
     * @param dim Number of elements in each vector.
     * @return Cosine similarity, or 0.0 if either vector has zero magnitude.
     * @note Both vectors must contain at least `dim` elements.
     */
    static double cosine(const float *a, const float *b, size_t dim) {
        return fossil_si_search_cosine(a, b, dim);
    }

    /**
     * @brief Computes the L2 (Euclidean) distance between two vectors.
     * @param a First vector.
     * @param b Second vector.
     * @param dim Number of elements in each vector.
     * @return The L2 distance between the vectors.
     * @note Both vectors must contain at least `dim` elements.
     */
    static double l2(const float *a, const float *b, size_t dim) {
        return fossil_si_search_l2(a, b, dim);
    }

    /**
     * @brief Initializes an inverted search index.
     * @param idx Index to initialize.
     * @param initial_terms Initial capacity for indexed terms.
     * @return Status of the initialization operation.
     * @note Release an initialized index with index_free().
     */
    static int index_init(fossil_si_search_index_t *idx, size_t initial_terms) {
        return fossil_si_search_index_init(idx, initial_terms);
    }

    /**
     * @brief Adds a document to the index.
     * @param idx Index to update.
     * @param tokens Already-tokenized document terms.
     * @param token_count Number of tokens in the array.
     * @param out_doc_id Optional output for the assigned document ID; may be NULL.
     * @return Status of the add operation.
     * @note Tokens are read from the provided array and are not modified.
     */
    static int index_add(fossil_si_search_index_t *idx,
                                        const fossil_si_nlp_token_t *tokens,
                                        size_t token_count,
                                        uint32_t *out_doc_id) {
        return fossil_si_search_index_add(idx, tokens, token_count, out_doc_id);
    }

    /**
     * @brief Retrieves postings for an exact term.
     * @param idx Index to search.
     * @param search_term Term to find; matching is case-sensitive.
     * @param out_postings Receives a pointer to the index-owned postings array.
     * @param out_count Receives the number of postings found.
     * @return Status of the lookup operation.
     * @note The returned postings pointer refers to index-owned memory; do not free it.
     */
    static int index_get(const fossil_si_search_index_t *idx,
                                        const char *search_term,
                                        const fossil_si_search_posting_t **out_postings,
                                        size_t *out_count) {
        return fossil_si_search_index_get(idx, search_term, out_postings, out_count);
    }

    /**
     * @brief Releases the resources owned by an index.
     * @param idx Index whose resources are to be released.
     * @return None.
     * @note The index should have been initialized before it is freed.
     */
    static void index_free(fossil_si_search_index_t *idx) {
        fossil_si_search_index_free(idx);
    }
};

} // namespace si
} // namespace fossil

#endif /* __cplusplus */

#endif /* FOSSIL_SI_SEARCH_H */
