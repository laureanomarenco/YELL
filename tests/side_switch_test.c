/* SPDX-License-Identifier: GPL-3.0-only
 * (YELL 0.0.3) Host test of the SIDE SWITCHES (song_main.c side_switch_poll, track_switch, section_switch; seq.c ts_sw,
 * ts_ask; song_play.c live.sw_bar; run by tests/run_tests.sh), the music playing block by block, song_poll after each
 * one as the main loop does:
 * 1. a track (EDIT + B3): on, it plays take A, B, A, B (from PLAY), each from its step 1 (the new take's steps already there when
 *    step 1 begins), each with its own LEN (16 and 8: no LEN SYNC wait); off, it stays.
 * 2. .. with the other take empty: one pass sounds, the next is silent.
 * 3. a section (SAVE + F#4..C#5): on, a 1-bar section plays side B, A, B .. one bar each; a 2-bar one changes every 2.
 * 4. without a side B: refused, not on.
 * 5. both, a section's and one of its tracks': the track's change does not call off the section's. */
#define SIDE_SWITCH_TEST 1
#include "side_test.c"

static void play_blocks(uint32_t n) { int32_t o[2 * CTL]; while (n--) { mix_block(o, CTL); song_poll(); } }
static void fill(track_t *t, uint32_t len, uint32_t note)
{
    uint32_t i;
    for (i = 0; i < NSTEP; i++) { memset(&t->step[i], 0, sizeof t->step[i]); t->step[i].time = ST_REST; }
    for (i = 0; i < len; i++) note_at(t, i, note);
    t->p[P_SLEN] = (int16_t)len;
    t->p[P_SDIV] = 2;
}
/* the note of step 1 and the LEN each time t's step 1 begins, n times */
static void passes(const track_t *t, uint32_t n, uint8_t *note, uint8_t *len)
{
    uint32_t k = 0, b, was = t->seq_idx;
    for (b = 0; b < 400000u && k < n; b++) {
        play_blocks(1);
        if (t->seq_idx == 0u && was != 0u) {
            note[k] = t->step[0].n ? t->step[0].note[0] : 0u;
            len[k++] = (uint8_t)t->p[P_SLEN];
        }
        was = t->seq_idx;
    }
}
static int track_switch_tests(void)
{
    int bad = 0, ok;
    uint32_t i;
    uint8_t note[6], len[6];
    track_t *t = &trk[1];
    begin();
    for (i = 0; i < NTRK; i++)
        fill(&trk[i], 0, 0), trk[i].p[P_SLEN] = 16;
    fill(&trk[0], 16, 36);                              /* (another track playing: LEN SYNC would follow it) */
    song.sel = 1;
    fill(t, 8, 50);                                     /* one take: 8 steps of 50 */
    track_side();                                       /* (the other, empty) */
    fill(t, 16, 40);                                    /* the other: 16 steps of 40 */
    track_side();
    track_side();                                       /* (on the 40 one) */
    ok = t->step[0].note[0] == 40 && t->p[P_SLEN] == 16 && track_side_full();   /* (40 on, 50 the other) */
    track_switch();
    ok &= str_eq(ui.msg, "T2: SWITCH A/B ON") && ((ts_sw >> 1) & 1u);
    seq_start();
    memset(note, 0, sizeof note);
    passes(t, 6, note, len);
    ok &= note[0] == 40 && len[0] == 16 && note[1] == 50 && len[1] == 8 && note[2] == 40 && note[3] == 50 &&
          note[4] == 40 && note[5] == 50 && !(len_wait & 2u) && trk[0].seq_pos < 0x7FFFFFFFu;
    bad += check("SWITCH A/B of a track: on, A B A B .., each from its step 1 with its own LEN, no LEN SYNC wait", ok);
    printf("  (step 1 notes %u %u %u %u %u %u, LEN %u %u)\n", note[0], note[1], note[2], note[3], note[4], note[5], len[0], len[1]);
    track_switch();
    ok = str_eq(ui.msg, "T2: SWITCH A/B OFF") && !((ts_sw >> 1) & 1u);
    i = t->step[0].note[0];
    passes(t, 3, note, len);
    ok &= note[0] == i && note[1] == i && note[2] == i;
    bad += check("  off: it stays on the take it is on", ok);
    seq_stop();
    /* the other take empty: a pass with notes, a silent one */
    begin();
    for (i = 0; i < NTRK; i++)
        fill(&trk[i], 0, 0), trk[i].p[P_SLEN] = 16;
    song.sel = 2;
    fill(&trk[2], 16, 60);
    track_switch();
    ok = str_eq(ui.msg2, "OTHER SIDE EMPTY");
    seq_start();
    passes(&trk[2], 4, note, len);
    ok &= note[0] == 60 && note[1] == 0 && note[2] == 60 && note[3] == 0;
    bad += check("  the other take empty: one pass sounds, the next is silent", ok);
    track_switch();
    seq_stop();
    return bad;
}
/* the LEVEL marks each side (side_test.c tempo / now); the value each bar line, n bars */
static void bars(uint32_t n, int *v)
{
    uint32_t k = 0, b, bar = chain_bar(), was = chain.bar_pos;
    for (b = 0; b < 400000u && k < n; b++) {
        play_blocks(1);
        if (chain.bar_pos < was)
            v[k++] = now();
        was = chain.bar_pos;
    }
    (void)bar;
}
static int section_switch_tests(void)
{
    int bad = 0, ok, v[6];
    uint32_t i;
    begin();
    for (i = 0; i < NTRK; i++)
        fill(&trk[i], 0, 0), trk[i].p[P_SLEN] = 16;
    fill(&trk[0], 16, 36);
    tempo(10); section_store(0); song_poll();
    section_switch(0);
    ok = str_eq(ui.msg, "NO SIDE B YET") && !live.sw;
    section_switch(1);
    ok &= str_eq(ui.msg, "EMPTY SLOT") && !live.sw;
    bad += check("SWITCH A/B of a section: none without a side B, nor on an empty one", ok);
    tempo(20); section_store(0); song_poll();          /* side A 20, side B 10 */
    section_switch(0);
    ok = str_eq(ui.msg, "A: SWITCH A/B ON") && live.sw == 1u;
    ok &= !section_jump(0) && now() == 20;
    seq_start();
    bars(6, v);
    ok &= v[0] == 10 && v[1] == 20 && v[2] == 10 && v[3] == 20 && v[4] == 10 && v[5] == 20 && live.cur == 0;
    printf("  (each bar: %d %d %d %d %d %d)\n", v[0], v[1], v[2], v[3], v[4], v[5]);
    bad += check("  on, 1 bar: side B, A, B .. one bar each", ok);
    section_switch(0);
    ok = str_eq(ui.msg, "A: SWITCH A/B OFF") && !live.sw;
    bars(1, v);
    i = (uint32_t)now();
    bars(3, v);
    ok &= v[0] == (int)i && v[1] == (int)i && v[2] == (int)i;
    bad += check("  off: it stays on its side", ok);
    song.sel = 0;                                       /* both: T1's take changes in the bar's last step, after */
    track_switch();                                     /* the section asked for its other side: not called off */
    section_switch(0);
    bars(1, v);
    i = (uint32_t)now();
    bars(4, v);
    ok = v[0] != (int)i && v[1] == (int)i && v[2] != (int)i && v[3] == (int)i && live.sw == 1u && (ts_sw & 1u);
    printf("  (each bar: %u, then %d %d %d %d)\n", i, v[0], v[1], v[2], v[3]);
    bad += check("  a track's SWITCH on too: the section still changes every bar", ok);
    track_switch();
    section_switch(0);
    seq_stop();
    song_poll();
    /* 2 bars */
    trk[0].p[P_SLEN] = 32;
    for (i = 16; i < 32u; i++) note_at(&trk[0], i, 36);
    tempo(30); section_store(1); song_poll();
    tempo(40); section_store(1); song_poll();
    section_switch(1);
    ok = !section_jump(1) && now() == 40;
    seq_start();
    bars(6, v);
    ok &= v[0] == 40 && v[1] == 30 && v[2] == 30 && v[3] == 40 && v[4] == 40 && v[5] == 30;
    printf("  (each bar: %d %d %d %d %d %d)\n", v[0], v[1], v[2], v[3], v[4], v[5]);
    bad += check("  a 2-bar section: it changes every 2 bars", ok);
    seq_stop();
    song_poll();
    return bad;
}

int main(void)
{
    int bad = track_switch_tests() + section_switch_tests();
    printf(bad ? "side switch: %d FAILED\n" : "side switch: all ok\n", bad);
    return bad != 0;
}
