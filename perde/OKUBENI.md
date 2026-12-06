# Perde CS

[CSWeb TV](https://github.com/sostk/cloudstream-webos-native) tabanlı, Türkçe arayüzlü LG webOS uygulaması.
CloudStream eklentilerini (.cs3) doğrudan TV'de çalıştırır. Lisans: GPL-3.0-or-later (asıl projeyle aynı).

Asıl projeden farkları yalnızca bu klasördeki betiklerle uygulanır:

- `turkce.py` + `ceviriler.py`: arayüz yazılarını Türkçeye çevirir.
- `marka.py`: uygulama kimliği `com.turksinema.cs`, adı "Perde CS", simgeler, ilk açılışta TurkSinema deposu.
- `yamalar/*.patch`: kod değişiklikleri (turkce.py ve marka.py'den SONRA `git apply` ile sırayla):
  - `01`: Ana Sayfa varsayılan olarak "Karışık" (10 rastgele kaynaktan rastgele bölümler); eklenti kurunca/kaldırınca
    liste başa atlamaz, odak yandaki eklentiye geçer.
  - `02`: Depo ekranında "Dene ve kur" (kurulmamışları sırayla kurar, test eder, çalışmayanı kaldırır ve hatırlar);
    test ekranında "Çalışmayanları kaldır" ve günlükte "Eklentiyi kaldır".

Asıl proje güncellenince: asıl projenin yeni halini al, `python perde/turkce.py` ve `python perde/marka.py`
çalıştır, sonra `git apply perde/yamalar/*.patch`, "BULUNAMADI" satırları varsa sözlüğü güncelle, gönder. Paketi GitHub Actions'taki CI derler
(`com.turksinema.cs-ipk` dosyası).
