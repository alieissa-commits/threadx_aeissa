/***************************************************************************
 * Copyright (c) 2024 Microsoft Corporation
 * Copyright (c) 2026 Eclipse ThreadX contributors
 *
 * This program and the accompanying materials are made available under the
 * terms of the MIT License which is available at
 * https://opensource.org/licenses/MIT.
 *
 * SPDX-License-Identifier: MIT
 **************************************************************************/

#ifndef TX_USER_H
#define TX_USER_H

/* Define maximum priority levels (0 to 31).  */
#ifndef TX_MAX_PRIORITIES
#define TX_MAX_PRIORITIES                       32
#endif

/* Define minimum stack size for threads.  */
#ifndef TX_MINIMUM_STACK
#define TX_MINIMUM_STACK                        1024
#endif

/* Define default timer thread stack size and priority.  */
#ifndef TX_TIMER_THREAD_STACK_SIZE
#define TX_TIMER_THREAD_STACK_SIZE              1024
#endif

#ifndef TX_TIMER_THREAD_PRIORITY
#define TX_TIMER_THREAD_PRIORITY                0
#endif

/* Enable inline interrupt lockout for maximum execution performance.  */
#define TX_DISABLE_INLINE

/* Disable WFI in scheduler idle loop to prevent CPU clock-gating stall on bare-metal. */
#define TX_NO_WFI

#endif /* TX_USER_H */
