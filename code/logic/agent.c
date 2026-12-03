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
#include "fossil/si/agent.h"
#include "fossil/si/chat.h"
#include "fossil/si/search.h"

#include <stdlib.h>

#define FOSSIL_SI_AGENT_MAX_TEXT_LENGTH (64u * 1024u)

static int fossil_si_agent_text_is_bounded(const char *text)
{
    for (size_t i = 0; i < FOSSIL_SI_AGENT_MAX_TEXT_LENGTH; i++) {
        if (text[i] == '\0') return 1;
    }
    return text[FOSSIL_SI_AGENT_MAX_TEXT_LENGTH] == '\0';
}


int fossil_si_agent_init(fossil_si_agent_t *agent,
                                        const char *system_prompt,
                                        fossil_si_agent_step_fn step,
                                        void *user_data,
                                        size_t max_steps)
{
    if (!agent) return -1;
    if (system_prompt && !fossil_si_agent_text_is_bounded(system_prompt)) return -1;

    /* The agent owns this allocation; fossil_si_agent_free releases it. */
    agent->history = calloc(1, sizeof(*agent->history));
    if (!agent->history) return -1;

    int st = fossil_si_chat_history_init(agent->history, 16);
    if (st != 0) {
        free(agent->history);
        agent->history = NULL;
        return st;
    }

    if (system_prompt && system_prompt[0]) {
        st = fossil_si_chat_history_append(agent->history,
                                           FOSSIL_SI_CHAT_ROLE_SYSTEM,
                                           system_prompt);
        if (st != 0) {
            fossil_si_chat_history_free(agent->history);
            free(agent->history);
            agent->history = NULL;
            return st;
        }
    }

    agent->step      = step;
    agent->user_data = user_data;
    agent->max_steps = max_steps ? max_steps : 8;
    return 0;
}

int fossil_si_agent_run(fossil_si_agent_t *agent,
                                       const char *user_message)
{
    if (!agent || !user_message) return -1;
    if (!fossil_si_agent_text_is_bounded(user_message)) return -1;
    if (!agent->history) return -1;
    if (!agent->step) return -7;

    int st = fossil_si_chat_history_append(agent->history,
                                                          FOSSIL_SI_CHAT_ROLE_USER,
                                                          user_message);
    if (st != 0) return st;

    for (size_t i = 0; i < agent->max_steps; i++) {
        if (!agent->history) return -1;
        st = agent->step(agent->history, agent->user_data);
        if (st != 0) {
            return st; /* stop on any non-OK, including intentional termination */
        }
    }
    return 0;
}

void fossil_si_agent_free(fossil_si_agent_t *agent)
{
    if (!agent) return;
    fossil_si_chat_history_free(agent->history);
    free(agent->history);
    agent->history = NULL;
    agent->step      = NULL;
    agent->user_data = NULL;
}
