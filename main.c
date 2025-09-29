#define _WIN32_WINNT 0x0600
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <iphlpapi.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#pragma comment(lib, "iphlpapi.lib")

int main(void) {
    time_t now;
    char date[20];
    char timeStr[20];
    struct tm *local;
    // Şu anki zamanı al
    time(&now);
    // Yerel zamana çevir
    local = localtime(&now);
    // Formatlı olarak ekrana yazdır
    printf("Tarih: %02d-%02d-%d\n",
           local->tm_mday,      // Gün
           local->tm_mon + 1,   // Ay (0-11 arası döner, o yüzden +1)
           local->tm_year + 1900); // Yıl (1900'den itibaren sayar)
    printf("Saat: %02d:%02d:%02d\n",
           local->tm_hour, local->tm_min, local->tm_sec);
    // Tarih formatı
    strftime(date, sizeof(date), "%d-%m-%Y", local);
    // Saat formatı
    strftime(timeStr, sizeof(timeStr), "%H:%M:%S", local);

    const char *user = getenv("USERNAME");
    if (!user) user = "unknown";

    FILE *fp = fopen("C:\\Users\\Kaan\\Desktop\\p_address.csv", "a");
    if (!fp) {
        perror("Dosya acilamadi");
        return 1;
    }

    DWORD sz = 0;
    IP_ADAPTER_ADDRESSES *addrs = NULL;

    // Boyutu öğren
    GetAdaptersAddresses(AF_UNSPEC, 0, NULL, addrs, &sz);
    addrs = (IP_ADAPTER_ADDRESSES*)malloc(sz);
    if (!addrs) {
        fclose(fp);
        return 2;
    }

    if (GetAdaptersAddresses(AF_UNSPEC, 0, NULL, addrs, &sz) != NO_ERROR) {
        free(addrs);
        fclose(fp);
        fprintf(stderr, "Adaptör bilgileri alınamadı.\n");
        return 3;
    }

    for (IP_ADAPTER_ADDRESSES *p = addrs; p; p = p->Next) {
        // Adapter ismi "Wi-Fi" mi?
        if (p->FriendlyName && wcscmp(p->FriendlyName, L"Wi-Fi") == 0) {
            if (p->PhysicalAddressLength == 0) break;

            char mac[64] = {0};
            for (DWORD i = 0; i < p->PhysicalAddressLength; ++i) {
                char buf[8];
                _snprintf(buf, sizeof(buf), "%02X%s", p->PhysicalAddress[i],
                          (i + 1 == p->PhysicalAddressLength) ? "" : "-");
                strncat(mac, buf, sizeof(mac) - strlen(mac) - 1);
            }

            // CSV: User;Mac
            fprintf(fp, "%s;%s;%s;%s\n", user, mac, date, timeStr);
            printf("User: %s | MAC: %s | Date: %s | Time: %s\n", user, mac, date, timeStr);
            break; // sadece bir satır
        }
    }

    free(addrs);
    fclose(fp);
    return 0;
}
