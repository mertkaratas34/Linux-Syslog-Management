# Linux-Syslog-Management

# Linux Syslog Yönetimi - Çift Yönlü Bağlı Liste (Doubly Linked List)

Bu proje, Linux işletim sistemlerindeki sistem günlüklerini (`syslog`) anlamak ve bu verileri bellekte verimli bir şekilde yönetmek amacıyla C dili ile geliştirilmiştir. Projede veri yapısı olarak **Çift Yönlü Bağlı Liste (Doubly Linked List)** kullanılmıştır.

## 📌 Proje Amacı
Sistem günlükleri (loglar) doğası gereği kronolojik bir sıraya sahiptir ve sürekli artan bir yapıdadır. Bu projede, logların bellekte dinamik olarak tutulması, baştan sona (kronolojik) ve sondan başa (ters kronolojik - en güncelden en eskiye) esnek bir şekilde okunabilmesi amaçlanmıştır.

## 🚀 Özellikler
- `syslog.txt` dosyasından sistem günlüklerinin satır satır okunması.
- Dinamik bellek tahsisi (Dynamic Memory Allocation) ile her log kaydının yeni bir düğüm (node) olarak belleğe eklenmesi.
- Logların eskiden yeniye doğru (Head'den Tail'e) listelenmesi.
- Logların yeniden eskiye doğru (Tail'den Head'e) listelenmesi.

## 🛠️ Neden Çift Yönlü Bağlı Liste Tercih Edildi?
Log dosyaları zamanla çok büyük boyutlara ulaşabilir. Sabit boyutlu diziler (arrays) kullanmak yerine bağlı liste kullanmak, bellekte sadece log geldiği an ihtiyaç duyulan kadar yer ayrılmasını sağlar. 

Çift yönlü bağlı liste (Doubly Linked List) tercih edilmesinin ana sebebi ise, sistem yöneticilerinin genellikle **en son oluşan hataları (en güncel logları)** anında görmek istemesidir. Çift yönlü yapı sayesinde tüm listeyi baştan taramaya gerek kalmadan, listenin sonundan (tail) başına (head) doğru hızlıca gezinilebilir. Bu da veri okuma performansını ciddi anlamda artırır.

## 💻 Kurulum ve Çalıştırma

### Gereksinimler
- C Derleyicisi (GCC vb.)
- Kodun çalışacağı dizinde örnek logların bulunduğu bir `syslog.txt` dosyası.

### Derleme (Compilation)
Terminal veya komut satırını açıp kodun bulunduğu dizine gidin ve aşağıdaki GCC komutunu çalıştırın:

```bash
gcc main.c -o syslog_app
