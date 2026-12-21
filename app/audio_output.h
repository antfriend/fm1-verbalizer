/* SPDX-License-Identifier: GPL-3.0-only WITH GPL-3.0-linking-exception */
#ifndef FM1_AUDIO_OUTPUT_H
#define FM1_AUDIO_OUTPUT_H
#include "fm1.h"
/* Reset before start or while the audio ISR is excluded. */
void fm1_output_reset(void);
/* Finish one synthesized block: master gain, USB, Bluetooth, USB recording.
 * Audio ISR only; output holds FM1_BLOCK_WORDS Q23 samples. */
FM1_AUDIO_CODE void fm1_output_mix(int32_t *output);
/* Verbalizer build: Bluetooth audio against the Verbalizer, -FM1_BALANCE_MAX
 * (the Verbalizer alone) to +FM1_BALANCE_MAX (Bluetooth alone). At 0 both are
 * at full level; either way only the other one is turned down, so nothing
 * gets louder than MASTER allows. USB audio is not affected. Control task. */
enum { FM1_BALANCE_MAX = 10 };
void fm1_output_balance(int balance);
#endif
