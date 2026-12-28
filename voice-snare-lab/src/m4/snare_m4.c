/* Snare Lab, M4 side: sends the clock's BPM to the M7 roll. */
#include <stdint.h>
#include "pk_host.h"

static float sent;
static uint8_t sent_play;

void PK_NEXT(pk_sn_tempo_poll)(void);

void pk_sn_tempo_poll(void)
{
    PK_NEXT(pk_sn_tempo_poll)();
    float bpm = FW_CLOCK_BPM;
    if (bpm < 10.0f || bpm > 1000.0f)
        return;
    uint8_t playing = fw_seq_play_state() == 1 ? 1u : 0u;
    float d = bpm - sent;
    if (d > -0.01f && d < 0.01f && playing == sent_play)
        return;
    sent = bpm;
    sent_play = playing;
    struct { float bpm; uint8_t playing; } msg = {bpm, playing};
    pk_send_m7(PK_STREAM_SNARE_TEMPO, PK_MSG_SNARE_TEMPO, &msg, sizeof msg);
}
