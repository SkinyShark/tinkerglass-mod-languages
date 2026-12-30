/* SPDX-License-Identifier: AGPL-3.0-or-later */
/*
 * languages — the tinkerglass menus in another language.
 *
 * The setting picks a table shipped with the mod (assets/<code>.tsv, lines
 * "English<TAB>translation"); the mod puts it at <run>/ui/language, where every tg_ui
 * program looks texts up (device/lib/ui/draw.c). English removes the file. Done at start
 * and on every change of the setting; a new file is written next to it and renamed over it,
 * so a reader never sees half a table.
 */
#include "tg.h"

#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#ifndef TG_FILE_UI_LANGUAGE   /* platforms before the file was in the contract */
#define TG_FILE_UI_LANGUAGE "ui/language"
#endif

TG_MOD("languages");

#define LANG_PATH_MAX 512

static const tg_host *H;

static const struct { const char *name, *code; } LANGS[] = {
    { "Deutsch", "de" }, { "Français", "fr" }, { "Italiano", "it" }, { "Español", "es" },
    { "Português", "pt" },
};

static int copy(const char *from, const char *to) {
    FILE *in = fopen(from, "rbe");
    if (!in) return -1;
    FILE *out = fopen(to, "wbe");
    if (!out) { fclose(in); return -1; }
    char buf[4096];
    size_t n;
    int rc = 0;
    while ((n = fread(buf, 1, sizeof buf, in)) > 0)
        if (fwrite(buf, 1, n, out) != n) { rc = -1; break; }
    if (ferror(in)) rc = -1;
    fclose(in);
    if (fclose(out) != 0) rc = -1;
    return rc;
}

static void apply(void) {
    char name[32] = "", file[LANG_PATH_MAX], dst[LANG_PATH_MAX], tmp[LANG_PATH_MAX + 8], files[LANG_PATH_MAX];
    if (H->cfg_get(NULL, "language", name, sizeof name) < 0) name[0] = 0;
    snprintf(dst, sizeof dst, "%s/%s", TG_PATH_RUN, TG_FILE_UI_LANGUAGE);
    const char *code = NULL;
    for (size_t i = 0; i < sizeof LANGS / sizeof LANGS[0]; i++)
        if (!strcmp(name, LANGS[i].name)) code = LANGS[i].code;
    if (!code) {
        if (unlink(dst) < 0 && errno != ENOENT) TG_LOG(H, TG_WARN, "could not remove %s: %s", dst, strerror(errno));
        else TG_LOG(H, TG_INFO, "English");
        return;
    }
    if (H->path(TG_PATH_KIND_FILES, NULL, files, sizeof files) < 0) return;
    snprintf(file, sizeof file, "%s/assets/%s.tsv", files, code);
    snprintf(tmp, sizeof tmp, "%s.new", dst);
    if (copy(file, tmp) < 0 || rename(tmp, dst) < 0) {
        TG_LOG(H, TG_ERROR, "could not put %s in place: %s", file, strerror(errno));
        unlink(tmp);
        return;
    }
    TG_LOG(H, TG_INFO, "%s", name);
}

__attribute__((visibility("default"))) int tg_mod_init(const tg_host *host) {
    H = host;
    apply();
    return 0;
}

__attribute__((visibility("default"))) void tg_mod_changed(int what) {
    if (what & TG_CHANGED_CONFIG) apply();
}
