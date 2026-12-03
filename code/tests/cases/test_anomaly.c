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
#include <fossil/maip/framework.h>
#include <fossil/si/framework.h>

// * * * * * * * * * * * * * * * * * * * * * * * *
// * Fossil Logic Test Utilities
// * * * * * * * * * * * * * * * * * * * * * * * *
// Setup steps for things like test fixtures and
// mock objects are set here.
// * * * * * * * * * * * * * * * * * * * * * * * *

// Define the test suite and add test cases
FOSSIL_SUITE(c_anomaly_suite);

// Setup function for the test suite
FOSSIL_SETUP(c_anomaly_suite)
{
    // Setup code here
}

// Teardown function for the test suite
FOSSIL_TEARDOWN(c_anomaly_suite)
{
    // Teardown code here
}

// * * * * * * * * * * * * * * * * * * * * * * * *
// * Fossil Logic Test Cases
// * * * * * * * * * * * * * * * * * * * * * * * *
// The test cases below are provided as samples, inspired
// by the Meson build system's approach of using test cases
// as samples for library usage.
// * * * * * * * * * * * * * * * * * * * * * * * *

static bool c_anomaly_near(double actual, double expected)
{
    double difference = actual - expected;
    return difference > -1e-9 && difference < 1e-9;
}

FOSSIL_TEST(c_test_si_anomaly_welford_statistics)
{
    fossil_si_anomaly_welford_t stats;
    fossil_si_anomaly_welford_init(&stats);
    fossil_si_anomaly_welford_update(&stats, 2.0);
    fossil_si_anomaly_welford_update(&stats, 4.0);
    fossil_si_anomaly_welford_update(&stats, 4.0);
    fossil_si_anomaly_welford_update(&stats, 4.0);
    fossil_si_anomaly_welford_update(&stats, 5.0);
    fossil_si_anomaly_welford_update(&stats, 5.0);
    fossil_si_anomaly_welford_update(&stats, 7.0);
    fossil_si_anomaly_welford_update(&stats, 9.0);

    ASSUME_ITS_TRUE(stats.count == 8);
    ASSUME_ITS_TRUE(c_anomaly_near(fossil_si_anomaly_welford_mean(&stats), 5.0));
    ASSUME_ITS_TRUE(fossil_si_anomaly_welford_variance(&stats) > 0.0);
    ASSUME_ITS_TRUE(c_anomaly_near(
        fossil_si_anomaly_welford_stddev(&stats) *
            fossil_si_anomaly_welford_stddev(&stats),
        fossil_si_anomaly_welford_variance(&stats)));
}

FOSSIL_TEST(c_test_si_anomaly_welford_zscore_and_outlier)
{
    fossil_si_anomaly_welford_t stats;
    fossil_si_anomaly_welford_init(&stats);
    ASSUME_ITS_TRUE(c_anomaly_near(
        fossil_si_anomaly_welford_zscore(&stats, 10.0), 0.0));
    ASSUME_ITS_TRUE(!fossil_si_anomaly_is_outlier_z(&stats, 10.0, 2.0));

    fossil_si_anomaly_welford_update(&stats, -1.0);
    fossil_si_anomaly_welford_update(&stats, 1.0);
    ASSUME_ITS_TRUE(fossil_si_anomaly_welford_zscore(&stats, 10.0) > 0.0);
    ASSUME_ITS_TRUE(fossil_si_anomaly_is_outlier_z(&stats, 10.0, 2.0));
    ASSUME_ITS_TRUE(!fossil_si_anomaly_is_outlier_z(&stats, 0.0, 2.0));
}

FOSSIL_TEST(c_test_si_anomaly_window_tracks_extrema)
{
    fossil_si_anomaly_window_t window;
    int status = fossil_si_anomaly_window_init(&window, 3);
    ASSUME_ITS_TRUE(status == 0);

    fossil_si_anomaly_window_push(&window, 3.0);
    fossil_si_anomaly_window_push(&window, -2.0);
    fossil_si_anomaly_window_push(&window, 8.0);
    ASSUME_ITS_TRUE(c_anomaly_near(fossil_si_anomaly_window_min(&window), -2.0));
    ASSUME_ITS_TRUE(c_anomaly_near(fossil_si_anomaly_window_max(&window), 8.0));

    fossil_si_anomaly_window_push(&window, 4.0);
    ASSUME_ITS_TRUE(c_anomaly_near(fossil_si_anomaly_window_min(&window), -2.0));
    ASSUME_ITS_TRUE(c_anomaly_near(fossil_si_anomaly_window_max(&window), 8.0));

    fossil_si_anomaly_window_push(&window, 10.0);
    ASSUME_ITS_TRUE(c_anomaly_near(fossil_si_anomaly_window_min(&window), 4.0));
    ASSUME_ITS_TRUE(c_anomaly_near(fossil_si_anomaly_window_max(&window), 10.0));
    fossil_si_anomaly_window_free(&window);
}

// * * * * * * * * * * * * * * * * * * * * * * * *
// * Fossil Logic Test Pool
// * * * * * * * * * * * * * * * * * * * * * * * *

FOSSIL_TEST_GROUP(c_anomaly_tests)
{
    FOSSIL_ADD_TEST(c_anomaly_suite, c_test_si_anomaly_welford_statistics);
    FOSSIL_ADD_TEST(c_anomaly_suite, c_test_si_anomaly_welford_zscore_and_outlier);
    FOSSIL_ADD_TEST(c_anomaly_suite, c_test_si_anomaly_window_tracks_extrema);

    FOSSIL_ADD_SUITE(c_anomaly_suite);
}
