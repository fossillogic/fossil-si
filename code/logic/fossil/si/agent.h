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
#ifndef FOSSIL_SI_AGENT_H
#define FOSSIL_SI_AGENT_H

#include "framework.h"
#include <stddef.h>

/* Keep this header usable when included by framework.h while chat.h is
 * still being parsed. */
typedef struct fossil_si_chat_history fossil_si_chat_history_t;

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Simple step callback used by the agent loop.
 * Receives the current history and an opaque user context.
 * Should append an assistant (or tool) message and return 0
 * to continue, or any other status to stop.
 */
typedef int (*fossil_si_agent_step_fn)(
    fossil_si_chat_history_t *history,
    void *user_data);

typedef struct fossil_si_agent {
    fossil_si_chat_history_t *history;
    fossil_si_agent_step_fn  step;
    void                    *user_data;
    size_t                   max_steps;
} fossil_si_agent_t;

/**
 * @brief Initialize an agent with an optional system prompt, a step callback, user data, and a maximum number of steps.
 *
 * @param agent Pointer to the agent structure to initialize.
 * @param system_prompt Optional system prompt to set the initial context (can be NULL).
 * @param step Callback function to be called for each step of the agent's operation.
 * @param user_data Opaque pointer to user-defined data that will be passed to the step callback.
 * @param max_steps Maximum number of steps to execute in the agent's run loop.
 * 
 * @return 0 on success, or an error code on failure.
 * 
 * @note The agent's history will be initialized and the system prompt will be added to the history if provided. The step callback will be called for each step until it returns a non-OK status or the maximum number of steps is reached.
 */
int fossil_si_agent_init(fossil_si_agent_t *agent,
                                        const char *system_prompt,
                                        fossil_si_agent_step_fn step,
                                        void *user_data,
                                        size_t max_steps);

/**
 * @brief Run the agent with a user message, invoking the step callback for each step.
 * 
 * @param agent Pointer to the initialized agent structure.
 * @param user_message The message from the user to be added to the agent's history.
 * 
 * @return 0 on success, or an error code on failure.
 * 
 * @note The user message will be appended to the agent's history, and the step callback will be called for each step until it returns a non-OK status or the maximum number of steps is reached.
 */
int fossil_si_agent_run(fossil_si_agent_t *agent,
                                       const char *user_message);

/**
 * @brief Free the resources associated with the agent, including its history.
 * 
 * @param agent Pointer to the agent structure to free.
 * 
 * @note This function will free the agent's history and reset its pointers to NULL. The agent structure itself is not freed; it is the caller's responsibility to manage the memory of the agent structure.
 */
void fossil_si_agent_free(fossil_si_agent_t *agent);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

namespace fossil::si {

    class Agent {
    public:

        /**
         * @brief Initialize an agent with an optional system prompt, a step callback, user data, and a maximum number of steps.
         *
         * @param agent Pointer to the agent structure to initialize.
         * @param system_prompt Optional system prompt to set the initial context (can be NULL).
         * @param step Callback function to be called for each step of the agent's operation.
         * @param user_data Opaque pointer to user-defined data that will be passed to the step callback.
         * @param max_steps Maximum number of steps to execute in the agent's run loop.
         * 
         * @return 0 on success, or an error code on failure.
         * 
         * @note The agent's history will be initialized and the system prompt will be added to the history if provided. The step callback will be called for each step until it returns a non-OK status or the maximum number of steps is reached.
         */
        static int init(fossil_si_agent_t *agent,
                                    const char *system_prompt,
                                    fossil_si_agent_step_fn step,
                                    void *user_data,
                                    size_t max_steps) {
            return fossil_si_agent_init(agent, system_prompt, step, user_data, max_steps);
        }

        /**
         * @brief Run the agent with a user message, invoking the step callback for each step.
         * 
         * @param agent Pointer to the initialized agent structure.
         * @param user_message The message from the user to be added to the agent's history.
         * 
         * @return 0 on success, or an error code on failure.
         * 
         * @note The user message will be appended to the agent's history, and the step callback will be called for each step until it returns a non-OK status or the maximum number of steps is reached.
         */
        static int run(fossil_si_agent_t *agent, const char *user_message) {
            return fossil_si_agent_run(agent, user_message);
        }

        /**
         * @brief Free the resources associated with the agent, including its history.
         * 
         * @param agent Pointer to the agent structure to free.
         * 
         * @note This function will free the agent's history and reset its pointers to NULL. The agent structure itself is not freed; it is the caller's responsibility to manage the memory of the agent structure.
         */
        static void free(fossil_si_agent_t *agent) {
            fossil_si_agent_free(agent);
        }
    };

} // namespace fossil::si

#endif /* __cplusplus */

#endif /* FOSSIL_SI_AGENT_H */
