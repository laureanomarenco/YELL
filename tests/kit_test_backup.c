/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments
 * Portions Copyright (C) 2026 Juan Ignacio Antonucci (Juan Jiant) */
/* (YELL) A listening-test archive for the FM-1: one song (LIBRARY) per YELL kit (SYNTH POP, ELECTROPUNK, POST PUNK,
 * EBM FACTORY), four sections each with the same plan (docs/PRUEBAS-DE-OIDO.md):
 *   A BASE  KICK + SNARE, the bass without ARP, T4 with CHORD, T5 with ARP (and CHORD)
 *   B FULL  the whole kit in a groove, the bass with ARP, T3 lead, T4 the same as A without CHORD, T5, T6
 *   C KIT   the drums alone: each of the 8 sounds on its own, half a bar each, in order (the 4th hit accented)
 *   D BASS  the bass alone: bars 1-2 without ARP (T2), bars 3-4 the same sound with ARP (T3)
 * Every section is built with the firmware's own code (ui.c apply_preset_to, eng_drum.c dx_kit_load, engines.c
 * preset_level, project.c project_capture / proj_pack), stored through the editor's backup PUT (editor_backup.c)
 * into a simulated flash and read back (LIST: the CRCs), then played (mix_block) into one WAV each.
 * (YELL) With "empty" after OUT_DIR: an empty FM-1 instead (every song empty; the current music what NEW PROJECT
 * leaves: YELL's power-on sounds, no notes, no name), the settings and user presets kept as well.
 * Usage: kit_test_backup BASE_DIR OUT_DIR [empty]. BASE_DIR holds the raw objects 1, 6, 7, 8, 9 (settings, user presets) of
 * the owner's own backup (tools/kit_test_backup.py writes them); OUT_DIR gets obj/<id>.bin (the 43 objects) and
 * wav/<song>_<section>.wav. The sounds are proposals: nobody has heard them (CLAUDE.md). */
#define main hostsim_main
#include "hostsim.c"
#undef main

static int32_t fm1_enc_take(uint32_t e) { (void)e; return 0; }
static void fm1_irq_off(void) {}
static void fm1_irq_on(void) {}
static void lcd_sync(void) {}
static void lcd_power(uint32_t s) { (void)s; }
static void lcd_wake_now(void) {}
static void lcd_blit(uint32_t x, uint32_t y, uint32_t w, uint32_t h, const uint16_t *p)
{ (void)x; (void)y; (void)w; (void)h; (void)p; }
#define FELUCCA_FLASH 1
#include "../firmware/src/gfx.c"
#include "../firmware/src/panel.c"
#include "../firmware/src/ui.c"
static void panel_setup(void) {}

static uint8_t nor[0x100000], flash_ok = 1;
static int st_read(uint32_t off, void *dst, uint32_t n) { memcpy(dst, nor + off, n); return 0; }
static int st_erase(uint32_t off) { memset(nor + off, 0xFF, 4096); return 0; }
static int st_prog(uint32_t off, const void *src, uint32_t n) { memcpy(nor + off, src, n); return 0; }
static uint32_t irq_save(void) { return 0; }
static void irq_restore(uint32_t f) { (void)f; }
static uint32_t fl_jedec_ram(void) { return 0; }
static void fl_plain_window_init(void) {}
#define FL_FAR(fn) (fn)
#include "../firmware/src/storage.c"
static void live_return(uint32_t m) { (void)m; }   /* (ui_live.c: no LIVE modifier here; system_init calls it) */
#include "../firmware/src/upreset.c"
#include "../firmware/src/project.c"

enum { ED_BACKUP_LIST = 65, ED_BACKUP_GET, ED_BACKUP_PUT };
static uint8_t rep[4096];
static uint32_t rep_n;
static void ed_b(uint32_t v) { if (rep_n < sizeof rep) rep[rep_n++] = (uint8_t)(v & 127u); }
static uint32_t ed_unpack7(const uint8_t *a, uint32_t na, uint8_t *out, uint32_t max)
{
    uint32_t n = 0;
    while (na && n < max) {
        uint32_t m = *a++, j;
        na--;
        uint32_t k = na > 7u ? 7u : na;
        if (!k || n + k > max || (m >> k))
            return 0;
        for (j = 0; j < k; j++, na--)
            out[n++] = (uint8_t)(*a++ | ((m >> j) & 1u) << 7);
    }
    return na ? 0u : n;
}
static uint8_t ed_smp_buf[512] __attribute__((aligned(4)));
static void fm1_wdt_feed(void) {}
static int ed_flash_stop(void) { return transport_busy(); }
#include "../firmware/src/editor_backup.c"

/* ------------------------------------------------------------ the plan --- */
enum { K = 1, S = 2, C = 4, HC = 8, HO = 16, T = 32, R = 64, B = 128 };   /* DRUM-X lanes (eng_drum.c) */
typedef struct {
    const char *tag;            /* the sections' names: "<tag> A BASE" .. (12 characters at most) */
    uint8_t kit, bpm;           /* DRUM preset (= DX_KITS) */
    uint8_t bass, lead, chord_e, chord_p, arp_e, arp_p, col_e, col_p;   /* T2 ANALOG, T3 ANALOG; T4 T5 T6 engine, preset */
    uint8_t bass_rate;          /* the bass ARP's RATE (N_DIV: 1 1/8, 2 1/16) */
    int8_t lead_oct;            /* T3's melody moved by octaves */
    uint8_t bass_line, chord_rh, col_rh;   /* rhythms, below */
    uint8_t roots[4];           /* each bar's chord, the key's notes (A minor) */
} genre_t;
enum { BL_8THS, BL_HOOK, BL_16THS };                /* the bass without ARP */
enum { CR_OFFBEAT, CR_PUSH, CR_HOLD, CR_DOTTED };   /* T4 */
enum { CO_HOLD, CO_8THS, CO_HITS };                 /* T6 */
#define A_ 57
#define F_ 53
#define C_ 60
#define G_ 55
static const genre_t G[4] = {
    {"SPOP", 0, 118, 0, 2, ENGI_ANALOG, 3, ENGI_ANALOG, 36, ENGI_PHASE, 13, 2, 0, BL_8THS, CR_OFFBEAT, CO_HOLD,
     {A_, F_, C_, G_}},          /* POP BASS, POP LEAD, POP STAB, ARP PLUCK, GLASS PAD (PHASE) */
    {"EPUNK", 1, 132, 4, 6, ENGI_ANALOG, 7, ENGI_LOFI, 13, ENGI_ANALOG, 41, 2, 0, BL_8THS, CR_PUSH, CO_8THS,
     {A_, F_, C_, G_}},          /* PUNK BASS, PUNK LEAD, PUNK STAB, GB ARP (LOFI), PUNK GTR */
    {"PPUNK", 2, 126, 9, 42, ENGI_ANALOG, 15, ENGI_ANALOG, 24, ENGI_PHASE, 3, 1, -1, BL_HOOK, CR_HOLD, CO_HOLD,
     {A_, F_, C_, G_}},          /* the owner's references: HOOK BASS, POST GTR, FACTORY PAD, PLUCK, DARK GLASS */
    {"EBM", 3, 120, 12, 14, ENGI_PHASE, 14, ENGI_PHASE, 7, ENGI_NOISE, 0, 2, -1, BL_16THS, CR_DOTTED, CO_HITS,
     {A_, A_, F_, G_}},          /* EBM BASS, IND SIREN, DIGI STAB, RESO, IND CLANG */
};

/* the genre's groove, bar b (0..3), step s (0..15): the lanes hit */
static uint32_t groove(uint32_t g, uint32_t b, uint32_t s)
{
    uint32_t h = 0;
    switch (g) {
    case 0:                                          /* SYNTH POP: four on the floor, 8th hats, an open one on the 4's and */
        if (s % 4u == 0u) h |= K;
        if (s == 4u || s == 12u) h |= S;
        if (s == 12u) h |= C;
        if (s % 2u == 0u && s != 14u) h |= HC;
        if (s == 14u && b < 3u) h |= HO;
        if (b == 3u && s >= 12u) h |= T;            /* a tom fill closes the 4 bars */
        if (s == 7u && b % 2u) h |= R;
        if (b == 0u && s == 0u) h |= B;
        break;
    case 1:                                          /* ELECTROPUNK: driving, 16th hats, clap on the snare */
        if (s % 4u == 0u || s == 10u) h |= K;
        if (s == 4u || s == 12u) h |= S | C;
        if (s % 4u == 2u) h |= HO;
        else if (s % 2u) h |= HC;
        if (b == 3u && s >= 13u) h = (h & ~(uint32_t)(HC | HO)) | T;
        if ((b == 1u && s == 15u) || (b == 2u && s == 7u)) h |= R;
        if ((b == 0u || b == 2u) && s == 0u) h |= B;
        break;
    case 2:                                          /* POST PUNK: floor toms on the off-beats, rim, sparse kick */
        if (s == 0u || s == 8u || (s == 10u && b % 2u)) h |= K;
        if (s == 4u || s == 12u) h |= S;
        if (s == 6u || s == 14u || (b == 3u && (s == 13u || s == 15u))) h |= T;
        if (s % 2u == 0u) h |= (s == 10u && b % 2u) ? HO : HC;
        if (b == 3u && (s == 4u || s == 12u)) h |= C;
        if ((s == 3u || s == 11u) && b % 2u == 0u) h |= R;
        if (b == 0u && s == 0u) h |= B;
        break;
    default:                                         /* EBM: four on the floor, off-beat hats, ticks, metal (T6) */
        if (s % 4u == 0u) h |= K;
        if (s == 4u || s == 12u) h |= S;
        if (s == 12u) h |= C;
        if (s % 4u == 2u) h |= (b == 3u && s == 14u) ? HO : HC;
        if ((b == 1u && s == 15u) || (b == 3u && s == 13u)) h |= T;
        if (s == 7u || s == 15u) h |= R;
        if ((b == 0u || b == 2u) && s == 0u) h |= B;
        break;
    }
    return h;
}

static void notes_at(track_t *t, uint32_t at, uint32_t len, const uint8_t *notes, uint32_t n)
{
    uint32_t i, k;
    for (i = 0; i < len && at + i < NSTEP; i++) {
        step_t *s = &t->step[at + i];
        memset(s, 0, sizeof *s);
        s->time = i ? ST_TIE : ST_NOTE;
        if (!i) {
            s->n = (uint8_t)n;
            for (k = 0; k < n; k++) s->note[k] = notes[k];
            s->vel = 100;
        }
    }
}
static void note_at(track_t *t, uint32_t at, uint32_t len, uint32_t note)
{
    uint8_t n = (uint8_t)note;
    notes_at(t, at, len, &n, 1);
}
/* ARP and CHORD (the ARP page, SCL > CHORD) shape what is played on the keys, not the steps: recorded, they write what
 * they played (seq.c: CHORD the chord into one step, the ARP its notes one by one). The sections hold that: */
static uint32_t chord_of(const track_t *t, uint32_t root, uint8_t *out)   /* the chord CHORD plays on that key */
{
    uint8_t tmp[KB_CH + 1];
    uint32_t n = chord_build(t, root, tmp), i;
    if (n > 4u) n = 4u;                              /* (a step holds four notes) */
    for (i = 0; i < n; i++) out[i] = tmp[i];
    return n;
}
/* the ARP UP over the notes (sorted), oct octaves, a note every `every` steps, for `steps` steps from at */
static void arp_write(track_t *t, uint32_t at, uint32_t steps, const uint8_t *notes, uint32_t n, uint32_t oct, uint32_t every)
{
    uint32_t k, s;
    for (k = 0, s = 0; s < steps; s += every, k++)
        note_at(t, at + s, 1, notes[k % n] + 12u * ((k / n) % oct));
}
static void drums_at(track_t *t, uint32_t at, uint32_t hits, uint32_t acc)
{
    step_t *s = &t->step[at];
    memset(s, 0, sizeof *s);
    s->time = hits ? ST_NOTE : ST_REST;
    s->hit = (uint8_t)hits;
    s->acc = (uint8_t)(hits & acc);
    s->vel = hits ? 100 : 0;
}
static void clear_steps(track_t *t)
{
    uint32_t i;
    for (i = 0; i < NSTEP; i++) {
        memset(&t->step[i], 0, sizeof t->step[i]);
        t->step[i].time = ST_REST;
    }
}
/* a track: engine e, preset p, its sends as the preset has them (as PRESETS does), its starting LEVEL, 4 bars of
 * 1/16 (LEN 64), the key A minor (SCL: ROOT A, MIN: the CHORD's TRIADs in it), no ARP, no CHORD */
static void sound(track_t *t, uint32_t e, uint32_t p)
{
    set_engine_of(t, e);
    apply_preset_to(t, p);
    t->engine = t->eng_req;
    t->p[P_LEVEL] = (int16_t)preset_level(e, t->preset);
    t->p[P_SLEN] = 64;
    t->p[P_SDIV] = 2;
    t->p[P_ROOT] = 9;
    t->p[P_SCALE] = 2;
    t->p[P_AMODE] = 0;
    t->p[P_CHRD] = 0;
    clear_steps(t);
}
static void arp_on(track_t *t, uint32_t rate, uint32_t oct)
{
    t->p[P_AMODE] = 1;                               /* UP */
    t->p[P_ARATE] = (int16_t)rate;
    t->p[P_AOCT] = (int16_t)oct;
}
static void chord_on(track_t *t)
{
    t->p[P_CHRD] = 1;                                /* TRIAD (of the key's: Am F C G) */
    t->p[P_CVOI] = 0;                                /* CLOSE */
    t->p[P_VOICE] = V_POLY;                          /* (a chord sounds in POLY only: seq.c chord_build) */
}

static void bass_plain(track_t *t, const genre_t *g, uint32_t bars)
{
    uint32_t b, s;
    for (b = 0; b < bars; b++) {
        uint32_t n = g->roots[b] - 24u, o = b * 16u;
        switch (g->bass_line) {
        case BL_HOOK:                                /* a melodic line, as the owner's post punk parts (raw/64) */
            note_at(t, o, 2, n); note_at(t, o + 4u, 1, n); note_at(t, o + 6u, 1, n);
            note_at(t, o + 8u, 2, n + 12u); note_at(t, o + 12u, 1, n + 7u); note_at(t, o + 14u, 1, n + 12u);
            break;
        case BL_16THS:
            for (s = 0; s < 16u; s++) note_at(t, o + s, 1, s % 4u == 3u ? n + 12u : n);
            break;
        default:
            for (s = 0; s < 16u; s += 2u) note_at(t, o + s, 1, n);
            break;
        }
    }
}
static void bass_arp(track_t *t, const genre_t *g, uint32_t from, uint32_t bars)   /* the ARP on each bar's root */
{
    uint32_t b;
    for (b = 0; b < bars; b++) {
        uint8_t n = (uint8_t)(g->roots[b] - 24u);
        arp_write(t, (from + b) * 16u, 16, &n, 1, (uint32_t)t->p[P_AOCT], t->p[P_ARATE] == 1 ? 2u : 1u);
    }
}
static void chord_part(track_t *t, const genre_t *g)
{
    static const uint8_t PUSH[] = {0, 3, 6, 10, 12}, DOT[] = {0, 3, 6, 10, 13};
    uint32_t b, i, c;
    uint8_t n[4];
    for (b = 0; b < 4u; b++) {
        uint32_t o = b * 16u;
        c = chord_of(t, g->roots[b], n);             /* (CHORD OFF: the key's note alone) */
        switch (g->chord_rh) {
        case CR_OFFBEAT: for (i = 2; i < 16u; i += 4u) notes_at(t, o + i, 1, n, c); break;
        case CR_PUSH: for (i = 0; i < sizeof PUSH; i++) notes_at(t, o + PUSH[i], 2, n, c); break;
        case CR_DOTTED: for (i = 0; i < sizeof DOT; i++) notes_at(t, o + DOT[i], 1, n, c); break;
        default: notes_at(t, o, 16, n, c); break;
        }
    }
}
static void arp_part(track_t *t, const genre_t *g)
{
    uint32_t b, c;
    uint8_t n[4];
    for (b = 0; b < 4u; b++) {                       /* the chord of the bar's key, arpeggiated (CHORD + ARP held) */
        c = chord_of(t, g->roots[b] + 12u, n);
        arp_write(t, b * 16u, 16, n, c, (uint32_t)t->p[P_AOCT], 1);
    }
}
static void lead_part(track_t *t, const genre_t *g)
{
    static const uint8_t M[][3] = {                  /* step, length, note: over Am F C G */
        {0, 3, 76}, {4, 2, 74}, {6, 2, 72}, {8, 6, 69}, {14, 2, 72},
        {16, 6, 69}, {24, 2, 72}, {26, 2, 69}, {28, 4, 65},
        {32, 3, 67}, {36, 2, 69}, {38, 2, 72}, {40, 6, 76}, {46, 2, 74},
        {48, 8, 74}, {56, 4, 71}, {60, 4, 67}};
    uint32_t i;
    for (i = 0; i < sizeof M / sizeof M[0]; i++)
        note_at(t, M[i][0], M[i][1], (uint32_t)((int32_t)M[i][2] + 12 * g->lead_oct));
}
static void color_part(track_t *t, const genre_t *g)
{
    static const uint8_t HOLD_SPOP[4] = {72, 69, 76, 71}, HOLD_PP[4] = {64, 60, 67, 62};
    uint32_t b, s;
    for (b = 0; b < 4u; b++) {
        uint32_t o = b * 16u;
        switch (g->col_rh) {
        case CO_8THS: for (s = 0; s < 16u; s += 2u) note_at(t, o + s, 1, g->roots[b] - 12u); break;
        case CO_HITS: note_at(t, o + 6u, 1, 57); note_at(t, o + 14u, 1, 57); break;
        default: note_at(t, o, 16, (g->kit == 0 ? HOLD_SPOP : HOLD_PP)[b]); break;
        }
    }
}

/* section k (0 A .. 3 D) of genre gi into the runtime */
static void build(uint32_t gi, uint32_t k)
{
    static const char *const SEC[4] = {"A BASE", "B FULL", "C KIT", "D BASS"};
    const genre_t *g = &G[gi];
    track_t *td = &trk[0], *tb = &trk[1], *tl = &trk[2], *tc = &trk[3], *ta = &trk[4], *tx = &trk[5];
    uint32_t b, s, i;
    system_init();
    song.g[G_BPM] = g->bpm;
    sound(td, ENGI_DRUM, g->kit);
    dx_kit_load(g->kit);                             /* the section's kit: the DRUM preset's (ui.c apply_preset) */
    sound(tb, ENGI_ANALOG, g->bass);
    sound(tl, ENGI_ANALOG, g->lead);
    sound(tc, g->chord_e, g->chord_p);
    sound(ta, g->arp_e, g->arp_p);
    sound(tx, g->col_e, g->col_p);
    arp_on(ta, 2, 2);                                /* T5: ARP UP 1/16 over two octaves, on the chord */
    chord_on(ta);
    switch (k) {
    case 0:                                          /* A: KICK + SNARE, the bass alone without ARP, T4 CHORD, T5 ARP */
        for (b = 0; b < 4u; b++)
            for (s = 0; s < 16u; s++)
                drums_at(td, b * 16u + s, groove(gi, b, s) & (K | S), s == 0u ? K : 0u);
        bass_plain(tb, g, 4);
        chord_on(tc);
        chord_part(tc, g);
        arp_part(ta, g);
        break;
    case 1:                                          /* B: the whole kit, the bass with ARP, T4 without CHORD, all */
        for (b = 0; b < 4u; b++)
            for (s = 0; s < 16u; s++)
                drums_at(td, b * 16u + s, groove(gi, b, s), s == 0u ? K : 0u);
        arp_on(tb, g->bass_rate, 2);
        bass_arp(tb, g, 0, 4);
        lead_part(tl, g);
        chord_part(tc, g);
        arp_part(ta, g);
        color_part(tx, g);
        break;
    case 2: {                                        /* C: each drum sound alone, half a bar each, KICK .. BELL */
        for (i = 0; i < 8u; i++) {
            uint32_t lane = 1u << i;
            for (s = 0; s < 8u; s++) {
                uint32_t on = i == 3u ? 1u : i == 4u ? s % 4u == 0u : i == 7u ? s == 0u : s % 2u == 0u;
                drums_at(td, i * 8u + s, on ? lane : 0u, s == 6u ? lane : 0u);
            }
        }
        break;
    }
    default:                                         /* D: the bass alone: bars 1-2 plain (T2), 3-4 with ARP (T3) */
        sound(tl, ENGI_ANALOG, g->bass);
        bass_plain(tb, g, 2);
        arp_on(tl, g->bass_rate, 2);
        bass_arp(tl, g, 2, 2);
        break;
    }
    for (i = 0; i < NTRK; i++) pat_sig[i] = steps_sig(&trk[i]);
    chain_config.count = 4;                          /* SONG: A B C D, 4 bars each, round and round */
    for (i = 0; i < 4u; i++) { chain_config.row[i].slot = (uint8_t)i; chain_config.row[i].bars = 4; }
    SONG_END(&chain_config) = SONG_FOREVER;
    snprintf(proj_name, sizeof proj_name, "%s %s", g->tag, SEC[k]);
}

/* ------------------------------------------------- (YELL 0.0.4) the presets' songs --- */
/* `presets`: song 1 GORE (ambient and downtempo after Bohren & der Club of Gore: slow, ACOUSTIC kit), song 2 WIND (the
 * winds: Death in June's trumpets, war horns: a march, INDUSTRIAL kit). Every new or changed preset sounds in a full
 * part, alone in C (one a bar), and in D without drums */
static const char *const PTAG[3] = {"GORE", "WIND", "SHOUT"};
static const char *const PSEC[3][4] = {{"A NOCHE", "B DOWN", "C KEYS", "D DRONE"}, {"A MARCH", "B CALLS", "C SOLO", "D LENTO"},
                                        {"A PUNK", "B EBM", "C VOCES", "D INDUST"}};   /* (YELL 0.0.5) */
#define PR_A(n) ENGI_ANALOG, ANALOG_AMB + (n)
static const uint8_t ROOTS_M[4] = {A_, F_, C_, G_};
static void hold_chords(track_t *t, uint32_t from, uint32_t bars, int32_t oct)   /* CHORD on: a triad a bar, held */
{
    uint32_t b, c;
    uint8_t n[4];
    for (b = 0; b < bars; b++) {
        c = chord_of(t, (uint32_t)((int32_t)ROOTS_M[(from + b) % 4u] + 12 * oct), n);
        notes_at(t, (from + b) * 16u, 16, n, c);
    }
}
static void long_roots(track_t *t, uint32_t from, uint32_t bars, int32_t oct, uint32_t len)   /* the roots, len steps each */
{
    uint32_t b, s;
    for (b = 0; b < bars; b++)
        for (s = 0; s < 16u; s += len)
            note_at(t, (from + b) * 16u + s, len, (uint32_t)((int32_t)ROOTS_M[(from + b) % 4u] + 12 * oct));
}
static void slow_melody(track_t *t, uint32_t from, uint32_t bars, int32_t oct)    /* lead_part's line, where asked */
{
    static const uint8_t M[][3] = {
        {0, 6, 76}, {6, 2, 74}, {8, 8, 72}, {16, 10, 69}, {28, 4, 72},
        {32, 6, 67}, {38, 2, 69}, {40, 8, 72}, {48, 12, 71}, {60, 4, 67}};
    uint32_t i;
    for (i = 0; i < sizeof M / sizeof M[0]; i++)
        if (M[i][0] >= (from % 4u) * 16u && M[i][0] < (from % 4u + bars) * 16u)
            note_at(t, from * 16u + M[i][0] - (from % 4u) * 16u, M[i][1], (uint32_t)((int32_t)M[i][2] + 12 * oct));
}
static void fanfare(track_t *t, uint32_t from, uint32_t bars, int32_t oct, int call)   /* triad tones, a march's rhythm */
{
    static const uint8_t F[][3] = {{0, 2, 0}, {2, 1, 0}, {3, 1, 0}, {4, 4, 1}, {8, 3, 2}, {11, 1, 1}, {12, 4, 0}};
    static const uint8_t B[][3] = {{0, 1, 0}, {1, 1, 0}, {2, 2, 1}, {4, 2, 2}, {6, 2, 1}, {8, 6, 2}, {14, 2, 0}};
    uint32_t b, i, c;
    uint8_t n[4];
    for (b = 0; b < bars; b++) {
        c = chord_of(t, (uint32_t)((int32_t)ROOTS_M[(from + b) % 4u] + 12 * oct), n);
        for (i = 0; i < 7u; i++) {
            const uint8_t *e = call ? B[i] : F[i];
            note_at(t, (from + b) * 16u + e[0], e[1], n[e[2] % c]);
        }
    }
}
static void horn_call(track_t *t, uint32_t from, uint32_t bars, int32_t oct)   /* long tones: the root, then the fifth */
{
    uint32_t b, c;
    uint8_t n[4];
    for (b = 0; b < bars; b++) {
        c = chord_of(t, (uint32_t)((int32_t)ROOTS_M[(from + b) % 4u] + 12 * oct), n);
        note_at(t, (from + b) * 16u, 8, n[0]);
        note_at(t, (from + b) * 16u + 8u, 8, n[2 % c]);
    }
}
static void p_drums(track_t *t, uint32_t song, uint32_t from, uint32_t bars, int full)
{
    uint32_t b, s, h;
    for (b = from; b < from + bars; b++)
        for (s = 0; s < 16u; s++) {
            if (!song) {                             /* GORE: half time, a brushed feel; DOWN: a slow break */
                h = (s == 0u ? K : 0u) | (s == 8u ? S : 0u);
                if (full) h |= (s % 4u == 0u ? HC : 0u) | (s == 10u ? K : 0u) | (b == 3u && s == 14u ? HO : 0u) |
                               (s == 6u && b % 2u ? R : 0u);
            } else {                                 /* WIND: a march: kick on 1 and 3, the snare's drag, toms */
                h = (s == 0u || s == 8u ? K : 0u) | (s == 4u || s == 12u ? S : 0u);
                if (full) h |= (s == 14u || s == 15u ? S : 0u) | (s == 2u || s == 10u ? T : 0u) | (b == 0u && s == 0u ? B : 0u) |
                               (s % 2u == 0u && s != 4u && s != 12u ? HC : 0u);
            }
            drums_at(t, b * 16u + s, h, s == 0u ? K : 0u);
        }
}
static void build_p(uint32_t si, uint32_t k)
{
    track_t *td = &trk[0], *tb = &trk[1], *tl = &trk[2], *tc = &trk[3], *ta = &trk[4], *tx = &trk[5];
    uint32_t i;
    system_init();
    for (i = 0; i < NTRK; i++) clear_steps(&trk[i]);
    if (si == 0u) {                                  /* GORE, 66 BPM */
        song.g[G_BPM] = 66;
        sound(td, ENGI_DRUM, 9);                     /* ACOUSTIC */
        dx_kit_load(9);
        sound(tb, PR_A(0));                          /* DOOM BASS */
        sound(tl, ENGI_ANALOG, 25);                  /* GORE SAX */
        sound(tc, ENGI_FM6, FM6_AMB);                /* GORE RHODES */
        sound(ta, ENGI_FM6, FM6_AMB + 1u);           /* NOIR VIBES */
        sound(tx, PR_A(1));                          /* MELLO STR */
        chord_on(tc); chord_on(tx);
        switch (k) {
        case 0:                                      /* A: the sax over the Rhodes, vibes, strings, half time */
            p_drums(td, 0, 0, 4, 0);
            long_roots(tb, 0, 4, -2, 8);
            slow_melody(tl, 0, 4, -1);
            hold_chords(tc, 0, 4, 0);
            arp_on(ta, 1, 2); chord_on(ta);
            for (i = 0; i < 4u; i++) { uint8_t n[4]; uint32_t c = chord_of(ta, ROOTS_M[i] + 12u, n); arp_write(ta, i * 16u, 16, n, c, 2, 2); }
            hold_chords(tx, 0, 4, -1);
            break;
        case 1:                                      /* B: downtempo: FLUGEL, DOWN KEYS, AMB DRONE, the slow break */
            sound(tl, ENGI_PHASE, PHASE_AMB + 1u);   /* FLUGEL */
            sound(tc, ENGI_PHASE, PHASE_AMB);        /* DOWN KEYS */
            sound(tx, PR_A(2));                      /* AMB DRONE */
            chord_on(tc); chord_on(tx);
            p_drums(td, 0, 0, 4, 1);
            long_roots(tb, 0, 4, -2, 4);
            slow_melody(tl, 0, 4, 0);
            for (i = 0; i < 4u; i++) { uint8_t n[4]; uint32_t c = chord_of(tc, ROOTS_M[i], n); notes_at(tc, i * 16u, 3, n, c); notes_at(tc, i * 16u + 6u, 2, n, c); notes_at(tc, i * 16u + 10u, 4, n, c); }
            long_roots(tx, 0, 4, -1, 16);
            break;
        case 2:                                      /* C: the keys alone, a bar each: RHODES, VIBES, DOWN KEYS, MELLO */
            sound(tb, ENGI_PHASE, PHASE_AMB);        /* (T2 for DOWN KEYS here) */
            chord_on(tb);
            hold_chords(tc, 0, 1, 0);
            { uint8_t n[4]; uint32_t c = chord_of(ta, ROOTS_M[1] + 12u, n); arp_write(ta, 16, 16, n, c, 2, 2); }
            hold_chords(tb, 2, 1, 0);
            hold_chords(tx, 3, 1, -1);
            break;
        default:                                     /* D: AMB DRONE and DOOM BASS, no drums */
            sound(tx, PR_A(2));
            long_roots(tx, 0, 4, -1, 16);
            long_roots(tb, 0, 4, -2, 8);
            break;
        }
    } else if (si == 2u) {                           /* (YELL 0.0.5) SHOUT: the shouted voices; INDUSTRIAL's kit */
        static const uint8_t SH[4] = {0, 4, 8, 12};  /* a syllable a beat */
        song.g[G_BPM] = 132;
        sound(td, ENGI_DRUM, k == 1u ? 3u : k == 3u ? 8u : 1u);   /* ELECTROPUNK, EBM FACTORY, INDUSTRIAL */
        dx_kit_load(k == 1u ? 3u : k == 3u ? 8u : 1u);
        sound(tb, ENGI_ANALOG, k == 1u ? 12u : 4u);  /* EBM BASS, PUNK BASS */
        sound(tl, 5u, k == 1u ? FORMANT_SHOUT + 3u : FORMANT_SHOUT);   /* EBM BARK, PUNK SHOUT */
        sound(tc, 5u, k == 1u ? FORMANT_SHOUT + 4u : FORMANT_SHOUT + 1u);   /* SCREAM, GANG OI */
        sound(ta, 5u, FORMANT_SHOUT + 2u); /* GRITO ES */
        sound(tx, ENGI_ANALOG, ANALOG_GTR);          /* PUNK GTR */
        switch (k) {
        case 0:                                      /* A: punk: the shout on the beats of bars 1 and 3, the gang's OI in 2 and 4 */
            for (i = 0; i < 4u; i++) {
                uint32_t b, s2;
                for (s2 = 0; s2 < 16u; s2++)
                    drums_at(td, i * 16u + s2, (s2 % 4u == 0u || s2 == 10u ? K : 0u) | (s2 == 4u || s2 == 12u ? S : 0u) | (s2 % 2u ? HC : 0u), K);
                for (b = 0; b < 16u; b += 2u) note_at(tb, i * 16u + b, 1, ROOTS_M[i] - 24u);
                for (b = 0; b < 16u; b += 4u) note_at(tx, i * 16u + b, 3, ROOTS_M[i] - 12u);
                for (b = 0; b < 4u; b++) note_at(i % 2u ? tc : tl, i * 16u + SH[b], 2, i % 2u ? 64u : 67u);
            }
            break;
        case 1:                                      /* B: EBM: the bark on the beats, a scream across bar 4 */
            for (i = 0; i < 4u; i++) {
                uint32_t b, s2;
                for (s2 = 0; s2 < 16u; s2++)
                    drums_at(td, i * 16u + s2, (s2 % 4u == 0u ? K : 0u) | (s2 == 4u || s2 == 12u ? S : 0u) | (s2 % 4u == 2u ? HC : 0u), K);
                for (b = 0; b < 16u; b++) note_at(tb, i * 16u + b, 1, (b % 4u == 3u ? 12u : 0u) + ROOTS_M[i] - 24u);
                if (i < 3u) for (b = 0; b < 3u; b++) note_at(tl, i * 16u + SH[b], 2, 52);
            }
            note_at(tc, 48, 14, 64);
            break;
        case 2:                                      /* C: the voices alone, a bar each: SHOUT, GANG OI, GRITO, BARK (and SCREAM) */
            for (i = 0; i < 4u; i++) note_at(tl, SH[i], 2, 67);
            for (i = 0; i < 4u; i++) note_at(tc, 16u + SH[i], 2, 64);
            for (i = 0; i < 3u; i++) note_at(ta, 32u + SH[i], 3, 67);
            sound(tx, 5u, FORMANT_SHOUT + 3u);
            for (i = 0; i < 3u; i++) note_at(tx, 48u + SH[i], 2, 52);
            break;
        default: {                                   /* D: INDUSTRIAL's sounds alone, half a bar each (as the kits' C) */
            uint32_t s2;
            for (i = 0; i < 8u; i++)
                for (s2 = 0; s2 < 8u; s2++) {
                    uint32_t on = i == 3u ? 1u : i == 4u ? s2 % 4u == 0u : i == 7u ? s2 == 0u : s2 % 2u == 0u;
                    drums_at(td, i * 8u + s2, on ? 1u << i : 0u, s2 == 6u ? 1u << i : 0u);
                }
            break;
        }
        }
    } else {                                         /* WIND, 92 BPM */
        song.g[G_BPM] = 92;
        sound(td, ENGI_DRUM, 8);                     /* INDUSTRIAL */
        dx_kit_load(8);
        sound(tb, PR_A(0));                          /* DOOM BASS */
        sound(tl, ENGI_PHASE, PHASE_AMB + 2u);       /* WAR TRUMPET */
        sound(tc, PR_A(4));                          /* LOW HORNS */
        sound(ta, PR_A(3));                          /* BUGLE */
        sound(tx, ENGI_FM6, 3);                      /* WAR HORN */
        chord_on(tc);
        switch (k) {
        case 0:                                      /* A: the march, the trumpet's fanfare, the horns' chords and calls */
            p_drums(td, 1, 0, 4, 1);
            long_roots(tb, 0, 4, -2, 8);
            fanfare(tl, 0, 4, 0, 0);
            hold_chords(tc, 0, 4, -1);
            horn_call(tx, 0, 4, 0);
            break;
        case 1:                                      /* B: the bugle's calls, the sax and the horns under them */
            sound(tl, ENGI_ANALOG, 25);              /* GORE SAX */
            p_drums(td, 1, 0, 4, 0);
            long_roots(tb, 0, 4, -2, 8);
            fanfare(ta, 0, 4, 0, 1);
            slow_melody(tl, 0, 4, -1);
            hold_chords(tc, 0, 4, -1);
            break;
        case 2:                                      /* C: alone, a bar each: TRUMPET, WAR HORN, BUGLE, LOW HORNS */
            fanfare(tl, 0, 1, 0, 0);
            horn_call(tx, 1, 1, 0);
            fanfare(ta, 2, 1, 0, 1);
            hold_chords(tc, 3, 1, -1);
            break;
        default:                                     /* D: slow: GORE SAX, then FLUGEL, over MELLO STR, no drums */
            sound(tl, ENGI_ANALOG, 25);
            sound(ta, ENGI_PHASE, PHASE_AMB + 1u);
            sound(tx, PR_A(1));
            chord_on(tx);
            slow_melody(tl, 0, 2, -1);
            slow_melody(ta, 2, 2, 0);
            hold_chords(tx, 0, 4, -1);
            break;
        }
    }
    for (i = 0; i < NTRK; i++) pat_sig[i] = steps_sig(&trk[i]);
    chain_config.count = 4;
    for (i = 0; i < 4u; i++) { chain_config.row[i].slot = (uint8_t)i; chain_config.row[i].bars = 4; }
    SONG_END(&chain_config) = SONG_FOREVER;
    snprintf(proj_name, sizeof proj_name, "%s %s", PTAG[si], PSEC[si][k]);
}
static int pmode;                                    /* `presets`: the songs above, not the kits' */
static const char *stag(uint32_t s) { return pmode ? PTAG[s] : G[s].tag; }

/* ------------------------------------------------------------ the archive --- */
#define NOBJ 43u
static uint8_t obj[NOBJ][4096];
static uint32_t obj_len[NOBJ], obj_id[NOBJ];
static int obj_ix(uint32_t id) { uint32_t i; for (i = 0; i < NOBJ; i++) if (obj_id[i] == id) return (int)i; return -1; }
static int load_base(const char *dir, uint32_t id)
{
    char p[1024];
    FILE *f;
    int i = obj_ix(id);
    snprintf(p, sizeof p, "%s/%u.bin", dir, id);
    if (!(f = fopen(p, "rb"))) { obj_len[i] = 0; return 0; }   /* (an empty object in the base: none) */
    obj_len[i] = (uint32_t)fread(obj[i], 1, sizeof obj[i], f);
    fclose(f);
    return 1;
}
static void put32(uint8_t *a, uint32_t v) { for (uint32_t i = 0; i < 5u; i++) a[i] = (uint8_t)((v >> (7u * i)) & 127u); }
static uint32_t call(uint32_t cmd, const uint8_t *a, uint32_t n) { rep_n = 0; ed_backup_handle(cmd, a, n); return rep_n; }
static uint32_t put_all(uint32_t id, const uint8_t *p, uint32_t len)
{
    uint8_t a[16 + 300];
    uint32_t off, rc;
    a[0] = 0; a[1] = (uint8_t)id; put32(a + 2, len); put32(a + 7, st_crc32(p, len));
    call(ED_BACKUP_PUT, a, 12);
    if ((rc = rep[2])) return rc;
    for (off = 0; off < len; off += 256u) {
        uint32_t n = len - off > 256u ? 256u : len - off, k = 7, i;
        const uint8_t *q = p + off;
        a[0] = 1; a[1] = (uint8_t)id; put32(a + 2, off);
        while (n) {
            uint32_t g = n > 7u ? 7u : n, m = 0;
            for (i = 0; i < g; i++) m |= (uint32_t)(q[i] >> 7) << i;
            a[k++] = (uint8_t)m;
            for (i = 0; i < g; i++) a[k++] = q[i] & 127u;
            q += g; n -= g;
        }
        call(ED_BACKUP_PUT, a, k);
        if ((rc = rep[2])) return rc;
    }
    a[0] = 2; a[1] = (uint8_t)id;
    call(ED_BACKUP_PUT, a, 2);
    return rep[2];
}
static void write_file(const char *path, const void *p, uint32_t n)
{
    FILE *f = fopen(path, "wb");
    if (!f) { fprintf(stderr, "cannot write %s\n", path); exit(1); }
    fwrite(p, 1, n, f);
    fclose(f);
}

/* the section as the device plays it: 4 bars into a WAV; each track's notes started and its most voices at once */
static int render(const project_t *q, const char *path, uint32_t starts[NTRK], uint32_t most[NTRK])
{
    FILE *w = fopen(path, "wb");
    uint32_t frames, f, i, k;
    if (!w || project_restore_runtime(q)) return 1;
    frames = (uint32_t)((uint64_t)FS * 16u * 60u / (uint32_t)song.g[G_BPM]) + FS;
    memset(starts, 0, NTRK * sizeof *starts);
    memset(most, 0, NTRK * sizeof *most);
    transport_req = 1;
    wav_hdr(w, frames);
    for (f = 0; f < frames; f += CTL) {
        int32_t o[2 * CTL];
        uint32_t a0 = vage;
        if (f + CTL >= frames - FS && song.playing) transport_req = 2;   /* (the last second: the tails) */
        mix_block(o, CTL);
        for (k = 0; k < NTRK; k++) {
            uint32_t on = 0;
            starts[k] += started_since(&trk[k], a0);
            for (i = 0; i < NVOICE; i++) on += trk[k].v[i].active && trk[k].v[i].stage < 3u;
            if (on > most[k]) most[k] = on;
        }
        for (i = 0; i < CTL; i++) wav_put(w, o[2 * i], o[2 * i + 1]);
    }
    fclose(w);
    transport_req = 2;
    mix_block((int32_t[2 * CTL]){0}, CTL);
    return 0;
}

int main(int argc, char **argv)
{
    static project_t q;
    static project_store_t st;
    static song_index_t idx;
    static const char *const SEC[4] = {"A", "B", "C", "D"};
    char path[1024];
    uint32_t i, s, k, fail = 0, ns;
    if (argc < 3) { fprintf(stderr, "usage: kit_test_backup BASE_DIR OUT_DIR [empty]\n"); return 2; }
    pmode = argc > 3 && !strcmp(argv[3], "presets");
    ns = argc > 3 && !strcmp(argv[3], "empty") ? 0u : pmode ? 3u : 4u;   /* the songs made */
    for (i = 0; i < NOBJ; i++) obj_id[i] = ED_BK_IDS[i];
    for (i = 0; i < 5u; i++) load_base(argv[1], (uint32_t[]){1, 6, 7, 8, 9}[i]);
    if (!obj_len[obj_ix(1)]) { fprintf(stderr, "the base has no settings (object 1)\n"); return 1; }

    memset(nor, 0xFF, sizeof nor);
    panel = PANEL_DEFAULT;
    settings_init();
    host_tracks_init();
    if (!ns) {                                       /* empty: the current music as NEW PROJECT leaves it */
        system_init();
        for (i = 0; i < NTRK; i++) trk[i].engine = trk[i].eng_req;
        project_capture(&q);
        if (!proj_pack(&st, &q)) { fprintf(stderr, "NEW PROJECT: does not fit\n"); return 1; }
        obj_len[obj_ix(0)] = sizeof st;
        memcpy(obj[obj_ix(0)], &st, sizeof st);
    }
    for (s = 0; s < ns; s++)
        for (k = 0; k < 4u; k++) {
            int o = obj_ix(ED_BK_SONG + s * 4u + k);
            if (pmode) build_p(s, k); else build(s, k);
            project_capture(&q);
            if (!proj_pack(&st, &q)) { fprintf(stderr, "%s %s: does not fit\n", stag(s), SEC[k]); return 1; }
            obj_len[o] = sizeof st;
            memcpy(obj[o], &st, sizeof st);
            if (k == 0u && s == 0u) { obj_len[obj_ix(0)] = sizeof st; memcpy(obj[obj_ix(0)], &st, sizeof st); }
            if (s == 0u) { obj_len[obj_ix(2 + k)] = sizeof st; memcpy(obj[obj_ix(2 + k)], &st, sizeof st); }
        }
    memset(&idx, 0, sizeof idx);                     /* the song index: songs 1..4 A B C D, 5..8 empty */
    idx.magic = SONG_MAGIC;
    idx.version = 2;
    for (s = 0; s < NSONG; s++) {
        chain_defaults(&idx.rows[s]);
        if (s < ns) {
            idx.rows[s].count = 4;
            for (k = 0; k < 4u; k++) { idx.rows[s].row[k].slot = (uint8_t)k; idx.rows[s].row[k].bars = 4; }
            SONG_END(&idx.rows[s]) = SONG_FOREVER;
        }
    }
    obj_len[obj_ix(10)] = sizeof idx;
    memcpy(obj[obj_ix(10)], &idx, sizeof idx);

    /* the restore the editor does (web/fm1backup.js restoreBackup: 2.., then 1, then 0) into a fresh flash */
    memset(nor, 0xFF, sizeof nor);
    for (i = 0; i < NOBJ; i++) {
        uint32_t ix = i < NOBJ - 2u ? i + 2u : NOBJ - 1u - i, rc = put_all(obj_id[ix], obj[ix], obj_len[ix]);
        if (rc) { printf("restore of object %u: rc %u FAIL\n", obj_id[ix], rc); fail++; }
    }
    call(ED_BACKUP_LIST, 0, 0);                      /* read back: every song section's length and CRC as written */
    if (rep[1] || rep[2] != NOBJ) { printf("LIST after the restore FAIL\n"); fail++; }
    else
        for (i = 0; i < rep[2]; i++) {
            const uint8_t *o = rep + 3 + i * 11u;
            int x = obj_ix(o[0]);
            if (o[0] >= ED_BK_SONG && (ed_bk_r32(o + 1) != obj_len[x] || (obj_len[x] && ed_bk_r32(o + 6) != st_crc32(obj[x], obj_len[x])))) {
                printf("object %u read back differs FAIL\n", o[0]);
                fail++;
            }
        }

    snprintf(path, sizeof path, "mkdir -p '%s/obj' '%s/wav'", argv[2], argv[2]);
    if (system(path)) return 1;
    for (i = 0; i < NOBJ; i++) {
        snprintf(path, sizeof path, "%s/obj/%u.bin", argv[2], obj_id[i]);
        write_file(path, obj[i], obj_len[i]);
    }
    if (!ns) {                                       /* the current music read back: six sounds, no notes, no name */
        uint32_t notes = 0;
        if (!proj_import(&q, obj[obj_ix(0)], (int)obj_len[obj_ix(0)])) { printf("NEW PROJECT: import FAIL\n"); fail++; }
        printf("empty FM-1: current music '%.12s' BPM %d |", q.name, q.g[G_BPM]);
        for (i = 0; i < NTRK; i++) {
            const engine_t *e = ENGINES[q.t[i].engine % NENGINES];
            for (k = 0; k < NSTEP; k++) notes += q.t[i].step[k].n + q.t[i].step[k].hit;
            printf(" T%u %s %s LEVEL %d |", i + 1u, e->name, e->presets[q.t[i].preset % e->npresets].name, q.t[i].p[P_LEVEL]);
        }
        printf(" notes %u\n", notes);
        if (notes || q.name[0]) { printf("NEW PROJECT not empty FAIL\n"); fail++; }
        for (i = 2; i < NOBJ; i++)
            if (obj_id[i] != 6u && obj_id[i] != 7u && obj_id[i] != 8u && obj_id[i] != 9u && obj_id[i] != 10u && obj_len[i]) {
                printf("object %u not empty FAIL\n", obj_id[i]);
                fail++;
            }
    }
    for (s = 0; s < ns; s++)
        for (k = 0; k < 4u; k++) {
            int o = obj_ix(ED_BK_SONG + s * 4u + k);
            uint32_t starts[NTRK], most[NTRK];
            if (!proj_import(&q, obj[o], (int)obj_len[o])) { printf("%s %s: import FAIL\n", stag(s), SEC[k]); fail++; continue; }
            snprintf(path, sizeof path, "%s/wav/%u_%s_%s.wav", argv[2], s + 1u, stag(s), SEC[k]);
            if (render(&q, path, starts, most)) { printf("%s %s: render FAIL\n", stag(s), SEC[k]); fail++; continue; }
            printf("song %u %-12.12s BPM %3d |", s + 1u, q.name, q.g[G_BPM]);
            for (i = 0; i < NTRK; i++) {
                const engine_t *e = ENGINES[q.t[i].engine % NENGINES];
                printf(" T%u %s %s: %u notes, %u at once |", i + 1u, e->name, e->presets[q.t[i].preset % e->npresets].name,
                       starts[i], most[i]);
            }
            printf("\n");
        }
    printf("%s\n", fail ? "KIT TEST BACKUP FAILED" : pmode ? "preset test backup ok" : "kit test backup ok");
    return fail ? 1 : 0;
}
