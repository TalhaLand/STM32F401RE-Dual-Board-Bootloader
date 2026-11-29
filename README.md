# STM32F401RE-Dual-Board-Bootloader
STM32F401RE kartları için UART üzerinden yazılım aktarımı ve Flash programlama içeren iki kartlı bootloader projem.

Bu proje, iki STM32F401RE arasında UART ile uygulama yazılımı aktarmak için geliştirdiğim bootloader çalışmasıdır. Birinci kart yazılım görüntüsünü Flash belleğinde tutar ve ikinci karta gönderir. İkinci kartın bootloader’ı gelen veriyi uygulama alanına yazar.
Durum: Depodaki kodlar geliştirme aşamasındaki sürümü gösterir. Veri uzunluğu ve onay mekanizması şu anda sabittir; kapsamlı aktarım doğrulaması henüz eklenmemiştir.

Bellek düzeni
Kart	Bölge	Başlangıç	Boyut
Birinci STM32	Bootloader	0x08000000	32 KB
Birinci STM32	Gönderilecek görüntü için ayrılan alan	0x08008000	32 KB
Birinci STM32	Kullanıcı uygulaması	0x08010000	448 KB
İkinci STM32	Bootloader	0x08000000	32 KB
İkinci STM32	Kullanıcı uygulaması	0x08008000	480 KB


Bu adresler kaynak kodundaki Flash linker dosyalarıyla eşleşir. Uygulama projelerinde vektör tablosu ofseti de ilgili başlangıç adresine göre ayarlanmıştır. Bootloader’dan uygulamaya geçerken uygulama vektör tablosundaki ilk iki değer, MSP ve Reset Handler, okunur.
Kartların görevleri
Birinci STM32: Bootloader application, Bootloader 3th place ve User application klasörlerinden oluşur. Bootloader 0x08010000 adresindeki kullanıcı uygulamasına geçer. Kullanıcı uygulaması, 0x08008000 adresinde tutulan verinin ikinci karta gönderilmesini yönetir. Bootloader 3th place, ayrılan 32 KB alan için hazırlanmış örnek uygulamadır.

İkinci STM32: Bootloader ve User_Application klasörlerinden oluşur. Bootloader, kontrol pininin durumuna göre mevcut uygulamaya geçer veya Flash güncelleme akışını başlatır. Alınan yazılım 0x08008000 adresinden itibaren yazılır.
Pinler ve USART görevleri
Kartlar arası yazılım verisi USART6 üzerinden taşınır. Durum mesajları ayrı seri port hatlarından gönderilir; bu mesajlar yazılım görüntüsünün parçası değildir.
Birinci STM32	Pin	Görev
USART6 TX / RX	PC6 / PC7	Yazılım verisini gönderme ve ikinci kartın onayını alma
USART1 TX / RX	PA9 / PA10	Bootloader ve kullanıcı uygulamasının seri port mesajları
PC13	Button	Kullanıcı uygulamasında aktarımı başlatma
PA6	Reset_Pin	İkinci kartın reset hattını kontrol etme
PA7	Ping_Pin	İkinci kartın bootloader modunu seçmek için kontrol çıkışı


İkinci STM32	Pin	Görev
USART6 TX / RX	PC6 / PC7	Onay gönderme ve yazılım verisini alma
USART2 TX / RX	PA2 / PA3	Bootloader ve kullanıcı uygulamasının seri port mesajları
PA6	Ping_Pin	Açılışta uygulamaya geçiş veya Flash güncelleme modu seçimi


İki kart arasındaki USART6 bağlantısında TX → RX, RX ← TX ve GND ↔ GND bağlanır. Birinci kartın PA7 çıkışı ikinci kartın PA6 kontrol girişine, PA6 reset çıkışı ise ikinci kartın reset hattına yöneliktir. UART hatları 115200 baud, 8N1 olarak yapılandırılmıştır.

Kodlarda başka USART çevre birimleri de başlatılmıştır; mevcut yazılım aktarımı ve seri port mesajları için kullanılan hatlar tabloda gösterilenlerdir.
Güncelleme akışı
1. Birinci kartın kullanıcı uygulamasında PC13 butonuna basılması aktarımı başlatır. Uygulama, ikinci kartı resetleyip güncelleme moduna yönlendirir.
2. İkinci kartın bootloader’ı uygulama alanındaki Flash sektörlerini siler ve USART6 üzerinden 1024 baytlık DMA alımını başlatır.
3. Alım hazır olduğunda ikinci kart USART6 üzerinden a onay baytını gönderir. Birinci kart bu onayı bekler.
4. Birinci kart 0x08008000 adresinden 32.768 bayt okur ve USART6 üzerinden gönderir.
5. İkinci kart DMA yarım ve tam alım callback’lerinde tamponun 512 baytlık bölümlerini 32 bitlik Flash yazma işlemleriyle uygulama alanına aktarır.
6. Beklenen veri miktarı alındığında bootloader uygulamanın MSP ve Reset Handler değerlerini kullanarak uygulamaya geçer.
Mevcut sürümün kapsamı
Aktarım boyutu kodda 32 KB olarak sabittir. Gerçek görüntü uzunluğunu taşıyan paket başlığı, aktarım sonunda CRC doğrulaması ve kesintiye uğrayan güncellemeden kurtarma mekanizması bu sürümde tamamlanmamıştır. Birinci kartın bootloader’ındaki PC13 kontrolü de şu anda her iki durumda kullanıcı uygulamasına geçmektedir; kartlar arası güncellemeyi birinci kartın kullanıcı uygulaması başlatır.

Depoya tam STM32CubeIDE proje klasörleri yerine seçilmiş kaynak ve linker dosyaları yüklenmiştir.
