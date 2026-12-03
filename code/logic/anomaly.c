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
#include "fossil/si/anomaly.h"
#include <stdlib.h>
#include <math.h>
#include <float.h>

void fossil_si_anomaly_welford_init(fossil_si_anomaly_welford_t *w)
{
    if (!w) {
        return;
    }
    w->count = 0;
    w->mean  = 0.0;
    w->m2    = 0.0;
}

void fossil_si_anomaly_welford_update(fossil_si_anomaly_welford_t *w, double value)
{
    if (!w) {
        return;
    }
    w->count++;
    double delta  = value - w->mean;
    w->mean      += delta / (double)w->count;
    double delta2 = value - w->mean;
    w->m2        += delta * delta2;
}

double fossil_si_anomaly_welford_mean(const fossil_si_anomaly_welford_t *w)
{
    if (!w || w->count == 0) {
        return 0.0;
    }
    return w->mean;
}

double fossil_si_anomaly_welford_variance(const fossil_si_anomaly_welford_t *w)
{
    /* Sample variance (n-1); undefined for n < 2 → 0.0 */
    if (!w || w->count < 2) {
        return 0.0;
    }
    return w->m2 / (double)(w->count - 1);
}

double fossil_si_anomaly_welford_stddev(const fossil_si_anomaly_welford_t *w)
{
    return sqrt(fossil_si_anomaly_welford_variance(w));
}

double fossil_si_anomaly_welford_zscore(const fossil_si_anomaly_welford_t *w, double value)
{
    if (!w || w->count < 2) {
        return 0.0;
    }
    double sd = fossil_si_anomaly_welford_stddev(w);
    if (sd < DBL_EPSILON) {
        return 0.0;
    }
    return (value - w->mean) / sd;
}

bool fossil_si_anomaly_is_outlier_z(const fossil_si_anomaly_welford_t *w,
                                    double value, double threshold)
{
    if (!w || threshold < 0.0) {
        return false;
    }
    double z = fossil_si_anomaly_welford_zscore(w, value);
    return (z > threshold) || (z < -threshold);
}

int fossil_si_anomaly_window_init(fossil_si_anomaly_window_t *win,
                                                 size_t capacity)
{
    if (!win) {
        return -1;
    }
    if (capacity == 0) {
        return -2;
    }

    win->values = (double *)calloc(capacity, sizeof(double));
    if (!win->values) {
        return -3;
    }

    win->capacity = capacity;
    win->count    = 0;
    win->head     = 0;
    return 0;
}

void fossil_si_anomaly_window_push(fossil_si_anomaly_window_t *win, double value)
{
    if (!win || !win->values) {
        return;
    }
    win->values[win->head] = value;
    win->head = (win->head + 1) % win->capacity;
    if (win->count < win->capacity) {
        win->count++;
    }
}

/*
 * Before the ring is full, samples sit in [0, count).
 * Once full, count == capacity and every slot is valid.
 */
double fossil_si_anomaly_window_max(const fossil_si_anomaly_window_t *win)
{
    if (!win || !win->values || win->count == 0) {
        return -DBL_MAX;
    }
    double m = win->values[0];
    for (size_t i = 1; i < win->count; i++) {
        if (win->values[i] > m) {
            m = win->values[i];
        }
    }
    return m;
}

double fossil_si_anomaly_window_min(const fossil_si_anomaly_window_t *win)
{
    if (!win || !win->values || win->count == 0) {
        return DBL_MAX;
    }
    double m = win->values[0];
    for (size_t i = 1; i < win->count; i++) {
        if (win->values[i] < m) {
            m = win->values[i];
        }
    }
    return m;
}

void fossil_si_anomaly_window_free(fossil_si_anomaly_window_t *win)
{
    if (!win) {
        return;
    }
    free(win->values);
    win->values   = NULL;
    win->capacity = 0;
    win->count    = 0;
    win->head     = 0;
}
