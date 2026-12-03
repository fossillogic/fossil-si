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
#ifndef FOSSIL_SI_ANOMALY_H
#define FOSSIL_SI_ANOMALY_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* -------------------------------------------------------------------------- */
/* Online mean / variance (Welford) for streaming numeric series              */
/* -------------------------------------------------------------------------- */

typedef struct fossil_si_anomaly_welford {
    uint64_t count;
    double   mean;
    double   m2;   /* sum of squares of differences from the current mean */
} fossil_si_anomaly_welford_t;

/**
 * @brief Initialize a Welford accumulator.
 * @param w Accumulator to initialize.
 * @return None.
 * @note The accumulator is reset to an empty state.
 */
void fossil_si_anomaly_welford_init(fossil_si_anomaly_welford_t *w);

/**
 * @brief Add a value to the streaming statistics.
 * @param w Accumulator to update.
 * @param value Sample value to add.
 * @return None.
 * @note Updates the mean and sum of squared deviations in constant time.
 */
void fossil_si_anomaly_welford_update(fossil_si_anomaly_welford_t *w, double value);

/**
 * @brief Get the current sample mean.
 * @param w Accumulator to query.
 * @return The mean, or 0.0 when no samples have been added.
 * @note Does not modify the accumulator.
 */
double fossil_si_anomaly_welford_mean(const fossil_si_anomaly_welford_t *w);

/**
 * @brief Get the current sample variance.
 * @param w Accumulator to query.
 * @return The sample variance, or 0.0 with fewer than two samples.
 * @note Uses the unbiased sample variance denominator (count - 1).
 */
double fossil_si_anomaly_welford_variance(const fossil_si_anomaly_welford_t *w);

/**
 * @brief Get the current sample standard deviation.
 * @param w Accumulator to query.
 * @return The sample standard deviation, or 0.0 with fewer than two samples.
 * @note This is the square root of the sample variance.
 */
double fossil_si_anomaly_welford_stddev(const fossil_si_anomaly_welford_t *w);

/**
 * @brief Calculate a new value's z-score against the current statistics.
 * @param w Accumulator containing the reference statistics.
 * @param value Value to score.
 * @return The z-score, or 0.0 if fewer than two samples or deviation is zero.
 * @note Uses the current sample mean and standard deviation.
 */
double fossil_si_anomaly_welford_zscore(const fossil_si_anomaly_welford_t *w, double value);

/**
 * @brief Check whether a value exceeds a z-score threshold.
 * @param w Accumulator containing the reference statistics.
 * @param value Value to test.
 * @param threshold Absolute z-score threshold.
 * @return true if the absolute z-score is greater than threshold; otherwise false.
 * @note Uses fossil_si_anomaly_welford_zscore for scoring.
 */
bool fossil_si_anomaly_is_outlier_z(const fossil_si_anomaly_welford_t *w,
                                   double value, double threshold);

/* -------------------------------------------------------------------------- */
/* Sliding window max/min (ring buffer of fixed capacity)                     */
/* -------------------------------------------------------------------------- */

typedef struct fossil_si_anomaly_window {
    double  *values;
    size_t   capacity;
    size_t   count;
    size_t   head;
} fossil_si_anomaly_window_t;

/**
 * @brief Initialize a sliding window with the requested capacity.
 * @param win Window to initialize.
 * @param capacity Maximum number of values to retain.
 * @return Status indicating success or failure.
 * @note Initialization may allocate storage; release it with window_free.
 */
int fossil_si_anomaly_window_init(fossil_si_anomaly_window_t *win,
                                                 size_t capacity);

/**
 * @brief Add a value to the sliding window.
 * @param win Window to update.
 * @param value Value to add.
 * @return None.
 * @note When full, the oldest value is overwritten.
 */
void fossil_si_anomaly_window_push(fossil_si_anomaly_window_t *win, double value);

/**
 * @brief Find the largest value currently in the window.
 * @param win Window to query.
 * @return Maximum value, or 0.0 when the window is empty.
 * @note Does not modify the window.
 */
double fossil_si_anomaly_window_max(const fossil_si_anomaly_window_t *win);

/**
 * @brief Find the smallest value currently in the window.
 * @param win Window to query.
 * @return Minimum value, or 0.0 when the window is empty.
 * @note Does not modify the window.
 */
double fossil_si_anomaly_window_min(const fossil_si_anomaly_window_t *win);

/**
 * @brief Release the window's allocated storage.
 * @param win Window to release.
 * @return None.
 * @note The window is reset to an empty state.
 */
void fossil_si_anomaly_window_free(fossil_si_anomaly_window_t *win);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

namespace fossil::si {

    class Anomaly {
    public:
        /**
         * @brief Initialize a Welford accumulator.
         * @param w Accumulator to initialize.
         * @return None.
         * @note Resets the accumulator to an empty state.
         */
        static void welford_init(fossil_si_anomaly_welford_t *w) {
            fossil_si_anomaly_welford_init(w);
        }

        /**
         * @brief Add a sample to a Welford accumulator.
         * @param w Accumulator to update.
         * @param value Sample value to add.
         * @return None.
         * @note Updates the running mean and sum of squared deviations.
         */
        static void welford_update(fossil_si_anomaly_welford_t *w, double value) {
            fossil_si_anomaly_welford_update(w, value);
        }

        /**
         * @brief Get the current sample mean.
         * @param w Accumulator to query.
         * @return The mean, or 0.0 when no samples have been added.
         * @note Does not modify the accumulator.
         */
        static double welford_mean(const fossil_si_anomaly_welford_t *w) {
            return fossil_si_anomaly_welford_mean(w);
        }

        /**
         * @brief Get the current sample variance.
         * @param w Accumulator to query.
         * @return The sample variance, or 0.0 with fewer than two samples.
         * @note Uses the unbiased sample variance denominator (count - 1).
         */
        static double welford_variance(const fossil_si_anomaly_welford_t *w) {
            return fossil_si_anomaly_welford_variance(w);
        }

        /**
         * @brief Get the current sample standard deviation.
         * @param w Accumulator to query.
         * @return The standard deviation, or 0.0 with fewer than two samples.
         * @note This is the square root of the sample variance.
         */
        static double welford_stddev(const fossil_si_anomaly_welford_t *w) {
            return fossil_si_anomaly_welford_stddev(w);
        }

        /**
         * @brief Calculate a value's z-score against the current statistics.
         * @param w Accumulator containing the reference statistics.
         * @param value Value to score.
         * @return The z-score, or 0.0 if fewer than two samples or deviation is zero.
         * @note Uses the current sample mean and standard deviation.
         */
        static double welford_zscore(const fossil_si_anomaly_welford_t *w, double value) {
            return fossil_si_anomaly_welford_zscore(w, value);
        }

        /**
         * @brief Check whether a value exceeds a z-score threshold.
         * @param w Accumulator containing the reference statistics.
         * @param value Value to test.
         * @param threshold Absolute z-score threshold.
         * @return true if the absolute z-score exceeds the threshold; otherwise false.
         * @note Uses welford_zscore to calculate the score.
         */
        static bool is_outlier_z(const fossil_si_anomaly_welford_t *w,
                                double value, double threshold) {
            return fossil_si_anomaly_is_outlier_z(w, value, threshold);
        }

        /**
         * @brief Initialize a sliding window with the requested capacity.
         * @param win Window to initialize.
         * @param capacity Maximum number of values to retain.
         * @return Status indicating success or failure.
         * @note Initialization may allocate storage; release it with window_free.
         */
        static int window_init(fossil_si_anomaly_window_t *win, size_t capacity) {
            return fossil_si_anomaly_window_init(win, capacity);
        }

        /**
         * @brief Add a value to the sliding window.
         * @param win Window to update.
         * @param value Value to add.
         * @return None.
         * @note When full, the oldest value is overwritten.
         */
        static void window_push(fossil_si_anomaly_window_t *win, double value) {
            fossil_si_anomaly_window_push(win, value);
        }

        /**
         * @brief Find the largest value currently in the window.
         * @param win Window to query.
         * @return Maximum value, or 0.0 when the window is empty.
         * @note Does not modify the window.
         */
        static double window_max(const fossil_si_anomaly_window_t *win) {
            return fossil_si_anomaly_window_max(win);
        }

        /**
         * @brief Find the smallest value currently in the window.
         * @param win Window to query.
         * @return Minimum value, or 0.0 when the window is empty.
         * @note Does not modify the window.
         */
        static double window_min(const fossil_si_anomaly_window_t *win) {
            return fossil_si_anomaly_window_min(win);
        }

        /**
         * @brief Release the window's allocated storage.
         * @param win Window to release.
         * @return None.
         * @note Resets the window to an empty state.
         */
        static void window_free(fossil_si_anomaly_window_t *win) {
            fossil_si_anomaly_window_free(win);
        }
    };

} // namespace fossil::si

#endif /* __cplusplus */

#endif /* FOSSIL_SI_ANOMALY_H */
