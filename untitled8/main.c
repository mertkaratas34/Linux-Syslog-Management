#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* * Syslog kayıtlarını tutacağımız Çift Yönlü Bağlı Liste Düğümü (Doubly Linked List Node)
 * Her bir düğüm, tek bir log satırını ve komşu logların bellek adreslerini tutar.
 */
typedef struct SyslogNode {
    char logMessage[512];           // Syslog mesajının metnini tutacak karakter dizisi
    struct SyslogNode* nextNode;    // Bir sonraki log kaydını gösteren işaretçi (pointer)
    struct SyslogNode* prevNode;    // Bir önceki log kaydını gösteren işaretçi (pointer)
} SyslogNode;

/* Bağlı listenin başlangıç (baş) ve bitiş (kuyruk) noktalarını global olarak tanımlıyoruz */
SyslogNode* head = NULL; // Listenin ilk elemanını tutar (En eski log)
SyslogNode* tail = NULL; // Listenin son elemanını tutar (En yeni log)

/*
 * Fonksiyon: addLogToList
 * Amacı: Okunan her bir log satırı için bellekte yeni bir düğüm oluşturup,
 * bu düğümü çift yönlü bağlı listenin sonuna (kuyruğa) ekler.
 */
void addLogToList(const char* message) {
    // 1. Yeni düğüm için bellekte (heap) dinamik olarak yer ayırıyoruz
    SyslogNode* newNode = (SyslogNode*)malloc(sizeof(SyslogNode));
    if (newNode == NULL) {
        printf("Bellek tahsis etme (Memory Allocation) hatasi!\n");
        return;
    }

    // 2. Gelen log mesajını yeni düğümün içindeki değişkene kopyalıyoruz
    // Satır sonundaki \n karakterini temizlemek için kopyalama yapıyoruz
    strncpy(newNode->logMessage, message, sizeof(newNode->logMessage) - 1);
    newNode->logMessage[sizeof(newNode->logMessage) - 1] = '\0';

    newNode->nextNode = NULL; // Sona ekleneceği için kendinden sonrası boş (NULL) olacak

    // 3. Eğer liste şu an boşsa (head NULL ise), ilk eleman bu yeni düğüm olur
    if (head == NULL) {
        newNode->prevNode = NULL;
        head = newNode;
        tail = newNode;
    }
    // 4. Liste boş değilse, düğümü listenin en sonuna (tail) bağlarız
    else {
        newNode->prevNode = tail; // Yeni düğümün öncesi, eski son düğüm olur
        tail->nextNode = newNode; // Eski son düğümün sonrası, yeni düğüm olur
        tail = newNode;           // Artık listenin yeni sonu (tail) bu düğümdür
    }
}

/*
 * Fonksiyon: printLogsChronological
 * Amacı: Log kayıtlarını baştan sona doğru (eskiden yeniye) ekrana basar.
 */
void printLogsChronological() {
    SyslogNode* currentNode = head; // Okumaya en baştan başlıyoruz

    printf("\n--- SYSLOG KAYITLARI (ESKIDEN YENIYE) ---\n");
    if(currentNode == NULL) {
        printf("Gosterilecek log kaydi bulunamadi.\n");
        return;
    }

    while (currentNode != NULL) {
        printf("%s", currentNode->logMessage);
        currentNode = currentNode->nextNode; // Bir sonraki düğüme geç
    }
    printf("-----------------------------------------\n");
}

/*
 * Fonksiyon: printLogsReverseChronological
 * Amacı: Log kayıtlarını sondan başa doğru (yeniden eskiye) ekrana basar.
 * Bu özellik Çift Yönlü Bağlı Liste kullanmamızın en büyük avantajıdır.
 */
void printLogsReverseChronological() {
    SyslogNode* currentNode = tail; // Okumaya en sondan (en yeni logdan) başlıyoruz

    printf("\n--- SYSLOG KAYITLARI (YENIDEN ESKIYE / SONDAN BASA) ---\n");
    if(currentNode == NULL) {
        printf("Gosterilecek log kaydi bulunamadi.\n");
        return;
    }

    while (currentNode != NULL) {
        printf("%s", currentNode->logMessage);
        currentNode = currentNode->prevNode; // Bir önceki düğüme (daha eski loga) geç
    }
    printf("-----------------------------------------\n");
}

int main() {
    // Linux'ta gercek syslog dosyasi genellikle "/var/log/syslog" konumundadir.
    // Ancak Windows/Mac veya lokal testler icin ayni klasorde "syslog.txt" isimli
    // bir test dosyasi okuyacagiz.
    FILE *logFile = fopen("syslog.txt", "r");
    char buffer[512]; // Dosyadan satir satir okuma yaparken kullanacagimiz gecici bellek

    if (logFile == NULL) {
        printf("Hata: syslog.txt dosyasi bulunamadi! Lutfen kodun oldugu klasore syslog.txt adinda bir dosya olusturun.\n");
        return 1;
    }

    // Dosyanin sonuna gelene kadar (EOF) satir satir oku ve bagli listeye ekle
    while (fgets(buffer, sizeof(buffer), logFile) != NULL) {
        addLogToList(buffer);
    }

    fclose(logFile); // Dosya islemimiz bitti, kapatiyoruz.

    // Istedigimiz yonlu okuma fonksiyonlarini cagirarak listeyi test ediyoruz
    printLogsChronological();
    printLogsReverseChronological();

    return 0;
}