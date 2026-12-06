# SPDX-License-Identifier: GPL-3.0-or-later
"""Perde CS kimliği: uygulama kimliği, adı, simgeleri ve hazır gelen TurkSinema deposu.

Asıl proje güncellendiğinde turkce.py ile birlikte çalıştırılır: `python perde/marka.py`.
Uygulama kimliği farklı olduğu için CSWeb TV ile yan yana kurulur; eklenti motorunun sabit yolu
(/tmp/<kimlik>/rt) da buna göre değişir."""
import os, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
APP_ID = 'com.turksinema.cs'
TITLE = 'Perde CS'

EDITS = [
    ('apps/csweb-tv/CMakeLists.txt', 'set(CSWEB_APP_ID org.csweb.tv)\nset(CSWEB_TITLE "CSWeb TV")',
     'set(CSWEB_APP_ID %s)\nset(CSWEB_TITLE "%s")' % (APP_ID, TITLE)),
    ('apps/csweb-tv/src/main.cpp', '#define CSWEB_FALLBACK_APP_ID "org.csweb.tv"\n', '#define CSWEB_FALLBACK_APP_ID "%s"\n' % APP_ID),
    ('apps/csweb-tv/src/main.cpp', '#define CSWEB_WINDOW_TITLE "CSWeb TV"\n', '#define CSWEB_WINDOW_TITLE "%s"\n' % TITLE),
    ('apps/csweb-tv/src/app/application.cpp', '#define CSWEB_TMP_FALLBACK "/tmp/org.csweb.tv"\n', '#define CSWEB_TMP_FALLBACK "/tmp/%s"\n' % APP_ID),
    ('tools/build-runtime.sh', 'aarch64) STABLE=/tmp/org.csweb.tv/rt ;;', 'aarch64) STABLE=/tmp/%s/rt ;;' % APP_ID),
    ('.github/workflows/ci.yml', 'name: org.csweb.tv-ipk\n          path: ${{ env.KIT }}/build/webos-release/dist/org.csweb.tv_*_arm.ipk',
     'name: %s-ipk\n          path: ${{ env.KIT }}/build/webos-release/dist/%s_*_arm.ipk' % (APP_ID, APP_ID)),
    # İlk açılışta depo yoksa TurkSinema deposunu bir kez ekle (kullanıcı sonra kaldırabilir, geri gelmez).
    ('apps/csweb-tv/src/app/application.cpp',
     '    if (choosing_profile_) return;\n    if (!pending_repo_.empty() && plugins_->started()) {',
     '    if (choosing_profile_) return;\n'
     '    if (plugins_->started() && !settings_->get_bool("perde_turksinema_eklendi", false)) {\n'
     '        settings_->set("perde_turksinema_eklendi", true);\n'
     '        if (plugins_->repositories().empty() && pending_repo_.empty())\n'
     '            pending_repo_ = "https://raw.githubusercontent.com/Wiojelt/TurkSinema/main/repo.json";\n'
     '    }\n'
     '    if (!pending_repo_.empty() && plugins_->started()) {'),
]


def main():
    bad = 0
    for rel, old, new in EDITS:
        p = os.path.join(ROOT, *rel.split('/'))
        s = open(p, encoding='utf-8').read()
        if old in s:
            open(p, 'w', encoding='utf-8', newline='\n').write(s.replace(old, new))
        elif new not in s:
            print('BULUNAMADI:', rel, old[:60]); bad += 1
    icons()
    print('marka tamam' if not bad else 'eksik var')
    return 1 if bad else 0


def icons():
    from PIL import Image
    src = Image.open(os.path.join(ROOT, 'perde', 'perde-ikon-512.png')).convert('RGBA')
    pk = os.path.join(ROOT, 'apps', 'csweb-tv', 'packaging', 'icons')
    src.resize((80, 80), Image.LANCZOS).save(os.path.join(pk, 'icon.png'))
    src.resize((130, 130), Image.LANCZOS).save(os.path.join(pk, 'largeIcon.png'))
    logo = Image.new('RGBA', (512, 243), (0, 0, 0, 0))
    logo.alpha_composite(src.resize((231, 231), Image.LANCZOS), (140, 6))
    logo.save(os.path.join(ROOT, 'apps', 'csweb-tv', 'assets', 'brand', 'logo.png'))


if __name__ == '__main__':
    sys.exit(main())
