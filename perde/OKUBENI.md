# Perde CS

[CSWeb TV](https://github.com/sostk/cloudstream-webos-native) tabanlı, Türkçe arayüzlü LG webOS uygulaması.
CloudStream eklentilerini (.cs3) doğrudan TV'de çalıştırır. Lisans: GPL-3.0-or-later (asıl projeyle aynı).

Asıl projeden farkları yalnızca bu klasördeki betiklerle uygulanır:

- `turkce.py` + `ceviriler.py`: arayüz yazılarını Türkçeye çevirir.
- `marka.py`: uygulama kimliği `com.turksinema.cs`, adı "Perde CS", simgeler, ilk açılışta TurkSinema deposu.

Asıl proje güncellenince: asıl projenin yeni halini al, `python perde/turkce.py` ve `python perde/marka.py`
çalıştır, "BULUNAMADI" satırları varsa sözlüğü güncelle, gönder. Paketi GitHub Actions'taki CI derler
(`com.turksinema.cs-ipk` dosyası).
