# SPDX-License-Identifier: GPL-3.0-or-later
# Perde CS çevirileri: dosya -> [(İngilizce, Türkçe)]. Yalnızca tırnak içindeki yazının tamamı eşleşir.
T = {}

T['ui/screens/settings_screen.cpp'] = [
    ('Free proxy · ', 'Ücretsiz proxy · '), ('My proxy · ', 'Kendi proxy\'m · '), ('Direct', 'Doğrudan'),
    ('Settings', 'Ayarlar'), ('Extensions', 'Eklentiler'), ('Repositories and plugins', 'Depolar ve eklentiler'),
    ('Profiles', 'Profiller'), ('Choose a profile at start', 'Açılışta profil seç'),
    ('With more than one profile; a profile with a PIN always asks', 'Birden çok profil varsa; PIN\'li profil her zaman sorar'),
    ('Providers', 'Kaynaklar'), ('Provider languages', 'Kaynak dilleri'), ('Preferred media', 'Tercih edilen içerik'),
    ('Which sources Home and Search use', 'Ana Sayfa ve Ara\'nın kullandığı kaynaklar'), ('Test extensions', 'Eklentileri test et'),
    ('Network', 'Ağ'), ('Useful for bypassing ISP blocks. Applies to plugins\' requests',
                        'İnternet sağlayıcısı engellerini aşmaya yarar. Eklentilerin isteklerine uygulanır'),
    ('Proxies', 'Proxy\'ler'),
    ('Per provider: send its videos through a free proxy in a chosen country, or your own ',
     'Kaynak başına: videolarını seçilen ülkedeki ücretsiz bir proxy\'den ya da kendi '),
    ('proxy server. Free proxies are slow and change often, and their operators can see ',
     'proxy sunucundan geçir. Ücretsiz proxy\'ler yavaştır, sık değişir ve işletenleri '),
    ('which sites you reach', 'hangi sitelere girdiğini görebilir'),
    ('Player', 'Oynatıcı'), ('Preferred quality', 'Tercih edilen kalite'),
    ('Highest resolution picked from adaptive streams', 'Uyarlanabilir yayınlarda seçilecek en yüksek çözünürlük'),
    ('Prefer Dolby Vision', 'Dolby Vision\'ı tercih et'),
    ('Prioritize Dolby Vision streams (supported by this TV)', 'Dolby Vision yayınlarını öne al (bu TV destekliyor)'),
    ('Prioritize Dolby Vision streams (not supported by this TV display)', 'Dolby Vision yayınlarını öne al (bu TV ekranı desteklemiyor)'),
    ('Prioritize Dolby Vision streams when available', 'Varsa Dolby Vision yayınlarını öne al'),
    ('Prefer Dolby Atmos', 'Dolby Atmos\'u tercih et'),
    ('Enable immersive audio pass-through (supported by this TV)', 'Sürükleyici sesi doğrudan aktar (bu TV destekliyor)'),
    ('Enable immersive audio pass-through (not supported by this TV)', 'Sürükleyici sesi doğrudan aktar (bu TV desteklemiyor)'),
    ('Enable immersive audio pass-through when available', 'Varsa sürükleyici sesi doğrudan aktar'),
    ('Autoplay next episode', 'Sonraki bölümü otomatik oynat'),
    ('Seek time with controls shown', 'Kontroller açıkken atlama süresi'),
    ('Seek time with controls hidden', 'Kontroller kapalıyken atlama süresi'),
    ('Subtitles', 'Altyazılar'), ('Auto-select language', 'Otomatik seçilecek dil'),
    ('Subtitles in this language turn on when a video has them', 'Videoda bu dilde altyazı varsa kendiliğinden açılır'),
    ('Text size', 'Yazı boyutu'), ('Dark box behind the text', 'Yazının arkasında koyu kutu'),
    ('Layout', 'Görünüm'), ('Show cast in details', 'Detayda oyuncuları göster'),
    ('Search', 'Arama'), ('Clear search history', 'Arama geçmişini temizle'), ('Search history cleared.', 'Arama geçmişi temizlendi.'),
    ('Search suggestions while typing', 'Yazarken arama önerileri'),
    ('Clear watch history', 'İzleme geçmişini temizle'), ('Continue Watching', 'İzlemeye Devam Et'),
    ('About', 'Hakkında'), ('CSWeb TV ', 'Perde CS '),
    (' · runs CloudStream plugins on this TV', ' · CloudStream eklentilerini bu TV\'de çalıştırır (CSWeb TV tabanlı)'),
    ('All languages', 'Tüm diller'), ('All but NSFW', 'Yetişkin dışında hepsi'), ('Any', 'Hepsi'), ('Off', 'Kapalı'),
    (' providers', ' kaynak'), (' profiles', ' profil'), ('Home source: ', 'Ana Sayfa kaynağı: '), ('none chosen', 'seçilmedi'),
    (' (change it on Home)', ' (Ana Sayfa\'dan değiştir)'), ('stopped', 'durdu'), ('starting', 'başlıyor'), ('running', 'çalışıyor'),
    ('failed: ', 'başarısız: '), ('Plugin runtime: ', 'Eklenti motoru: '), (' providers loaded', ' kaynak yüklü'),
    ('Choose a provider to change how its videos are fetched.', 'Videolarının nasıl alınacağını değiştirmek için bir kaynak seç.'),
    ('No providers are loaded.', 'Yüklü kaynak yok.'), ('Done', 'Tamam'), ('Now: ', 'Şu an: '), ('Free proxy', 'Ücretsiz proxy'),
    (': proxy country', ': proxy ülkesi'), ('My proxy', 'Kendi proxy\'m'), ('Cancel', 'Vazgeç'), (': my proxy', ': kendi proxy\'m'),
    ('The proxy\'s address with its port, like socks5://1.2.3.4:1080 or ',
     'Proxy adresi ve portu, örneğin socks5://1.2.3.4:1080 ya da '),
    ('1.2.3.4:8080 (HTTP). Login only if it needs one.', '1.2.3.4:8080 (HTTP). Kullanıcı adı yalnızca gerekiyorsa.'),
    ('socks5://host:port or host:port', 'socks5://adres:port ya da adres:port'),
    ('Username (optional)', 'Kullanıcı adı (isteğe bağlı)'), ('Password (optional)', 'Parola (isteğe bağlı)'),
    ('Saved: ', 'Kaydedildi: '), (' uses ', ' şunu kullanıyor: '), ('Save', 'Kaydet'),
]

T['ui/screens/player_screen.cpp'] = [
    ('Track ', 'Parça '), ('Back', 'Geri'), ('Play or pause', 'Oynat ya da duraklat'), ('Forward', 'İleri'),
    ('Sources', 'Kaynaklar'), ('Subtitles', 'Altyazı'), ('Audio', 'Ses'), ('Next episode', 'Sonraki bölüm'),
    ('Episodes', 'Bölümler'), ('Loading links…', 'Bağlantılar yükleniyor…'), ('Skip loading', 'Beklemeden başlat'),
    ('Loading links… ', 'Bağlantılar yükleniyor… '), (' found', ' bulundu'), ('Skip loading (', 'Beklemeden başlat ('),
    ('No links found', 'Bağlantı bulunamadı'), ('No playable links found', 'Oynatılabilir bağlantı bulunamadı'),
    ('Starting the torrent…', 'Torrent başlatılıyor…'), ('Torrents cannot be played here.', 'Torrent burada oynatılamıyor.'),
    ('Starting the torrent… ', 'Torrent başlatılıyor… '), ('This torrent failed: ', 'Bu torrent açılamadı: '),
    ('Finding a proxy…', 'Proxy aranıyor…'), ('No working proxy: ', 'Çalışan proxy yok: '),
    ('Proxy failed; trying another (', 'Proxy çalışmadı; başkası deneniyor ('), ('playback error', 'oynatma hatası'),
    ('This link failed through your proxy: ', 'Bu bağlantı proxy\'nden açılamadı: '), ('This link failed: ', 'Bu bağlantı açılamadı: '),
    ('No more links to try', 'Denenecek başka bağlantı kalmadı'),
    ('The TV\'s video decoder is still held by the previous video. Close the app and open it ',
     'TV\'nin video çözücüsü hâlâ önceki videoda. Uygulamayı kapatıp yeniden '),
    ('again to play', 'aç'), ('LIVE', 'CANLI'), ('Still loading links…', 'Bağlantılar hâlâ yükleniyor…'),
    ('  ·  not supported (', '  ·  desteklenmiyor ('), ('  ·  failed', '  ·  açılmadı'), ('Close', 'Kapat'), ('Off', 'Kapalı'),
    ('Subtitle ', 'Altyazı '), ('Sync', 'Eşitle'), ('Loading subtitles…', 'Altyazı yükleniyor…'),
    ('Subtitles could not be downloaded.', 'Altyazı indirilemedi.'), ('This subtitle format is not supported.', 'Bu altyazı biçimi desteklenmiyor.'),
    ('Subtitle sync', 'Altyazı eşitleme'),
    ('Left and Right move the subtitles by a tenth of a second: positive shows them later, negative earlier.',
     'Sol ve Sağ altyazıyı saniyenin onda biri kadar kaydırır: artı daha geç, eksi daha erken gösterir.'),
    ('Delay', 'Gecikme'), ('Reset', 'Sıfırla'), ('Done', 'Tamam'), ('No audio tracks to choose from.', 'Seçilecek ses parçası yok.'),
]

T['ui/screens/extensions_screen.cpp'] = [
    ('Extensions', 'Eklentiler'),
    ('Add the repositories you trust, then install their plugins. Plugins run on this TV inside ',
     'Güvendiğin depoları ekle, sonra eklentilerini kur. Eklentiler bu TV\'de, '),
    ('the plugin runtime; this app does not provide any.', 'eklenti motorunun içinde çalışır; uygulama kendisi içerik sunmaz.'),
    ('Add repository', 'Depo ekle'), (' repository · ', ' depo · '), (' repositories · ', ' depo · '),
    (' plugins installed · ', ' eklenti kurulu · '), (' providers loaded', ' kaynak yüklü'), (' (loading…)', ' (yükleniyor…)'),
    ('No repositories yet.', 'Henüz depo yok.'), (' installed', ' kurulu'), ('Plugins', 'Eklentiler'),
    ('Remove repository', 'Depoyu kaldır'), ('Plugins that did not load', 'Yüklenemeyen eklentiler'),
    ('A repository URL, a cloudstreamrepo:// link or a shortcode.', 'Depo adresi, cloudstreamrepo:// bağlantısı ya da kısa kod.'),
    ('https://… or shortcode', 'https://… ya da kısa kod'), ('Adding repository…', 'Depo ekleniyor…'),
    ('Repository added', 'Depo eklendi'), ('Cancel', 'Vazgeç'), ('Add', 'Ekle'), ('Remove ', 'Kaldırılsın mı: '),
    ('Its installed plugins are removed too.', 'Kurulu eklentileri de kaldırılır.'), ('Remove', 'Kaldır'),
    ('Repository', 'Depo'), ('Loading plugins…', 'Eklentiler yükleniyor…'), (' plugins · ', ' eklenti · '),
    ('Installed · ', 'Kurulu · '), ('Available · ', 'Kurulabilir · '), ('  ·  marked as not working', '  ·  çalışmıyor olarak işaretli'),
    ('  ·  did not load: ', '  ·  yüklenemedi: '), ('  ·  disabled', '  ·  kapalı'), ('  ·  installed v', '  ·  kurulu sürüm '),
    ('Working…', 'İşleniyor…'), ('Installing…', 'Kuruluyor…'), ('Install', 'Kur'), ('Installed', 'Kuruldu'),
    ('Update', 'Güncelle'), ('Updated', 'Güncellendi'), ('Plugin settings', 'Eklenti ayarları'), ('Removed', 'Kaldırıldı'),
    ('Remove plugin', 'Eklentiyi kaldır'), ('This plugin has no settings.', 'Bu eklentinin ayarı yok.'),
    ('Opening settings…', 'Ayarlar açılıyor…'),
]

T['ui/screens/home_screen.cpp'] = [
    ('Home', 'Ana Sayfa'), ('Details', 'Detaylar'), ('Another pick', 'Başka bir öneri'), ('Loading plugins…', 'Eklentiler yükleniyor…'),
    ('Open extensions', 'Eklentileri aç'), ('Continue watching', 'İzlemeye devam et'), ('Clear history', 'Geçmişi temizle'),
    ('Source', 'Kaynak'), ('Because you watched ', 'İzlediğin için: '), ('Choose a source', 'Kaynak seç'),
    ('The plugin runtime could not start: ', 'Eklenti motoru başlatılamadı: '),
    ('No extensions installed yet. Add a repository, then install the plugins you want.',
     'Henüz eklenti kurulu değil. Bir depo ekle, sonra istediğin eklentileri kur.'),
    ('Source: none', 'Kaynak: yok'), ('Choose the source shown here, or use Search.', 'Burada gösterilecek kaynağı seç ya da Ara\'yı kullan.'),
    (' has no home page. Choose another source, or use Search.', ' kaynağının ana sayfası yok. Başka kaynak seç ya da Ara\'yı kullan.'),
    ('Loading ', 'Yükleniyor: '), (' returned nothing. Try again later or choose another source.',
                                   ' boş döndü. Sonra tekrar dene ya da başka kaynak seç.'),
    ('FEATURED · ', 'ÖNE ÇIKAN · '), (' min', ' dk'), ('The home page shows one source at a time.', 'Ana sayfa bir seferde tek kaynak gösterir.'),
    ('Types', 'Türler'), ('Sources', 'Kaynaklar'), ('None', 'Hiçbiri'), ('Random', 'Rastgele'),
    ('Sources · none for these types', 'Kaynaklar · bu türlerde yok'), ('Sources · ', 'Kaynaklar · '), ('Close', 'Kapat'),
]

T['settings/preferences.cpp'] = [
    ('Movies', 'Filmler'), ('TV Series', 'Diziler'), ('Asian', 'Asya'), ('Cartoons', 'Çizgi film'),
    ('Documentaries', 'Belgesel'), ('Livestreams', 'Canlı yayın'), ('Torrents', 'Torrent'), ('None', 'Hiçbiri'),
]

T['ui/screens/details_screen.cpp'] = [
    ('Loading…', 'Yükleniyor…'), ('Play', 'Oynat'), ('Resume', 'Devam et'), ('Add to library', 'Kitaplığa ekle'),
    ('Cast', 'Oyuncular'), ('More like this', 'Benzerleri'), ('Loading ', 'Yükleniyor: '),
    (' is not loaded. Install or enable its plugin in Settings › Extensions.',
     ' yüklü değil. Eklentisini Ayarlar › Eklentiler\'den kur ya da aç.'),
    ('This item could not be loaded.', 'Bu içerik yüklenemedi.'), ('Could not load: ', 'Yüklenemedi: '),
    ('Season ', 'Sezon '), ('Episodes', 'Bölümler'), (' min', ' dk'), ('Coming soon', 'Yakında'),
    ('Not available yet.', 'Henüz yayında değil.'), ('Play S', 'Oynat S'), ('Play E', 'Oynat B'),
    ('Nothing to play for this item.', 'Bu içerikte oynatılacak bir şey yok.'), ('Resume ', 'Devam et '),
    ('That episode is no longer listed by ', 'Bu bölüm artık listede yok: '), ('Library', 'Kitaplık'),
    ('Remove from library', 'Kitaplıktan çıkar'), ('Close', 'Kapat'),
]

T['ui/screens/search_screen.cpp'] = [
    ('Search', 'Ara'), ('Search movies, shows, anime…', 'Film, dizi, anime ara…'), ('Suggestions', 'Öneriler'),
    ('Clear suggestions', 'Önerileri temizle'), ('Recent searches', 'Son aramalar'), ('Clear', 'Temizle'),
    ('Results from every installed source appear here, grouped by source.', 'Kurulu tüm kaynakların sonuçları burada, kaynağa göre gruplanmış görünür.'),
    ('Edit', 'Düzenle'), ('Put ', 'Arama kutusuna koy: '), (' in the search box', ''),
    ('Search history cleared.', 'Arama geçmişi temizlendi.'), ('Searching ', 'Aranıyor: '), (' of ', ' / '),
    (' sources: ', ' kaynak: '), ('Nothing found for “', '“'), ('”.', '” için sonuç bulunamadı.'),
    (' results from ', ' sonuç, '), (' source.', ' kaynaktan.'), (' sources.', ' kaynaktan.'),
    ('  ·  No answer from ', '  ·  Cevap vermeyen: '), (' source', ' kaynak'), (' sources', ' kaynak'),
    (' skipped by the type and language filters', ' tür ve dil filtresiyle atlandı'), (' results', ' sonuç'),
    ('No sources are loaded. Install plugins in Settings › Extensions.', 'Yüklü kaynak yok. Ayarlar › Eklentiler\'den eklenti kur.'),
    ('No source matches the provider languages and media types chosen in Settings.', 'Ayarlar\'da seçilen dil ve türlere uyan kaynak yok.'),
]

T['ui/screens/profiles_screen.cpp'] = [
    ('4 digits', '4 rakam'), ('Cancel', 'Vazgeç'), ('OK', 'Tamam'), ('Name', 'Ad'), ('Colour', 'Renk'), ('Colour ', 'Renk '),
    ('Enter the PIN for ', 'PIN\'i gir: '), ('Wrong PIN for ', 'Yanlış PIN: '), ('Profiles', 'Profiller'),
    ('Who\'s watching?', 'Kim izliyor?'), ('Wrong PIN. Try again.', 'Yanlış PIN. Tekrar dene.'),
    ('Manage profiles', 'Profilleri yönet'), ('Choose a profile to change it.', 'Değiştirmek için bir profil seç.'),
    ('Each profile has its own library, home source and searches.', 'Her profilin kendi kitaplığı, ana sayfa kaynağı ve aramaları var.'),
    ('Done', 'Tamam'), ('Add', 'Ekle'), ('Add profile', 'Profil ekle'), ('New profile', 'Yeni profil'), ('Rename', 'Yeniden adlandır'),
    ('Rename profile', 'Profili yeniden adlandır'), ('Change PIN', 'PIN\'i değiştir'), ('Set a PIN', 'PIN koy'), ('New PIN', 'Yeni PIN'),
    ('A PIN is four digits.', 'PIN dört rakamdır.'), ('PIN set.', 'PIN kondu.'), ('Remove PIN', 'PIN\'i kaldır'),
    ('PIN removed.', 'PIN kaldırıldı.'), ('Delete profile', 'Profili sil'), ('Close', 'Kapat'),
    ('Four digits, asked when this profile is chosen.', 'Dört rakam; bu profil seçilince sorulur.'),
]

T['ui/screens/setup_screen.cpp'] = [
    ('Welcome', 'Hoş geldin'), ('Who\'s watching', 'Kim izliyor'), ('Ready', 'Hazır'), ('CloudStream', 'Perde CS'),
    ('Native app for LG webOS', 'LG webOS için CloudStream'), ('Welcome to CloudStream', 'Perde CS\'ye hoş geldin'),
    ('This app comes with no content of its own. Everything you browse comes from extensions in ',
     'Bu uygulamanın kendi içeriği yok. Gördüğün her şey, eklediğin depolardaki '),
    ('repositories you choose to add. Only add sources you trust and are allowed to use.',
     'eklentilerden gelir. Yalnızca güvendiğin ve kullanma hakkın olan kaynakları ekle.'),
    ('Next, add the people who watch on this TV.', 'Sırada bu TV\'de izleyen kişileri eklemek var.'),
    ('Get started', 'Başla'), ('Who\'s watching?', 'Kim izliyor?'),
    ('Add everyone who watches on this TV. Each profile keeps its own library, continue watching, ',
     'Bu TV\'de izleyen herkesi ekle. Her profil kendi kitaplığını, izlemeye devam listesini, '),
    ('home source and searches. Choose a profile to rename it or change its colour.',
     'ana sayfa kaynağını ve aramalarını tutar. Adını ya da rengini değiştirmek için profili seç.'),
    ('Add', 'Ekle'), ('Add profile', 'Profil ekle'), ('Continue', 'Devam'), ('Back', 'Geri'), ('You\'re all set', 'Her şey hazır'),
    ('To start browsing, add a repository of extensions and install the ones you want. You can do it ',
     'Başlamak için bir eklenti deposu ekle ve istediğin eklentileri kur. Bunu şimdi '),
    ('now, or later from Settings > Extensions.', 'ya da daha sonra Ayarlar > Eklentiler\'den yapabilirsin.'),
    ('When the app starts, it will ask who\'s watching.', 'Uygulama açılınca kimin izlediğini soracak.'),
    ('Open extensions', 'Eklentileri aç'), ('Go to Home', 'Ana Sayfa\'ya git'), ('Rename', 'Yeniden adlandır'),
    ('Rename profile', 'Profili yeniden adlandır'), ('Colour', 'Renk'), ('Remove', 'Kaldır'), ('Close', 'Kapat'),
    ('New profile', 'Yeni profil'),
]

T['library/library.cpp'] = [
    ('Watching', 'İzleniyor'), ('Completed', 'Bitti'), ('On hold', 'Beklemede'), ('Dropped', 'Bırakıldı'),
    ('Plan to watch', 'İzlenecek'), ('None', 'Hiçbiri'), ('Rating (high to low)', 'Puan (yüksekten düşüğe)'),
    ('Rating (low to high)', 'Puan (düşükten yükseğe)'), ('Updated (new to old)', 'Güncelleme (yeniden eskiye)'),
    ('Updated (old to new)', 'Güncelleme (eskiden yeniye)'), ('Alphabetical (A-Z)', 'Alfabetik (A-Z)'),
    ('Alphabetical (Z-A)', 'Alfabetik (Z-A)'), ('Release date (new to old)', 'Çıkış tarihi (yeniden eskiye)'),
    ('Release date (old to new)', 'Çıkış tarihi (eskiden yeniye)'),
]

T['ui/widgets/top_bar.cpp'] = [
    ('Profiles', 'Profiller'), ('Home', 'Ana Sayfa'), ('Search', 'Ara'), ('Library', 'Kitaplık'), ('Settings', 'Ayarlar'),
]

T['ui/screens/library_screen.cpp'] = [
    ('Library', 'Kitaplık'), ('Nothing in ', 'Henüz boş: '),
    (' yet. Use the bookmark button on a show\'s page.', '. İçerik sayfasındaki kitaplık düğmesini kullan.'),
    ('Sort', 'Sırala'), ('Close', 'Kapat'),
]

# Tırnak dışı küçük kod değişiklikleri: (dosya, eski, yeni)
R = [
    ('settings/preferences.cpp', 'return s.get_string(kSubtitleLang, "en");', 'return s.get_string(kSubtitleLang, "tr");'),
]

T['ui/screens/provider_test_screen.cpp'] = [
    ('Test extensions', 'Eklentileri test et'),
    ('Each source loads its home page, searches, opens a result and loads its links, as CloudStream\'s ',
     'Her kaynak ana sayfasını yükler, arama yapar, bir sonucu açar ve bağlantılarını getirir ('),
    ('provider test does. This uses the network and can take a minute.', 'CloudStream\'in testi gibi). İnternet kullanır, bir dakika sürebilir.'),
    ('Start', 'Başlat'), ('No sources are loaded.', 'Yüklü kaynak yok.'), (' sources loaded', ' kaynak yüklü'),
    ('Passed ', 'Geçti '), ('   Failed ', '   Kaldı '), ('   Total ', '   Toplam '), ('Stop', 'Durdur'),
    ('Start again', 'Yeniden başlat'), ('Not started.', 'Başlamadı.'), ('Close', 'Kapat'),
]

T['runtime/provider_test.cpp'] = [
    ('Waiting', 'Bekliyor'), ('Running', 'Çalışıyor'), ('Passed', 'Geçti'), ('Failed', 'Kaldı'),
]

T['ui/dialogs/clear_watch_history.cpp'] = [
    ('Clear history', 'Geçmişi temizle'),
    ('This will permanently delete Continue Watching\nAre you sure?', 'İzlemeye Devam Et listesi kalıcı olarak silinecek.\nEmin misin?'),
    ('Cancel', 'Vazgeç'), ('Delete', 'Sil'), ('Watch history cleared.', 'İzleme geçmişi temizlendi.'),
]

T['plugins/plugin_manager.cpp'] = [
    ('Not a repository URL or shortcode', 'Geçerli bir depo adresi ya da kısa kod değil'),
    ('This repository is already added', 'Bu depo zaten ekli'), ('Could not read the repository (', 'Depo okunamadı ('),
    ('Storage is not available on this TV', 'Bu TV\'de depolama kullanılamıyor'), ('Could not save the repository (', 'Depo kaydedilemedi ('),
    ('Unknown shortcode', 'Bilinmeyen kısa kod'), ('The shortcode does not lead to a repository', 'Kısa kod bir depoya gitmiyor'),
    ('Could not save repositories', 'Depolar kaydedilemedi'), ('A plugin list could not be read (', 'Bir eklenti listesi okunamadı ('),
    ('The repository marks this plugin as not working', 'Depo bu eklentiyi çalışmıyor olarak işaretlemiş'),
    ('Download failed (', 'İndirme başarısız ('), ('The download does not match the repository\'s hash', 'İnen dosya deponun doğrulama koduyla uyuşmuyor'),
    ('Not a valid plugin: ', 'Geçerli bir eklenti değil: '), ('Could not remove the plugin', 'Eklenti kaldırılamadı'), ('Could not save', 'Kaydedilemedi'),
]

T['settings/proxy_rules.cpp'] = [
    ('Type the proxy\'s address', 'Proxy adresini yaz'), ('The login before @ is not valid', '@ işaretinden önceki kullanıcı bilgisi geçersiz'),
    ('Add the port, like 1.2.3.4:8080', 'Portu da yaz, örneğin 1.2.3.4:8080'), ('The host is not valid', 'Adres geçersiz'),
    ('The port must be a number from 1 to 65535', 'Port 1 ile 65535 arasında bir sayı olmalı'),
]

T['ui/dialogs/multi_select.cpp'] = [('Apply', 'Uygula'), ('Cancel', 'Vazgeç')]
T['profiles/profiles.cpp'] = [('Default', 'Varsayılan'), ('Profile ', 'Profil ')]
T['plugins/settings_support.cpp'] = [
    ('This plugin\'s settings are an Android screen, which CSWeb TV cannot show yet. ',
     'Bu eklentinin ayarları bir Android ekranı; Perde CS bunu henüz gösteremiyor. '),
    ('The plugin itself still works.', 'Eklentinin kendisi yine de çalışır.'), ('Settings: ', 'Ayarlar: '),
    ('the plugin\'s settings failed', 'eklenti ayarları açılamadı'),
]
T['player/link_priority.cpp'] = [('not a web address', 'web adresi değil'), ('ClearKey without a key', 'anahtarsız ClearKey')]
T['app/application.cpp'] = [('Repository added', 'Depo eklendi'), ('Close', 'Kapat'), ('Open repository', 'Depoyu aç')]
T['ui/widgets/pin_pad.cpp'] = [('Delete', 'Sil')]
T['ui/widgets/episode_row.cpp'] = [('Episode ', 'Bölüm '), ('Episode', 'Bölüm'), ('Season ', 'Sezon '), (' min', ' dk')]
T['ui/screens/splash_screen.cpp'] = [('CloudStream', 'Perde CS')]
T['ui/dialogs/plugin_dialog_host.cpp'] = [
    ('Open this on your phone or computer: ', 'Bunu telefonunda ya da bilgisayarında aç: '), ('(unchanged)', '(değişmedi)'),
]
T['torrent/torrent_service.cpp'] = [('Looking for peers', 'Kaynak aranıyor'), (' seed', ' gönderen'), (' seeds', ' gönderen'), (' peers', ' bağlantı')]
T['net/proxy_pool.cpp'] = [('Getting the proxy list…', 'Proxy listesi alınıyor…'), ('Testing ', 'Deneniyor: '), (' proxies…', ' proxy…')]
T['ui/widgets/seek_bar.cpp'] = [('Seek bar', 'İlerleme çubuğu')]
T['app/router.cpp'] = [('Switched to ', 'Geçilen profil: ')]
