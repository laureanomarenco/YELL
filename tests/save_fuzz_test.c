/* SPDX-License-Identifier: GPL-3.0-only
 * (YELL) The save circuit against a model (run by tests/run_tests.sh), on persistence_test.c's simulated NOR flash.
 * Thousands of random runs of what a player does: play something new, STORE a part (SAVE + A4..), its SIDE (SAVE +
 * G4..), PLAY a part, play and stop, another project (SAVE > PROJECT KNOB 1, the music kept or its A loaded), SAVE on
 * the PROJECT page, LOAD on an empty part (NEW EMPTY PART), a power-off (playing or not). After each step what the
 * parts hold (PLAY loads), their side B and the side shown (SAVE's keys, the PROJECT page) must be the model's:
 *   a store of music different from what the part holds: the new one is side A, the one it held side B;
 *   the same music again: nothing changes; a SIDE: A and B change places;
 *   while playing it is RAM's, in flash once stopped (a power-off before: as it was in flash). */
#define SIDE_TEST 1
static void live_return(unsigned m) { (void)m; }            /* (ui_live.c, not here) */
#include "persistence_test.c"

#define FZ_SONGS 3u
typedef struct { int has_a, a, has_b, b, onb; } fz_part_t;
static fz_part_t fz_fl[FZ_SONGS][4];                        /* the model of the flash (the sides) */
static int fz_rhas[4], fz_rv[4], fz_drt[4], fz_swp[4], fz_pnd[4];   /* playing: RAM's part, stored / side changed
                                                                     * since; (0.0.9) on side B with the A waiting */
static uint32_t fz_seed;
static char fz_log[4096];
static int fz_twice, fz_pends;                                        /* stored twice while playing (FZ_SECOND below) */
static uint32_t fz_rand(uint32_t n)
{
    fz_seed = fz_seed * 1664525u + 1013904223u;
    return (fz_seed >> 8) % n;
}
static void fz_say(const char *s)
{
    size_t l = strlen(fz_log);
    if (l + strlen(s) + 2u < sizeof fz_log) { strcat(fz_log, s); strcat(fz_log, " "); }
}
static int fz_music(void) { return trk[0].p[P_LEVEL]; }
static int fz_slot(uint32_t s)
{
    return proj_import(&proj_scratch, &proj_slot[s], sizeof(project_store_t)) ? proj_scratch.t[0].p[P_LEVEL] : -999;
}
static void fz_power_off(void)
{
    uint32_t i;
    song.playing = 0; transport_req = 0; chain.running = 0;
    memset(proj_slot, 0, sizeof proj_slot);
    live.cur = live.req = -1;
    live.dirty = live.swap = live.alt = live.sb = live.pend = 0;
    song_index_load();
    for (i = 0; i < 4u; i++)
        proj_fetch(i);
    song_index_boot();
}
static void fz_begin(void)
{
    uint32_t i, k;
    reset();
    fm6_init();
    for (k = 0; k < NTRK; k++) {
        for (i = 0; i < P_COUNT; i++) trk[k].p[i] = (int16_t)param_fit(param_desc_of(trk[k].eng_req, i), trk[k].p[i]);
        track_defaults_steps(&trk[k]);
    }
    for (i = 0; i < G_COUNT; i++) song.g[i] = (int16_t)clamp(song.g[i], GP[i].min, GP[i].max);
    live.cur = live.req = -1;
    live.dirty = live.swap = live.alt = live.sb = live.pend = 0;
    trk_alt.len = trk_alt.on = trk_alt.has = 0;
    song_cur = 0;
    song_index_load();
    song_index_boot();
    memset(fz_fl, 0, sizeof fz_fl);
}
/* a store into the flash (st_save): the new one side A, what it held side B; the same: nothing */
static void fz_store_model(fz_part_t *p, int v)
{
    if (!p->has_a) { p->has_a = 1; p->a = v; p->has_b = 0; p->onb = 0; }
    else if (v != p->a) { p->b = p->a; p->has_b = 1; p->a = v; p->onb = 0; }
}
static void fz_side_model(fz_part_t *p)
{
    int t;
    if (!p->has_a || !p->has_b) return;
    t = p->a; p->a = p->b; p->b = t; p->onb ^= 1;
}
/* playing: RAM's parts as the flash has them, nothing pending */
static void fz_play(void)
{
    uint32_t s;
    for (s = 0; s < 4u; s++) {
        fz_rhas[s] = fz_fl[song_cur][s].has_a; fz_rv[s] = fz_fl[song_cur][s].a; fz_drt[s] = fz_swp[s] = fz_pnd[s] = 0;
    }
    song.playing = 1;
}
/* stopped: what RAM had into the model's flash, as sec_flush writes it */
static void fz_flush_model(void)
{
    uint32_t s;
    for (s = 0; s < 4u; s++) {
        fz_part_t *p = &fz_fl[song_cur][s];
        if (fz_pnd[s]) {                                /* (0.0.9) on side B (the flash's), the A waiting in RAM */
            int bv = fz_swp[s] ? p->b : p->a;
            if (bv != fz_rv[s]) { p->a = bv; p->b = fz_rv[s]; p->has_b = 1; p->onb = 1; }
        } else if (fz_swp[s] && !fz_drt[s]) fz_side_model(p);
        else if (fz_swp[s]) {                           /* changed, then stored over: the side it was on is side B */
            p->a = fz_rv[s]; p->onb = 0;
        } else if (fz_drt[s]) fz_store_model(p, fz_rv[s]);
        fz_drt[s] = fz_swp[s] = fz_pnd[s] = 0;
    }
}
static void fz_stop(void)
{
    song.playing = 0; transport_req = 0; live.req = -1;
    song_poll();
    fz_flush_model();
}
/* what the device shows against the model: 0 agree */
static int fz_agree(char *why)
{
    uint32_t s;
    for (s = 0; s < 4u; s++) {
        const fz_part_t *p = &fz_fl[song_cur][s];
        uint32_t b = 1u << s;
        int has = song.playing ? fz_rhas[s] : p->has_a, v = song.playing ? fz_rv[s] : p->a;
        if ((int)project_used(s) != has) { sprintf(why, "%c used %d, model %d", 'A' + s, project_used(s), has); return 1; }
        if (has && fz_slot(s) != v) { sprintf(why, "%c holds %d, model %d", 'A' + s, fz_slot(s), v); return 1; }
        if (!song.playing) {                            /* (the flash's sides: read once stopped) */
            int alt = (live.alt & b) != 0u, sb = (live.sb & b) != 0u;
            if (alt != (p->has_a && p->has_b)) { sprintf(why, "%c side B shown %d, model %d", 'A' + s, alt, p->has_a && p->has_b); return 1; }
            if (alt && sb != p->onb) { sprintf(why, "%c on side B shown %d, model %d", 'A' + s, sb, p->onb); return 1; }
            if (p->has_a && p->has_b && p->a == p->b) { sprintf(why, "%c: side A and B the same", 'A' + s); return 1; }
        }
    }
    return 0;
}
static const int FZ_V[] = {10, 20, 30, 40, 50};

static int fz_run(uint32_t seed, uint32_t steps, char *why)
{
    uint32_t i;
    fz_seed = seed;
    fz_log[0] = 0;
    fz_begin();
    for (i = 0; i < steps; i++) {
        uint32_t op = fz_rand(12), s = fz_rand(4);
        fz_part_t *p = &fz_fl[song_cur][s];
        char b[40];
        switch (op) {
        case 0: case 1:                                 /* play something new (or the same again) */
            trk[0].p[P_LEVEL] = (int16_t)FZ_V[fz_rand(5)];
            sprintf(b, "v%d", fz_music()); fz_say(b);
            break;
        case 2: case 3: {                               /* STORE s */
            int v = fz_music();
            sprintf(b, "ST%c(%d)%s", 'A' + s, v, song.playing ? "p" : ""); fz_say(b);
            if (song.playing && fz_drt[s] && v != fz_rv[s]) fz_twice++;
            section_store(s);
            song_poll();
            if (!song.playing) { fz_store_model(p, v); break; }
            if (v != fz_rv[s] || fz_pnd[s]) fz_drt[s] = 1;
            fz_rhas[s] = 1; fz_rv[s] = v; fz_pnd[s] = 0;
            break;
        }
        case 4:                                         /* SIDE s */
            int alt = (live.alt >> s) & 1u;
            sprintf(b, "SD%c%s", 'A' + s, song.playing ? "p" : ""); fz_say(b);
            section_side(s);
            if (!song.playing) { fz_side_model(p); live.req = -1; break; }
            if (fz_drt[s]) {                            /* (0.0.9) stored while playing: to its side B and back */
                if (fz_pnd[s]) fz_pnd[s] = 0;
                else if (alt) {
                    if (!(fz_swp[s] ? p->has_b : p->has_a)) { sprintf(why, "SIDE %c playing: a side B shown, none", 'A' + s); return 1; }
                    fz_pnd[s] = 1; fz_pends++;
                }
                if (((live.pend >> s) & 1u) != (uint32_t)fz_pnd[s]) { sprintf(why, "SIDE %c playing: waiting %d, model %d", 'A' + s, (live.pend >> s) & 1u, fz_pnd[s]); return 1; }
                break;
            }
            if (!p->has_a || !p->has_b) break;          /* (no side B) */
            fz_swp[s] ^= 1;
            fz_rv[s] = fz_swp[s] ? p->b : p->a;
            break;
        case 5:                                         /* PLAY s (stopped: loads it) */
            if (song.playing) break;
            sprintf(b, "PL%c", 'A' + s); fz_say(b);
            (void)section_jump(s);
            if (p->has_a && fz_music() != p->a) { sprintf(why, "PLAY %c: music %d, holds %d", 'A' + s, fz_music(), p->a); return 1; }
            break;
        case 6:                                         /* play / stop */
            if (song.playing) { fz_say("STOP"); fz_stop(); }
            else { fz_say("PLAY"); fz_play(); }
            break;
        case 7: {                                       /* another project: the music kept (SAVE > PROJECT) or its A */
            uint32_t n = fz_rand(FZ_SONGS), load = fz_rand(2);
            if (song.playing || n == song_cur) break;
            sprintf(b, "%s%u", load ? "SONG" : "PROJ", n + 1u); fz_say(b);
            (void)song_switch(n, (int)load);
            break;
        }
        case 8:                                         /* a power-off: what was not in flash yet is gone */
            fz_say(song.playing ? "OFFp" : "OFF");
            fz_power_off();
            break;
        case 9: {                                       /* SAVE on the PROJECT page (stopped) */
            int v = fz_music();
            if (song.playing) break;
            sprintf(b, "SV%c(%d)", 'A' + s, v); fz_say(b);
            (void)project_save_as(s, 0);
            song_poll();
            fz_store_model(p, v);
            break;
        }
        case 10:                                        /* LOAD on an empty part: NEW EMPTY PART */
            if (song.playing || p->has_a) break;
            sprintf(b, "NEW%c", 'A' + s); fz_say(b);
            project_new_part(s);
            break;
        default:                                        /* the main loop runs */
            song_poll();
            break;
        }
        if (fz_agree(why))
            return 1;
    }
    return 0;
}

int main(void)
{
    int bad = 0;
    uint32_t r, fails = 0;
    char why[96];
    for (r = 0; r < 3000u; r++) {
        if (fz_run(r * 2654435761u + 7u, 60u, why)) {
            if (fails++ < 3u)
                printf("  run %u: %s\n    after: %s\n", r, why, fz_log);
        }
    }
    {   /* a power cut after n flash programs of a STORE (stopped) and of SAVE on the PROJECT page: what it held, or
         * the new one; nothing else of the part lost */
        uint32_t n;
        int ok = 1;
        for (n = 0; n < 40u; n++) {
            int k;
            for (k = 0; k < 2; k++) {
                int v;
                fz_begin();
                trk[0].p[P_LEVEL] = 10; section_store(0); song_poll();
                trk[0].p[P_LEVEL] = 20; section_store(0); song_poll();
                trk[0].p[P_LEVEL] = 30;
                fail_after = (int)n;
                if (k) (void)project_save_as(0, 0); else { section_store(0); song_poll(); }
                fail_after = -1;
                fz_power_off();
                v = fz_slot(0);
                ok &= v == 20 || v == 30;
                if (v == 30) {                          /* (written: what it held is its side B) */
                    section_side(0);
                    ok &= fz_slot(0) == 20;
                }
            }
        }
        bad += check("(YELL) a power cut at any point of a STORE or a SAVE: the part as it was, or the new one", ok);
    }
    printf("save fuzz: %u runs of 60 steps, %u disagree with the model; stored twice while playing %d times, to side B with the A waiting %d times\n", 3000u, fails, fz_twice, fz_pends);
    bad += check("(YELL) the save circuit: the parts, their sides and the side shown as the model says", fails == 0u);
    if (bad) printf("save fuzz: %d FAILED\n", bad);
    else printf("save fuzz: all ok\n");
    return bad != 0;
}
