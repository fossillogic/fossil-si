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
#include "fossil/si/search.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define FOSSIL_SI_SEARCH_MAX_TERM_LENGTH 1024

double fossil_si_search_dot(const float *a, const float *b, size_t dim)
{
    if (dim > 0 && (!a || !b)) {
        return 0.0;
    }
    double sum = 0.0;
    for (size_t i = 0; i < dim; i++) {
        sum += (double)a[i] * (double)b[i];
    }
    return sum;
}

double fossil_si_search_cosine(const float *a, const float *b, size_t dim)
{
    if (dim > 0 && (!a || !b)) {
        return 0.0;
    }
    double dot = 0.0;
    double na  = 0.0;
    double nb  = 0.0;
    for (size_t i = 0; i < dim; i++) {
        double va = (double)a[i];
        double vb = (double)b[i];
        dot += va * vb;
        na  += va * va;
        nb  += vb * vb;
    }
    if (na <= 0.0 || nb <= 0.0) {
        return 0.0;
    }
    return dot / (sqrt(na) * sqrt(nb));
}

double fossil_si_search_l2(const float *a, const float *b, size_t dim)
{
    if (dim > 0 && (!a || !b)) {
        return 0.0;
    }
    double sum = 0.0;
    for (size_t i = 0; i < dim; i++) {
        double d = (double)a[i] - (double)b[i];
        sum += d * d;
    }
    return sqrt(sum);
}

/* ---- inverted index ------------------------------------------------------- */

int fossil_si_search_index_init(fossil_si_search_index_t *idx,
                                               size_t initial_terms)
{
    if (!idx) {
        return -1;
    }
    idx->own_terms         = NULL;
    idx->term_count    = 0;
    idx->term_capacity = 0;
    idx->next_doc_id   = 0;

    if (initial_terms == 0) {
        initial_terms = 64;
    }
    idx->own_terms = (fossil_si_search_term_t *)calloc(initial_terms,
                                                   sizeof(fossil_si_search_term_t));
    if (!idx->own_terms) {
        return -3;
    }
    idx->term_capacity = initial_terms;
    return 0;
}

static fossil_si_search_term_t *find_term(const fossil_si_search_index_t *idx,
                                         const char *term, size_t term_len)
{
    for (size_t i = 0; i < idx->term_count; i++) {
        if (strlen(idx->own_terms[i].owned_term) == term_len &&
            memcmp(idx->own_terms[i].owned_term, term, term_len) == 0) {
            return &idx->own_terms[i];
        }
    }
    return NULL;
}

static fossil_si_search_term_t *find_or_create_term(fossil_si_search_index_t *idx,
                                                   const char *term, size_t term_len)
{
    if (!idx || !term || term_len == 0 ||
        term_len > FOSSIL_SI_SEARCH_MAX_TERM_LENGTH) {
        return NULL;
    }

    fossil_si_search_term_t *existing = find_term(idx, term, term_len);
    if (existing) {
        return existing;
    }

    if (idx->term_count >= idx->term_capacity) {
        size_t new_cap = idx->term_capacity * 2;
        fossil_si_search_term_t *n = (fossil_si_search_term_t *)realloc(
            idx->own_terms, new_cap * sizeof(fossil_si_search_term_t));
        if (!n) {
            return NULL;
        }
        memset(n + idx->term_count, 0,
               (new_cap - idx->term_count) * sizeof(fossil_si_search_term_t));
        idx->own_terms = n;
        idx->term_capacity = new_cap;
    }

    fossil_si_search_term_t *t = &idx->own_terms[idx->term_count];
    t->owned_term = (char *)malloc(term_len + 1);
    if (!t->owned_term) {
        return NULL;
    }
    memcpy(t->owned_term, term, term_len);
    t->owned_term[term_len] = '\0';
    t->postings = NULL;
    t->posting_count = 0;
    t->posting_capacity = 0;
    idx->term_count++;
    return t;
}

static void rollback_document(fossil_si_search_index_t *idx, uint32_t doc_id)
{
    for (size_t i = 0; i < idx->term_count;) {
        fossil_si_search_term_t *term = &idx->own_terms[i];
        for (size_t j = 0; j < term->posting_count; j++) {
            if (term->postings[j].doc_id == doc_id) {
                for (size_t k = j + 1; k < term->posting_count; k++) {
                    term->postings[k - 1] = term->postings[k];
                }
                term->posting_count--;
                break;
            }
        }
        if (term->posting_count == 0) {
            free(term->owned_term);
            free(term->postings);
            for (size_t k = i + 1; k < idx->term_count; k++) {
                idx->own_terms[k - 1] = idx->own_terms[k];
            }
            idx->term_count--;
            memset(&idx->own_terms[idx->term_count], 0,
                   sizeof(fossil_si_search_term_t));
        } else {
            i++;
        }
    }
}

int fossil_si_search_index_add(fossil_si_search_index_t *idx,
                                              const fossil_si_nlp_token_t *tokens,
                                              size_t token_count,
                                              uint32_t *out_doc_id)
{
    if (!idx) {
        return -1;
    }
    if (token_count > 0 && !tokens) {
        return -1;
    }

    uint32_t doc_id = idx->next_doc_id;

    for (size_t i = 0; i < token_count; i++) {
        if (tokens[i].length == 0 ||
            tokens[i].length > FOSSIL_SI_SEARCH_MAX_TERM_LENGTH ||
            !tokens[i].start) {
            continue;
        }
        fossil_si_search_term_t *t =
            find_or_create_term(idx, tokens[i].start, tokens[i].length);
        if (!t) {
            rollback_document(idx, doc_id);
            return -3;
        }

        size_t j;
        for (j = 0; j < t->posting_count; j++) {
            if (t->postings[j].doc_id == doc_id) {
                t->postings[j].tf++;
                break;
            }
        }
        if (j == t->posting_count) {
            if (t->posting_count >= t->posting_capacity) {
                size_t nc = t->posting_capacity ? t->posting_capacity * 2 : 4;
                fossil_si_search_posting_t *np = (fossil_si_search_posting_t *)realloc(
                    t->postings, nc * sizeof(fossil_si_search_posting_t));
                if (!np) {
                    rollback_document(idx, doc_id);
                    return -3;
                }
                t->postings = np;
                t->posting_capacity = nc;
            }
            t->postings[t->posting_count].doc_id = doc_id;
            t->postings[t->posting_count].tf     = 1;
            t->posting_count++;
        }
    }

    idx->next_doc_id++;
    if (out_doc_id) {
        *out_doc_id = doc_id;
    }
    return 0;
}

int fossil_si_search_index_query(const fossil_si_search_index_t *idx,
                                 const fossil_si_nlp_token_t *tokens,
                                 size_t token_count,
                                 size_t top_k,
                                 uint32_t *out_doc_ids,
                                 double *out_scores,
                                 size_t *out_count)
{
    if (out_count) {
        *out_count = 0;
    }
    if (!idx || (token_count > 0 && !tokens) ||
        (top_k > 0 && !out_doc_ids)) {
        return -1;
    }
    if (top_k == 0 || token_count == 0 || idx->next_doc_id == 0) {
        return 0;
    }

    size_t doc_count = (size_t)idx->next_doc_id;
    if (doc_count > (size_t)-1 / sizeof(double)) {
        return -3;
    }
    double *scores = (double *)calloc(doc_count, sizeof(double));
    if (!scores) {
        return -3;
    }

    for (size_t i = 0; i < token_count; i++) {
        if (!tokens[i].start || tokens[i].length == 0 ||
            tokens[i].length > FOSSIL_SI_SEARCH_MAX_TERM_LENGTH) {
            continue;
        }

        fossil_si_search_term_t *term = find_term(idx, tokens[i].start,
                                                   tokens[i].length);
        if (!term || term->posting_count == 0) {
            continue;
        }

        /* A lightweight TF-IDF score; repeated query terms add repeatedly. */
        double idf = log(1.0 + (double)doc_count /
                         (double)term->posting_count);
        for (size_t j = 0; j < term->posting_count; j++) {
            uint32_t doc_id = term->postings[j].doc_id;
            if ((size_t)doc_id < doc_count) {
                scores[doc_id] += (double)term->postings[j].tf * idf;
            }
        }
    }

    size_t result_capacity = top_k < doc_count ? top_k : doc_count;
    uint32_t *ranked_ids = (uint32_t *)malloc(result_capacity * sizeof(uint32_t));
    double *ranked_scores = (double *)malloc(result_capacity * sizeof(double));
    if (!ranked_ids || !ranked_scores) {
        free(ranked_ids);
        free(ranked_scores);
        free(scores);
        return -3;
    }

    size_t result_count = 0;
    for (size_t doc = 0; doc < doc_count; doc++) {
        if (scores[doc] <= 0.0) {
            continue;
        }

        size_t position = 0;
        while (position < result_count &&
               ranked_scores[position] >= scores[doc]) {
            position++;
        }
        if (position >= result_capacity) {
            continue;
        }

        size_t new_count = result_count < result_capacity
                               ? result_count + 1
                               : result_count;
        for (size_t j = new_count; j > position + 1; j--) {
            ranked_ids[j - 1] = ranked_ids[j - 2];
            ranked_scores[j - 1] = ranked_scores[j - 2];
        }
        ranked_ids[position] = (uint32_t)doc;
        ranked_scores[position] = scores[doc];
        result_count = new_count;
    }

    for (size_t i = 0; i < result_count; i++) {
        out_doc_ids[i] = ranked_ids[i];
        if (out_scores) {
            out_scores[i] = ranked_scores[i];
        }
    }
    if (out_count) {
        *out_count = result_count;
    }

    free(ranked_ids);
    free(ranked_scores);
    free(scores);
    return 0;
}

int fossil_si_search_index_get(const fossil_si_search_index_t *idx,
                                              const char *search_term,
                                              const fossil_si_search_posting_t **out_postings,
                                              size_t *out_count)
{
    if (!idx || !search_term || !out_postings) {
        return -1;
    }

    size_t len = strlen(search_term);
    fossil_si_search_term_t *t = find_term(idx, search_term, len);
    if (!t) {
        *out_postings = NULL;
        if (out_count) {
            *out_count = 0;
        }
        return -6;
    }

    *out_postings = t->postings;
    if (out_count) {
        *out_count = t->posting_count;
    }
    return 0;
}

void fossil_si_search_index_free(fossil_si_search_index_t *idx)
{
    if (!idx) {
        return;
    }
    for (size_t i = 0; i < idx->term_count; i++) {
        free(idx->own_terms[i].owned_term);
        free(idx->own_terms[i].postings);
    }
    free(idx->own_terms);
    idx->own_terms = NULL;
    idx->term_count = 0;
    idx->term_capacity = 0;
    idx->next_doc_id = 0;
}
