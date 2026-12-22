/* SPDX-License-Identifier: GPL-3.0-only
 * (YELL 0.0.1) Host test of YELL's four drum kits (drumx_voice.c DX_KITS 0..3: SYNTH POP, ELECTROPUNK, POST PUNK, EBM
 * FACTORY), each loaded as browsing loads it (apply_preset_to, dx_kit_load) and each lane struck alone on its GM key:
 * every key sounds as its name says (ELECTROPUNK's and EBM's snare and clap were a ~9 kHz hiss, EBM's kick a ~300 Hz
 * boom, its tom a clang):
 *   KICK   its spectrum's centre (its attack in) under 130 Hz (EBM: under 90 Hz, 1.5 .. 5 kHz 30 dB down; was ~570 Hz, 12)
 *   SNARE  centre 1.5 .. 5 kHz and a body (120 .. 400 Hz no more than 22 dB down)
 *   CLAP   centre 0.8 .. 5 kHz
 *   HATS   centre over 7 kHz, 1.5 .. 5 kHz (a distorted guitar's fizz, a voice's presence) 10 dB down or more
 *   TOM    centre under 700 Hz
 *   BELL   an air hit (as NOISE WIND): noise only, 1.5 .. 5 kHz 5 dB down or more, ringing 250 ms or more
 * (YELL 0.0.5) INDUSTRIAL (DX_KITS 8) too: KICK, SNARE, CLAP, TOM as above (its snare and clap were hisses, its kick a clang);
 * and the start kit (DX_KIT_INIT, its LAYERs and SENDs) is POST PUNK's, as the factory list has it.
 *   cc -O1 -w -Ibuild/gen -Ifirmware/src -Itests -o build/host/kit_test tests/kit_test.c -lm */
#define UI_TEST_NO_MAIN 1
#include "ui_test.c"
#include <math.h>
static int bad;
static void kcheck(const char *w, int ok) { printf("kit: %-100s %s\n", w, ok ? "ok" : "FAIL"); bad += !ok; }
#define KN 16384u                                       /* ~370 ms analysed */
static double re[KN], im[KN];
static int32_t hit[44100];
static void fft(void)                                   /* in place, radix 2 */
{
    uint32_t i, j = 0, len, k;
    for (i = 1; i < KN; i++) {
        uint32_t b = KN >> 1;
        for (; j & b; b >>= 1) j ^= b;
        j ^= b;
        if (i < j) { double t = re[i]; re[i] = re[j]; re[j] = t; t = im[i]; im[i] = im[j]; im[j] = t; }
    }
    for (len = 2; len <= KN; len <<= 1) {
        double a = -2 * 3.14159265358979 / len;
        for (i = 0; i < KN; i += len)
            for (k = 0; k < len / 2; k++) {
                double c = cos(a * k), s = sin(a * k), xr = re[i + k + len / 2], xi = im[i + k + len / 2];
                double tr = xr * c - xi * s, ti = xr * s + xi * c;
                re[i + k + len / 2] = re[i + k] - tr; im[i + k + len / 2] = im[i + k] - ti;
                re[i + k] += tr; im[i + k] += ti;
            }
    }
}
typedef struct { double cen, body, mid, t30; } feat_t;
static feat_t strike(uint32_t kit, uint32_t note)       /* the lane alone, its features */
{
    static const uint32_t B = 44100u / CTL;
    int32_t o[2 * CTL];
    uint32_t b, i, pk = 0;
    double tot = 0, sc = 0, body = 0, mid = 0, e = 0, emax = 0;
    feat_t f;
    ui_power_on();
    song.master_q12 = 4096;
    for (i = 0; i < NTRK; i++) { trk[i].p[P_MUTE] = 1; trk[i].p[P_REV] = trk[i].p[P_DLY] = trk[i].p[P_CHOR] = trk[i].p[P_DIST] = 0; }
    set_engine_of(&trk[0], ENGI_DRUM);
    apply_preset_to(&trk[0], kit);
    dx_kit_load(kit);
    trk[0].engine = trk[0].eng_req;
    trk[0].p[P_MUTE] = 0;
    memset(dx_snd, 0, sizeof dx_snd);
    for (b = 0; b < 8u; b++) mix_block(o, CTL);
    trk_note_on(&trk[0], note, 110);
    for (b = 0; b < B; b++) {
        if (b == 4u) trk_note_off(&trk[0], note);
        mix_block(o, CTL);
        for (i = 0; i < CTL; i++) hit[b * CTL + i] = (o[2 * i] + o[2 * i + 1]) / 2;
    }
    for (i = 0; i < KN; i++) {                          /* (the attack whole: flat, then half a Hann to the end) */
        re[i] = hit[i] * (i < KN / 2u ? 1.0 : 0.5 + 0.5 * cos(3.14159265358979 * (i - KN / 2u) / (KN / 2u)));
        im[i] = 0;
    }
    fft();
    for (i = 1; i < KN / 2; i++) {
        double p = re[i] * re[i] + im[i] * im[i], hz = i * 44100.0 / KN;
        tot += p; sc += p * hz;
        if (hz >= 120 && hz < 400) body += p;
        if (hz >= 1500 && hz < 5000) mid += p;
    }
    f.cen = sc / (tot + 1e-9);
    f.body = 10 * log10(body / (tot + 1e-9) + 1e-12);
    f.mid = 10 * log10(mid / (tot + 1e-9) + 1e-12);
    for (i = 0; i < 44100u; i += 220u) {                  /* 5 ms windows: when it is 30 dB under its loudest */
        uint32_t j;
        for (e = 0, j = i; j < i + 220u && j < 44100u; j++) e += (double)hit[j] * hit[j];
        if (e > emax) emax = e, pk = i;
        else if (e < emax * 1e-3 && i > pk) break;
    }
    f.t30 = (i - pk) * 1000.0 / 44100;
    return f;
}
int main(void)
{
    static const char *const KN_[4] = {"SYNTH POP", "ELECTROPUNK", "POST PUNK", "EBM FACTORY"};
    uint32_t k;
    char w[160];
    for (k = 0; k < 4u; k++) {
        feat_t kick = strike(k, 36), sn = strike(k, 38), cl = strike(k, 39), hc = strike(k, 42), ho = strike(k, 46),
               tom = strike(k, 45), bell = strike(k, 49);
        const dx_lane_t *L = DX_KITS[k].lane;
        printf("kit: %-12s KICK %4.0f Hz (mid %.0f dB) SNARE %4.0f Hz (body %.0f) CLAP %4.0f HATS %4.0f %4.0f Hz (mid %.0f %.0f) TOM %3.0f"
               " BELL %4.0f Hz (mid %.0f, %.0f ms)\n", KN_[k], kick.cen, kick.mid, sn.cen, sn.body, cl.cen, hc.cen, ho.cen, hc.mid, ho.mid,
               tom.cen, bell.cen, bell.mid, bell.t30);
        snprintf(w, sizeof w, "%s: KICK low, SNARE a snare with a body, CLAP hands, TOM a tom", KN_[k]);
        kcheck(w, kick.cen < 130 && sn.cen > 1500 && sn.cen < 5000 && sn.body > -22 && cl.cen > 800 && cl.cen < 5000 && tom.cen < 700);
        snprintf(w, sizeof w, "%s: the hats up high, out of a guitar's fizz (1.5 .. 5 kHz 10 dB down)", KN_[k]);
        kcheck(w, hc.cen > 7000 && ho.cen > 7000 && hc.mid < -10 && ho.mid < -10);
        snprintf(w, sizeof w, "%s: BELL an air hit (noise only, 1.5 .. 5 kHz 5 dB down, 250 ms or more)", KN_[k]);
        kcheck(w, L[DV_BELL].a[DXP_NOISE] == 127 && L[DV_BELL].b[DXP_NOISE] == 127 && bell.mid < -5 && bell.t30 >= 250);
        if (k == 3u)
            kcheck("EBM FACTORY: the kick lower and darker (under 90 Hz, 1.5 .. 5 kHz 30 dB down)", kick.cen < 90 && kick.mid < -30);
    }
    {   /* (YELL 0.0.5) INDUSTRIAL (DX_KITS 8, JIANT's): its snare and clap were a ~8.8 / ~7.7 kHz hiss, its kick a ~700 Hz clang */
        feat_t kick = strike(8, 36), sn = strike(8, 38), cl = strike(8, 39), tom = strike(8, 45);
        printf("kit: %-12s KICK %4.0f Hz SNARE %4.0f Hz (body %.0f) CLAP %4.0f TOM %3.0f\n", "INDUSTRIAL", kick.cen, sn.cen, sn.body, cl.cen, tom.cen);
        kcheck("INDUSTRIAL (YELL 0.0.5): KICK low, SNARE a snare with a body, CLAP hands, TOM a tom",
               !strcmp(DRUM_PRESETS[8].name, "INDUSTRIAL") && kick.cen < 130 && sn.cen > 1500 && sn.cen < 5000 && sn.body > -22 &&
               cl.cen > 800 && cl.cen < 5000 && tom.cen < 700);
    }
    kcheck("the start kit (DX_KIT_INIT, its LAYERs, its SENDs) is POST PUNK's (DX_KITS 2)",
           !memcmp(DX_KIT_DEF, DX_KITS[2].lane, sizeof DX_KIT_DEF) && !memcmp(DX_LAY_DEF, DX_KITS[2].lay, sizeof DX_LAY_DEF) &&
           DX_SND_DEF[1] == DX_KITS[2].snd[1] && DX_SND_DEF[7] == DX_KITS[2].snd[7]);
    printf(bad ? "kit: %d FAILED\n" : "kit: all ok\n", bad);
    return bad != 0;
}
