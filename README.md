# STM32F401RE Dual-Board Bootloader

İki STM32F401RE arasında UART üzerinden uygulama yazılımı aktarmak için geliştirdiğim bootloader projesi. Birinci kart, Flash belleğinde saklanan yazılımı gönderir; ikinci kartın bootloader’ı veriyi alıp uygulama alanına yazar.

## Sistem ve pinler

<p align="center">
  <img src="Ekran%20g%C3%B6r%C3%BCnt%C3%BCs%C3%BC%202026-11-29%20105915.png" width="48%" alt="Birinci STM32 pin diyagramı">
  <img src="image.png" width="48%" alt="İkinci STM32 pin diyagramı">
</p>

| Bağlantı | Görevi |
| --- | --- |
| Birinci kart **USART6** (PC6/PC7) ↔ ikinci kart **USART6** (PC7/PC6) | Yazılım verisi ve hazır onayı |
| Birinci kart **PA7** → ikinci kart **PA6** | Bootloader modunu seçen kontrol sinyali |
| Birinci kart **PA6** → ikinci kart **NRST** | İkinci kartı yeniden başlatma |
| Birinci kart **USART1** (PA9/PA10) | Seri port durum mesajları |
| İkinci kart **USART2** (PA2/PA3) | Seri port durum mesajları |

USART6 bağlantısında TX ve RX çapraz bağlanır; iki kartın GND uçları ortak olmalıdır. UART hızı **115200 baud (8N1)**’dir. Kodda yapılandırılmış diğer USART hatları mevcut aktarım akışında kullanılmaz.

## Flash yerleşimi

| Bölge | Birinci kart | İkinci kart |
| --- | --- | --- |
| Bootloader | `0x08000000` — 32 KB | `0x08000000` — 32 KB |
| Yazılımın saklandığı / yazıldığı alan | `0x08008000` — 32 KB | `0x08008000` — uygulama başlangıcı |
| Birinci kartın kullanıcı uygulaması | `0x08010000` | — |

Birinci kartın **User application** kodu PC13 butonuyla aktarımı başlatır. İkinci kartın **Bootloader** kodu uygulama alanını siler, USART6 üzerinden 1024 baytlık DMA alımını açar ve `a` hazır onayını gönderir. Birinci kart bu onayın ardından `0x08008000` adresinden **32 KB** veri yollar. İkinci kart veriyi Flash’a yazdıktan sonra uygulamanın MSP ve Reset Handler adreslerini okuyarak uygulamaya geçer.

## Proje durumu

Bu depo geliştirme aşamasındaki kaynak kodlarını içerir. Aktarım uzunluğu şu anda sabittir; gerçek dosya boyutunu taşıyan paket yapısı, CRC ile bütünlük kontrolü ve yarım kalan aktarımdan kurtarma henüz tamamlanmamıştır.
