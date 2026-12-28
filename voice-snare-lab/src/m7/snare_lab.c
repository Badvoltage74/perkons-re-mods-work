/* Snare Lab: synthetic snare/clap/rim voice for the Pērkons voice map. */
#include <stdint.h>
#include "fw_m7.h"
#include "snare_samples.h"

int pk_vm_note_for(const void *voice);

#define SR              48000.0f
#define NOTE_REF        36
#define LEVEL           9000.0f
#define MAGIC           0x534e524cu /* SNRL */

enum { POS1 = 1, POS2 = 0, POS3 = 2 };
enum { IDLE, RUN };

typedef struct {
    const cVoice_vtbl *vtbl;
    uint8_t algo, mode, velocity, note;
    uint32_t magic;
    int32_t *param[4];
    uint8_t base_pad[0xb8 - 0x1c];
    uint8_t mute;
    uint8_t pad[3];
    int32_t gain;

    float env, noise_env, pitch_env;
    float dec, noise_dec, pitch_dec;
    float amp, tone, snap;
    float clap_env, clap_dec, clap_lp;
    uint32_t clap_gap;
    const int16_t *sm;
    uint32_t sm_len;
    float sm_pos, sm_inc, sm_lp;
    float snap_env, snap_att;
    float echo_gain;
    uint32_t echo_count, echo_wait;
    float roll_period, roll_base;
    uint32_t roll_hits, stop_epoch;
    float ph1, ph2, inc1, inc2;
    float lp, noise_lp;
    uint32_t rng;
    uint32_t clap, clap_wait;
    int32_t stage;
} sn_t;

_Static_assert(__builtin_offsetof(sn_t, algo) == OFF_cVoice_algo, "algo");
_Static_assert(__builtin_offsetof(sn_t, mode) == OFF_cVoice_mode, "mode");
_Static_assert(__builtin_offsetof(sn_t, velocity) == OFF_cVoice_velocity, "velocity");
_Static_assert(__builtin_offsetof(sn_t, note) == OFF_cVoice_accent, "note");
_Static_assert(__builtin_offsetof(sn_t, param) == OFF_cVoice_param_ptrs, "param");
_Static_assert(__builtin_offsetof(sn_t, mute) == OFF_cVoice_mute, "mute");
_Static_assert(__builtin_offsetof(sn_t, gain) == OFF_cVoice_gain, "gain");
_Static_assert(sizeof(sn_t) <= 0x4000, "fits a voice-map arena");

static inline float clampf(float x, float lo, float hi)
{
    return x < lo ? lo : (x > hi ? hi : x);
}

static float exp2f_(float x)
{
    float r = x + 0.5f;
    float fi = (float)(int32_t)r;
    if (fi > r)
        fi -= 1.0f;
    float f = x - fi;
    float p = 1.0f + f * (0.69314718f + f * (0.24022651f + f * (0.05550411f +
              f * (0.00961813f + f * (0.00133336f + f * (0.00015404f + f * 0.00001525f))))));
    union { uint32_t u; float v; } e = {(uint32_t)((int32_t)fi + 127) << 23};
    return p * e.v;
}

static float sin2pi(float p)
{
    float x = p < 0.5f ? p : p - 1.0f;
    x *= 2.0f * 3.14159265f;
    if (x > 1.5707963f)
        x = 3.14159265f - x;
    else if (x < -1.5707963f)
        x = -3.14159265f - x;
    float x2 = x * x;
    return x * (1.0f - x2 * (1.0f / 6 - x2 * (1.0f / 120 - x2 * (1.0f / 5040))));
}

static inline float knob(const sn_t *z, int k)
{
    return clampf((float)*z->param[k] * (1.0f / 4095.0f), 0.0f, 1.0f);
}

static volatile float sn_bpm;              /* BPM from the M4; 0 until first message */
static volatile uint32_t sn_stop_epoch;    /* incremented when the sequencer stops */
static volatile uint8_t sn_was_playing;

void pk_sn_tempo(const uint8_t *buf, uint32_t len)
{
    if (len < 4)
        return;
    union { uint32_t u; float f; } t = {(uint32_t)buf[0] | (uint32_t)buf[1] << 8 |
                                        (uint32_t)buf[2] << 16 | (uint32_t)buf[3] << 24};
    if (t.f >= 10.0f && t.f <= 1000.0f)
        sn_bpm = t.f;
    if (len >= 5) {
        uint8_t playing = buf[4] != 0;
        if (sn_was_playing && !playing)
            sn_stop_epoch++;                   /* STOP: kill the current roll */
        sn_was_playing = playing;
    }
}

static float decay_t60(float d)
{
    static const float t0[4] = {0.077f, 0.39f, 2.0f, 12.0f};
    static const float oct[4] = {2.3405f, 2.3584f, 2.5850f, 4.0f};
    if (d >= 0.99f)
        return 0.0f;
    float x = d * 4.0f;
    int i = x >= 3.0f ? 3 : (int)x;
    float t = x - (float)i;
    if (i == 3)
        t = (d - 0.75f) / 0.24f;
    return t0[i] * exp2f_(t * oct[i]);
}

static void update(cVoice *v)
{
    sn_t *z = (sn_t *)v;
    if (z->magic != MAGIC)
        return;
    int note = pk_vm_note_for(z);
    if (!note)
        note = z->note ? z->note : NOTE_REF;
    float tune = (knob(z, 0) - 0.5f) * 2.0f;
    float hz = 180.0f * exp2f_(tune + (float)(note - NOTE_REF) * (1.0f / 12.0f));
    if (z->mode == POS3)
        hz *= z->algo == POS1 ? 3.2f : (z->algo == POS2 ? 2.7f : 3.6f);
    z->inc1 = clampf(hz / SR, 8.0f / SR, 0.30f);
    float ratio = z->algo == POS1 ? 1.60f : (z->algo == POS2 ? 1.33f : 1.82f);
    z->inc2 = z->inc1 * ratio;

    float t60 = decay_t60(knob(z, 1));
    z->dec = t60 > 0.0f ? exp2f_(-9.965784f / (t60 * SR)) : 1.0f;
    float nt = t60 > 0.0f ? t60 * (z->mode == POS2 ? 0.30f : 0.55f) : 0.0f;
    z->noise_dec = nt > 0.0f ? exp2f_(-9.965784f / (nt * SR)) : 1.0f;
    z->pitch_dec = exp2f_(-9.965784f / (0.025f * SR));
    z->clap_dec = exp2f_(-9.965784f / (0.020f * SR));
    z->tone = knob(z, 2);
    z->snap = knob(z, 3);
    z->clap_gap = 220u + (uint32_t)(z->tone * 600.0f);
    z->noise_lp = z->mode == POS2 ? 0.065f + 0.10f * z->snap
                 : (z->algo == POS1 ? 0.22f : (z->algo == POS2 ? 0.34f : 0.48f));
    z->sm = z->mode == POS1 ? SN_CLAP : (z->mode == POS2 ? SN_RIM : SN_SNARE);
    z->sm_len = z->mode == POS1 ? SN_CLAP_LEN : (z->mode == POS2 ? SN_RIM_LEN : SN_SNARE_LEN);
    float pitch = exp2f_((knob(z, 0) - 0.5f) * 2.0f + (float)(note - NOTE_REF) * (1.0f / 12.0f));
    z->sm_inc = (float)SN_SAMPLE_RATE * (1.0f / SR) * pitch;
    z->snap_att = z->algo == POS3 ? 0.208f : 0.0017f + 0.206f * z->snap * z->snap;
}

static void trigger(cVoice *v)
{
    sn_t *z = (sn_t *)v;
    if (z->magic != MAGIC)
        return;
    if (z->algo == POS3 && z->stage == RUN && z->echo_count)
        return;                              /* ALGO 3: the roll owns the voice until STOP */
    z->stop_epoch = sn_stop_epoch;
    z->ph1 = z->ph2 = 0.0f;
    z->env = 1.0f;
    z->noise_env = z->mode == POS2 ? 0.0f : 1.0f;
    z->clap_env = 0.0f;
    z->pitch_env = 1.0f;
    z->amp = (float)z->velocity * (1.0f / 127.0f);
    z->stage = RUN;
    z->sm_pos = 0u;
    z->sm_lp = 0.0f;
    z->snap_env = 0.0f;
    z->echo_gain = 1.0f;
    z->echo_count = z->algo == POS2 ? 3u : (z->algo == POS3 ? 1u : 0u);
    z->roll_hits = 0u;
    z->echo_wait = 0u;
    z->clap = 0u;
    z->clap_wait = 0u;
    update(v);
    float roll_bpm = sn_bpm > 1.0f ? sn_bpm : 120.0f;
    z->roll_base = (60.0f / roll_bpm) * SR;    /* one beat = 4 steps */
    z->roll_period = z->roll_base / exp2f_(4.0f * z->snap);
    if (z->roll_period < 480.0f)
        z->roll_period = 480.0f;
}

static void init(cVoice *v)
{
    sn_t *z = (sn_t *)v;
    z->stage = IDLE;
    z->rng = 0x9e3779b9u ^ z->note;
    z->magic = MAGIC;
}

static int16_t render(cVoice *v)
{
    sn_t *z = (sn_t *)v;
    fw_tick_mute_fade(v);
    if (z->magic != MAGIC || z->stage == IDLE)
        return 0;
    if (z->algo == POS3 && z->echo_count && z->stop_epoch != sn_stop_epoch) {
        z->stage = IDLE;
        z->echo_count = 0u;
        z->echo_wait = 0u;
        return 0;
    }
    if (z->algo == POS3 && z->echo_count) {
        float new_period = z->roll_base / exp2f_(4.0f * z->snap);
        if (new_period < 480.0f)
            new_period = 480.0f;
        if (new_period != z->roll_period) {
            if (z->echo_wait) {
                float ratio = new_period / z->roll_period;
                z->echo_wait = (uint32_t)((float)z->echo_wait * ratio + 0.5f);
            }
            z->roll_period = new_period;
        }
    }
    if (z->echo_wait) {
        z->echo_wait--;
        return 0;
    }

    if (z->mode == POS2) {
        if (z->clap && z->clap_wait == 0) {
            z->noise_env = 1.0f;
            z->clap--;
            if (z->clap == 0)
                z->noise_env = 1.0f;              /* the tail starts with the last burst */
            z->clap_wait = z->clap_gap;
        } else if (z->clap_wait) {
            z->clap_wait--;
        }
    }

    z->env *= z->dec;
    z->noise_env *= z->noise_dec;
    z->clap_env *= z->clap_dec;
    z->pitch_env *= z->pitch_dec;
    if (z->env < 1e-5f && z->noise_env < 1e-5f && z->clap_env < 1e-5f && !z->clap && !z->echo_count) {
        z->stage = IDLE;
        return 0;
    }

    /* Three embedded one-shot samples: MODE 1 Clap, MODE 2 Rim, MODE 3 Snare. */
    if (z->sm && z->sm_len) {
        uint32_t end = z->sm_len;
        if (z->algo == POS3) {
            uint32_t frames = (uint32_t)(z->roll_period * z->sm_inc);
            if (frames < 1u)
                frames = 1u;
            if (end > 720u)
                end = 720u;                     /* ROLL: ~60 ms attack slice */
            if (end > frames)
                end = frames;                   /* keep the next hit on the tempo grid */
        }
        uint32_t i = z->sm_pos > 0.0f ? (uint32_t)z->sm_pos : 0u;
        if (i >= end) {
            if (z->algo == POS2 && z->echo_count) {
                z->echo_count--;
                z->echo_gain *= 0.55f;
                z->echo_wait = 4800u;
                z->sm_pos = 0.0f;
                z->snap_env = 0.0f;
                z->env = 1.0f;
                return 0;
            }
            if (z->algo == POS3 && z->echo_count) {
                z->roll_hits++;
                float used = z->sm_inc > 0.0f ? (float)end / z->sm_inc : z->roll_period;
                float gap = z->roll_period - used;
                z->echo_wait = gap > 0.0f ? (uint32_t)(gap + 0.5f) : 0u;
                z->sm_pos = 0.0f;
                z->snap_env = 0.0f;
                z->env = 1.0f;
                return 0;
            }
            z->stage = IDLE;
            return 0;
        }
        float frac = z->sm_pos - (float)i;
        float a = (float)z->sm[i];
        float b = i + 1u < z->sm_len ? (float)z->sm[i + 1u] : 0.0f;
        float s = a + (b - a) * frac;
        float tone = 0.04f + 0.96f * z->tone * z->tone;
        z->sm_lp += (s - z->sm_lp) * tone;
        z->snap_env += (1.0f - z->snap_env) * z->snap_att;
        s = z->sm_lp * z->snap_env;
        if (z->algo != POS3 && z->snap > 0.001f) {
            float drive = 1.0f + 4.0f * z->snap;
            float x = s * drive;
            float x2 = x * x;
            s = x * (27.0f + x2) / (27.0f + 9.0f * x2);  /* soft tanh-like overdrive */
        }
        if (z->algo != POS3)
            s *= 1.0f + 0.75f * z->snap;                 /* volume lift with drive */
        z->sm_pos += z->sm_inc;
        float out = clampf(s * z->env * z->amp * z->echo_gain, -32767.0f, 32767.0f);
        return (int16_t)(((int32_t)out * z->gain) >> 16);
    }

    float sweep = 1.0f + 0.7f * z->pitch_env;
    float p = z->ph1 + z->inc1 * sweep;
    if (p >= 1.0f)
        p -= 1.0f;
    z->ph1 = p;
    float q = z->ph2 + z->inc2 * sweep;
    if (q >= 1.0f)
        q -= 1.0f;
    z->ph2 = q;
    float body = sin2pi(p) * 0.8f + 0.32f * sin2pi(q);

    z->rng = z->rng * 1664525u + 1013904223u;
    float noise = (float)((int32_t)((z->rng >> 8) & 0xffffu) - 32768) * (1.0f / 32768.0f);
    z->lp += (noise - z->lp) * z->noise_lp;
    noise -= z->lp;
    z->clap_lp += (noise - z->clap_lp) * (0.16f + 0.18f * z->snap);
    if (z->mode == POS2)
        noise = z->clap_lp;

    float body_amt = z->mode == POS2 ? 0.0f : 0.25f + 0.75f * z->tone;
    float noise_amt = z->mode == POS2 ? 0.9f + 0.1f * z->snap
                    : z->mode == POS3 ? 0.08f + 0.22f * z->snap : 0.2f + 0.8f * z->snap;
    float clap_amp = z->mode == POS2 ? z->clap_env + z->noise_env : z->noise_env;
    float out = (body * z->env * body_amt + noise * clap_amp * noise_amt) * LEVEL * z->amp;
    out = clampf(out, -32767.0f, 32767.0f);
    return (int16_t)(((int32_t)out * z->gain) >> 16);
}

static const char sn_name[] = "7cSnareLab";
static const struct { const void *vptr; const char *name; } sn_typeinfo = {0, sn_name};
static const struct {
    const void *typeinfo;
    cVoice_vtbl vtbl;
} sn_vtable = {&sn_typeinfo, {trigger, init, update, render}};

void pk_sn_build(uint8_t *obj, unsigned out)
{
    for (unsigned i = 0; i < sizeof(sn_t); i++)
        obj[i] = 0;
    sn_t *z = (sn_t *)obj;
    z->vtbl = &sn_vtable.vtbl;
    for (int k = 0; k < 4; k++)
        z->param[k] = &FW_PARAMS[out][k];
    z->note = NOTE_REF;
    init((cVoice *)z);
}
