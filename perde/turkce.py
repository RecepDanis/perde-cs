# SPDX-License-Identifier: GPL-3.0-or-later
"""Perde CS: arayüz yazılarını Türkçeye çevirir.

Asıl proje (sostk/cloudstream-webos-native) güncellendiğinde: yeni sürümü al, sonra
`python perde/turkce.py` çalıştır. Betik yalnızca tırnak içindeki yazıların TAMAMI eşleşirse
değiştirir; bulunamayan yazıları listeler (asıl projede değişmiş demektir, sözlüğü güncelle).
Program içinde anahtar olarak kullanılan yazılara (ayar adları, olay adları, "Cancelled") dokunulmaz."""
import os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, 'apps', 'csweb-tv', 'src')

from ceviriler import T, R  # noqa: E402  (perde/ceviriler.py)


def literal(s):
    return '"' + s.replace('\\', '\\\\').replace('"', '\\"').replace('\n', '\\n') + '"'


def main():
    missing, changed = [], 0
    for rel, pairs in T.items():
        p = os.path.join(SRC, *rel.split('/'))
        s = open(p, encoding='utf-8').read()
        for old, new in pairs:
            a, b = literal(old), literal(new)
            if a in s:
                s = s.replace(a, b)
                changed += 1
            elif b not in s:
                missing.append((rel, old))
        open(p, 'w', encoding='utf-8', newline='\n').write(s)
    for rel, old, new in R:
        p = os.path.join(SRC, *rel.split('/'))
        s = open(p, encoding='utf-8').read()
        if old in s:
            open(p, 'w', encoding='utf-8', newline='\n').write(s.replace(old, new)); changed += 1
        elif new not in s:
            missing.append((rel, old))
    print('çevrilen yazı:', changed)
    for rel, old in missing:
        print('BULUNAMADI:', rel, repr(old))
    return 1 if missing else 0


if __name__ == '__main__':

    sys.exit(main())
