/* SPDX-License-Identifier: GPL-3.0-only
 * (YELL 0.0.10) The emulator's stems (web/emu/stems.js) from a backup: its settings object (id 1) into the device, only
 * what changes a render (TRACKS 4 / 6, LOAD); before, the device's defaults (TRACKS 4: a six-track song gave four stems).
 * web/emu/felucca_web.c built natively, as web/emu/native_check.c. */
#include "../web/emu/felucca_web.c"

static int fails;
static void check(const char *what, int ok) { printf("emu settings: %-90s %s\n", what, ok ? "ok" : "FAIL"); fails += !ok; }
static uint32_t put_settings(int six, int load)
{
    persist_t p;
    memset(&p, 0, sizeof p);
    p.magic = PERSIST_MAGIC;
    p.favorites.factory[15][28] = (uint8_t)(six ? PREF_SIX >> 8 : 0u);
    p.favorites.factory[15][26] = (uint8_t)load;
    memcpy(web_bk_buf(), &p, sizeof p);
    return web_bk_put(1u, (uint32_t)sizeof p);
}
int main(void)
{
    web_nor_erase();
    web_boot();
    check("a fresh device: TRACKS 4 (the default)", web_trk_live() == 4u);
    check("a backup's settings with TRACKS 6: six tracks render", put_settings(1, 0) == 0u && web_trk_live() == 6u);
    check("  .. and with TRACKS 4: four", put_settings(0, 0) == 0u && web_trk_live() == 4u);
    check("  .. its LOAD too (ECO)", put_settings(1, LOAD_ECO) == 0u && ui_load == LOAD_ECO && sys_load == LOAD_ECO);
    put_settings(1, 0);
    web_render(128);                                    /* (a frame of the UI: rp_apply keeps them) */
    check("  .. kept as the device runs", web_trk_live() == 6u);
    memset(web_bk_buf(), 0x55, 64);
    check("settings that are not settings: ignored (the defaults), the restore goes on", web_bk_put(1u, 64u) == 0u);
    web_tracks(0);
    check("web_tracks (a backup without settings): 4 / 6", web_trk_live() == 4u && (web_tracks(1), web_trk_live() == 6u));
    printf(fails ? "emu settings: %d FAILED\n" : "emu settings: all ok\n", fails);
    return fails != 0;
}
