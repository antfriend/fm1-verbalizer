/* SPDX-License-Identifier: GPL-3.0-only WITH GPL-3.0-linking-exception */
#include "audio_output.h"
#include "fm1_engine_control.h"
#include "fm1_audio_io.h"

static unsigned output_gain;
/* Verbalizer build: the balance's two gains, 256 = unity, and where they are
 * heading. Each block moves them a little, so a turn does not click. */
static volatile uint16_t synth_target = 256, bluetooth_target = 256;
static unsigned synth_gain = 256, bluetooth_gain = 256;
static int32_t usb_pcm[FM1_BLOCK_WORDS] __attribute__((aligned(32)));
static int16_t bluetooth_pcm[FM1_BLOCK_WORDS] __attribute__((aligned(32)));

void fm1_output_reset(void) { output_gain = 0; }
void fm1_output_balance(int balance)
{
    if (balance > FM1_BALANCE_MAX) balance = FM1_BALANCE_MAX;
    if (balance < -FM1_BALANCE_MAX) balance = -FM1_BALANCE_MAX;
    unsigned left = (unsigned)(FM1_BALANCE_MAX - (balance < 0 ? -balance : balance));
    /* Squared: about 2 dB for the first step, 12 dB half-way, then silence. */
    uint16_t down = (uint16_t)(256U * left * left / (FM1_BALANCE_MAX * FM1_BALANCE_MAX));
    synth_target = balance > 0 ? down : 256U;
    bluetooth_target = balance < 0 ? down : 256U;
}
static inline __attribute__((always_inline)) unsigned approach(unsigned gain, unsigned target)
{
    int delta = (int)target - (int)gain;
    return (unsigned)((int)gain + (delta > 8 ? 8 : delta < -8 ? -8 : delta));
}
static inline __attribute__((always_inline)) int32_t limit(int64_t value)
{
    /* Bias signed 24-bit PCM into [0, 2^24). Unsigned arithmetic also
     * defines the check at the int64 limits, without two wide compares. */
    if (((uint64_t)value + 8388608U) >> 24)
        return value < 0 ? -8388608 : 8388607;
    return (int32_t)value;
}
FM1_AUDIO_CODE void fm1_output_mix(int32_t *output)
{
    if (!output) return;
    unsigned target = fm1_engine_output_level();
    if (target > 127U) target = 127U;
    int delta = (int)target - (int)output_gain;
    output_gain = (unsigned)((int)output_gain + (delta > 8 ? 8 : delta < -8 ? -8 : delta));

    synth_gain = approach(synth_gain, synth_target);
    bluetooth_gain = approach(bluetooth_gain, bluetooth_target);
    /* At most 127 * 256; with the balance in the middle, exactly MASTER. */
    unsigned synth = output_gain * synth_gain, bluetooth = output_gain * bluetooth_gain;

    uint16_t usb_gain[2] = {0, 0};
    int usb_frames = fm1_usb_audio_read(usb_pcm, FM1_BLOCK_FRAMES, usb_gain);
    unsigned left = ((unsigned)usb_gain[0] * output_gain) >> 7;
    unsigned right = ((unsigned)usb_gain[1] * output_gain) >> 7;
    /* Accumulate USB before clipping, then add Bluetooth.
     * Discard the block if the USB stream resets. */
    for (unsigned i = 0; i < FM1_BLOCK_WORDS; ++i) {
        int64_t value = ((int64_t)output[i] * synth) >> 15;
        if (usb_frames == FM1_BLOCK_FRAMES)
            value += ((int64_t)usb_pcm[i] * ((i & 1U) ? right : left)) >> 7;
        output[i] = usb_frames == -2 ? 0 : limit(value);
    }
    if (fm1_bluetooth_audio_read(bluetooth_pcm, FM1_BLOCK_FRAMES) == FM1_BLOCK_FRAMES) {
        /* output is already clipped to 24 bits. Adding signed 16-bit PCM
         * times at most 127 * 256 fits in 31 bits, and shifted down by 7 in
         * 24, so this stage needs no int64. */
        for (unsigned i = 0; i < FM1_BLOCK_WORDS; ++i) {
            int32_t value = output[i] + (((int32_t)bluetooth_pcm[i] * (int32_t)bluetooth) >> 7);
            output[i] = value > 8388607 ? 8388607 : value < -8388608 ? -8388608 : value;
        }
    }
    (void)fm1_usb_audio_write(output, FM1_BLOCK_FRAMES);
}
