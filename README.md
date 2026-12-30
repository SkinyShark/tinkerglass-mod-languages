# Languages — a tinkerglass mod

The tinkerglass menus on the DJI Goggles 3 in **Deutsch, Français, Italiano, Español or
Português (Brasil)**.

Pick the language on the goggles: More → tinkerglass → Mods → Languages. The console, every mod's
page and settings, the analog channel list and its quick bar change at once. Only what is shown
changes: settings are stored as before, and a text a table does not know stays English. DJI's own
menus keep the goggles' language.

## How it works

The mod's setting picks a table from `assets/<code>.tsv` (UTF-8 lines `English<TAB>translation`)
and puts it at `run/ui/language`, where every `tg_ui` program of the platform looks its texts up.
English removes the file. It needs a tinkerglass platform that reads that file
(tinkerglass-org/tinkerglass, "ui: draw texts in the language a mod puts in run/ui/language").

## Improving a translation

Edit the line in `assets/<code>.tsv` (the English text, a tab, the translation) and open a pull
request. A missing text can be added the same way; the English must match what the goggles show
exactly.

## Build

With a tinkerglass checkout next to this one:

```sh
./tg dev pack --dir=../tinkerglass-mod-languages
```

License: AGPL-3.0-or-later (see LICENSE).
