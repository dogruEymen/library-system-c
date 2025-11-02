#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// --- YAZAR (Tek Yönlü Linked List) ---
typedef struct Yazar {
    int yazarID;
    char ad[50];
    char soyad[50];
    struct Yazar* next;
} Yazar;

// --- ÖĞRENCİ Çift Yönlü Linked List ---
typedef struct Ogrenci {
    char ad[50];
    char soyad[50];
    int puan;
    char ogrNo[9]; // 8 haneli + null
    struct Ogrenci* prev;
    struct Ogrenci* next;
} Ogrenci;

// --- KİTAP Tek Yönlü Linked List ---
typedef struct KitapOrnek {
    char etiketNo[20]; // ISBN_1, ISBN_2, ...
    char durum[20];    // "Rafta" veya ogrNo
    struct KitapOrnek* next;
} KitapOrnek;


// --- KİTAP ÖRNEK Tek Yönlü Linked List ---
typedef struct Kitap {
    char ad[100];
    char ISBN[14]; // 13 hane + null
    int adet;
    KitapOrnek* ornekler; // Kitap örnekleri için linked list
    struct Kitap* next;
} Kitap;

// --- KİTAP-YAZAR burada Dinamik Dizi kullandık ---
typedef struct KitapYazar {
    char ISBN[14];
    int yazarID;
} KitapYazar;

// --- ÖDÜNÇ İŞLEM (Dinamik Dizi) ---
typedef struct OduncIslem {
    char etiketNo[20];
    char ogrNo[9];
    int islemTuru; // 0: Odunc, 1: Teslim
    char tarih[11]; // GG.AA.YYYY
} OduncIslem;

// --- YARDIMCI FONKSİYONLAR ---
void clearInputBuffer() {
    int c;
    int devam = 1;
    
    while (devam == 1) {
        c = getchar();
        if (c == '\n' || c == EOF) {
            devam = 0;
        }
    }
}
void trimNewline(char* str) {
    int i = 0;
    while (str[i] != '\0') {
        i++;
    }
    if (i > 0 && str[i-1] == '\n') {
        str[i-1] = '\0';
    }
}
void pause() {
    printf("\nDevam etmek için Enter'a basın...");
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void yazarDosyaYukle(Yazar** head) {
    FILE* f = fopen("Yazarlar.csv", "r");
    if (f == NULL) {
        return;
    }

    char line[128];
    int okumaDevam = 1;  

    while (okumaDevam == 1) {
        if (fgets(line, sizeof(line), f) == NULL) {
            okumaDevam = 0;
        } else {
            Yazar* y = (Yazar*)malloc(sizeof(Yazar));
            sscanf(line, "%d,%49[^,],%49[^\n]", &y->yazarID, y->ad, y->soyad);
            y->next = NULL;

            if (*head == NULL) {
                *head = y;
            } else {
                Yazar* tmp = *head;
                int eklemeTamamlandi = 0; 
                while (eklemeTamamlandi == 0) {
                    if (tmp->next == NULL) {
                        tmp->next = y;
                        eklemeTamamlandi = 1;
                    }
                    tmp = tmp->next;
                }
            }
        }
    }
    fclose(f);
}


void ogrenciDosyaYukle(Ogrenci** head) {
    FILE* f = fopen("Ogrenciler.csv", "r");
    if (f == NULL) {
        return;
    }

    char line[128];
    int okumaDevam = 1;  

    while (okumaDevam == 1) {
        if (fgets(line, sizeof(line), f) == NULL) {
            okumaDevam = 0;
        } else {
            Ogrenci* o = (Ogrenci*)malloc(sizeof(Ogrenci));
            sscanf(line, "%8[^,],%49[^,],%49[^,],%d", o->ogrNo, o->ad, o->soyad, &o->puan);
            o->next = NULL;
            o->prev = NULL;

            if (*head == NULL) {
                *head = o;
            } else {
                Ogrenci* tmp = *head;
                int eklemeTamamlandi = 0;  
                while (eklemeTamamlandi == 0) {
                    if (tmp->next == NULL) {
                        tmp->next = o;
                        o->prev = tmp;
                        eklemeTamamlandi = 1;
                    }
                    tmp = tmp->next;
                }
            }
        }
    }
    fclose(f);
}


void kitapDosyaYukle(Kitap** head) {
    FILE* f = fopen("Kitaplar.csv", "r");
    if (f == NULL) {
        return;
    }

    char line[256];
    int okumaDevam = 1;

    while (okumaDevam == 1) {
        if (fgets(line, sizeof(line), f) == NULL) {
            okumaDevam = 0;
        } else {
            Kitap* k = (Kitap*)malloc(sizeof(Kitap));
            sscanf(line, "%99[^,],%13[^,],%d", k->ad, k->ISBN, &k->adet);
            k->ornekler = NULL;
            k->next = NULL;

            if (*head == NULL) {
                *head = k;
            } else {
                Kitap* tmp = *head;
                int eklemeTamamlandi = 0;
                while (eklemeTamamlandi == 0) {
                    if (tmp->next == NULL) {
                        tmp->next = k;
                        eklemeTamamlandi = 1;
                    }
                    tmp = tmp->next;
                }
            }
        }
    }
    fclose(f);
}


void kitapOrnekDosyaYukle(Kitap* kitaplar) {
    FILE* f = fopen("KitapOrnekleri.csv", "r");
    if (f == NULL) {
        return;
    }

    char line[128];
    int okumaDevam = 1;

    while (okumaDevam == 1) {
        if (fgets(line, sizeof(line), f) == NULL) {
            okumaDevam = 0;
        } else {
            char etiketNo[20], durum[20], ISBN[14];
            sscanf(line, "%13[^_]_%19[^,],%19[^\n]", ISBN, etiketNo, durum);
            
            Kitap* k = kitaplar;
            int kitapBulundu = 0;
            
            while (k != NULL && kitapBulundu == 0) {
                if (strcmp(k->ISBN, ISBN) == 0) {
                    kitapBulundu = 1;
                    
                    KitapOrnek* o = (KitapOrnek*)malloc(sizeof(KitapOrnek));
                    sprintf(o->etiketNo, "%s_%s", ISBN, etiketNo);
                    strcpy(o->durum, durum);
                    o->next = NULL;

                    if (k->ornekler == NULL) {
                        k->ornekler = o;
                    } else {
                        KitapOrnek* tmp = k->ornekler;
                        int eklemeTamamlandi = 0;
                        while (eklemeTamamlandi == 0) {
                            if (tmp->next == NULL) {
                                tmp->next = o;
                                eklemeTamamlandi = 1;
                            }
                            tmp = tmp->next;
                        }
                    }
                }
                k = k->next;
            }
        }
    }
    fclose(f);
}


void kitapYazarYukle(KitapYazar** dizi, int* size) {
    FILE* f = fopen("KitapYazar.csv", "r");
    if (!f) { *size = 0; *dizi = NULL; return; }
    char line[64];
    int cap = 10, i = 0;
    *dizi = (KitapYazar*)malloc(cap * sizeof(KitapYazar));
    while (fgets(line, sizeof(line), f)) {
        if (i >= cap) {
            cap *= 2;
            *dizi = (KitapYazar*)realloc(*dizi, cap * sizeof(KitapYazar));
        }
        sscanf(line, "%13[^,],%d", (*dizi)[i].ISBN, &(*dizi)[i].yazarID);
        i++;
    }
    *size = i;
    fclose(f);
}

void oduncYukle(OduncIslem** dizi, int* size) {
    FILE* f = fopen("OduncIslemleri.csv", "r");
    if (!f) { *size = 0; *dizi = NULL; return; }
    char line[128];
    int cap = 10, i = 0;
    *dizi = (OduncIslem*)malloc(cap * sizeof(OduncIslem));
    while (fgets(line, sizeof(line), f)) {
        if (i >= cap) {
            cap *= 2;
            *dizi = (OduncIslem*)realloc(*dizi, cap * sizeof(OduncIslem));
        }
        sscanf(line, "%19[^,],%8[^,],%d,%10[^\n]", (*dizi)[i].etiketNo, (*dizi)[i].ogrNo, &(*dizi)[i].islemTuru, (*dizi)[i].tarih);
        i++;
    }
    *size = i;
    fclose(f);
}

// DOSYA KAYDETME KISMI hepsinin mantıgı aynı calisyor.


void ogrenciDosyaKaydet(Ogrenci* head) {
    FILE* f = fopen("Ogrenciler.csv", "w");
    while (head) {
        fprintf(f, "%s,%s,%s,%d\n", head->ogrNo, head->ad, head->soyad, head->puan);
        head = head->next;
    }
    fclose(f);
}

void kitapDosyaKaydet(Kitap* head) {
    FILE* f = fopen("Kitaplar.csv", "w");
    while (head) {
        fprintf(f, "%s,%s,%d\n", head->ad, head->ISBN, head->adet);
        head = head->next;
    }
    fclose(f);
}

void yazarDosyaKaydet(Yazar* head) {
    FILE* f = fopen("Yazarlar.csv", "w");
    while (head) {
        fprintf(f, "%d,%s,%s\n", head->yazarID, head->ad, head->soyad);
        head = head->next;
    }
    fclose(f);
}


void kitapOrnekDosyaKaydet(Kitap* kitaplar) {
    FILE* f = fopen("KitapOrnekleri.csv", "w");
    for (Kitap* k = kitaplar; k; k = k->next) {
        for (KitapOrnek* o = k->ornekler; o; o = o->next) {
            fprintf(f, "%s,%s\n", o->etiketNo, o->durum);
        }
    }
    fclose(f);
}


void kitapYazarKaydet(KitapYazar* dizi, int size) {
    FILE* f = fopen("KitapYazar.csv", "w");
    int i;
    for (i=0; i < size; i++) {
        fprintf(f, "%s,%d\n", dizi[i].ISBN, dizi[i].yazarID);
    }
    fclose(f);
}


void oduncKaydet(OduncIslem* dizi, int size) {
    FILE* f = fopen("OduncIslemleri.csv", "w");
    int i;
    for (i=0; i < size; i++) {
        fprintf(f, "%s,%s,%d,%s\n", dizi[i].etiketNo, dizi[i].ogrNo, dizi[i].islemTuru, dizi[i].tarih);
    }
    fclose(f);
}

// --- YAZAR İŞLEMLERİ ---
void yazarEkle(Yazar** head) {
    Yazar* yeniYazar = (Yazar*)malloc(sizeof(Yazar));
    if (yeniYazar == NULL) {
        printf("Bellek ayırma hatası!\n");
        return;
    }

    // Yazar bilgilerini alıyoruz 
    printf("Yazar Adı: ");
    fgets(yeniYazar->ad, 50, stdin);
    trimNewline(yeniYazar->ad);

    printf("Yazar Soyadı: ");
    fgets(yeniYazar->soyad, 50, stdin);
    trimNewline(yeniYazar->soyad);


    int enBuyukID = 0;
    Yazar* temp = *head;
    int idAramaDevam = 1;

    while (idAramaDevam == 1) {
        if (temp == NULL) {
            idAramaDevam = 0;
        } else {
            if (temp->yazarID > enBuyukID) {
                enBuyukID = temp->yazarID;
            }
            temp = temp->next;
        }
    }

    yeniYazar->yazarID = enBuyukID + 1;
    yeniYazar->next = NULL;


    if (*head == NULL) {
        *head = yeniYazar;
    } else {
        if ((*head)->yazarID > yeniYazar->yazarID) {
            yeniYazar->next = *head;
            *head = yeniYazar;
        } else {
            Yazar* onceki = *head;
            Yazar* simdiki = (*head)->next;
            int eklemeTamamlandi = 0;

            while (eklemeTamamlandi == 0) {
                if (simdiki == NULL) {
                    
                    onceki->next = yeniYazar;
                    eklemeTamamlandi = 1;
                } else if (simdiki->yazarID > yeniYazar->yazarID) {
                    
                    yeniYazar->next = simdiki;
                    onceki->next = yeniYazar;
                    eklemeTamamlandi = 1;
                } else {
                    onceki = simdiki;
                    simdiki = simdiki->next;
                }
            }
        }
    }

    yazarDosyaKaydet(*head);
    printf("Yazar başarıyla eklendi.\n");
    printf("Eklenen yazarın ID'si: %d\n", yeniYazar->yazarID);
}

void yazarSil(Yazar** head, int yazarID, KitapYazar* kyDizi, int kySayisi) {
    
    Yazar* silinecek = *head;
    Yazar* onceki = NULL;
    int yazarBulundu = 0;
    int aramaDevam = 1;

    
    while (aramaDevam == 1) {
        if (silinecek == NULL) {
            aramaDevam = 0;
        } else if (silinecek->yazarID == yazarID) {
            yazarBulundu = 1;
            aramaDevam = 0;
        } else {
            onceki = silinecek;
            silinecek = silinecek->next;
        }
    }

    
    if (yazarBulundu == 0) {
        printf("Yazar bulunamadı!\n");
        return;
    }

    // Yazarı listeden çıkar
    if (onceki == NULL) {
        // İlk elemanı silme
        *head = silinecek->next;
    } else {
        // Aradan veya sondan silme
        onceki->next = silinecek->next;
    }

    int i;
    for (i = 0; i < kySayisi; i++) {
        if (kyDizi[i].yazarID == yazarID) {
            kyDizi[i].yazarID = -1;
        }
    }

    
    free(silinecek);

    
    yazarDosyaKaydet(*head);
    printf("Yazar başarıyla silindi.\n");
}

void yazarGuncelle(Yazar* head, int yazarID) {
    // Yazarı bulma
    Yazar* guncellenecek = head;
    int yazarBulundu = 0;
    int aramaDevam = 1;

    // Yazarı listede ara
    while (aramaDevam == 1) {
        if (guncellenecek == NULL) {
            aramaDevam = 0;
        } else if (guncellenecek->yazarID == yazarID) {
            yazarBulundu = 1;
            aramaDevam = 0;
        } else {
            guncellenecek = guncellenecek->next;
        }
    }

    // Yazar bulunamadıysa
    if (yazarBulundu == 0) {
        printf("Yazar bulunamadı!\n");
        return;
    }

    // Yeni bilgileri al
    printf("Yazarın yeni adını girin: ");
    fgets(guncellenecek->ad, 50, stdin);
    trimNewline(guncellenecek->ad);

    printf("Yazarın yeni soyadını girin: ");
    fgets(guncellenecek->soyad, 50, stdin);
    trimNewline(guncellenecek->soyad);

    // Dosyaya kaydet
    yazarDosyaKaydet(head);
    printf("Yazar bilgileri başarıyla güncellendi.\n");
}

void yazarListele(Yazar* head) {
    printf("\n=== YAZAR LİSTESİ ===\n");
    
    if (head == NULL) {
        printf("Listede hiç yazar bulunmamaktadır.\n");
        return;
    }

    Yazar* gecici = head;
    int listeDevam = 1;
    int yazarSayisi = 0;

    while (listeDevam == 1) {
        if (gecici == NULL) {
            listeDevam = 0;
        } else {
            printf("Yazar ID: %d\n", gecici->yazarID);
            printf("Ad: %s\n", gecici->ad);
            printf("Soyad: %s\n", gecici->soyad);
            printf("------------------------\n");
            
            yazarSayisi++;
            gecici = gecici->next;
        }
    }

    printf("Toplam %d yazar listelendi.\n", yazarSayisi);
}

// --- ÖĞRENCİ İŞLEMLERİ ---
void ogrenciEkle(Ogrenci** head) {
    Ogrenci* o = (Ogrenci*)malloc(sizeof(Ogrenci));
    printf("Öğrenci No (8 hane): ");
    fgets(o->ogrNo, 9, stdin);
    trimNewline(o->ogrNo);
    clearInputBuffer();
    printf("Ad: ");
    fgets(o->ad, 50, stdin);
    trimNewline(o->ad);
    printf("Soyad: ");
    fgets(o->soyad, 50, stdin);
    trimNewline(o->soyad);
    o->puan = 100;
    o->next = NULL; o->prev = NULL;


    if (!*head) *head = o;
    else {
        Ogrenci* tmp = *head;
        while (tmp->next) tmp = tmp->next;
        tmp->next = o;
        o->prev = tmp;
    }
    ogrenciDosyaKaydet(*head);
    printf("Öğrenci eklendi.\n");
}
void ogrenciSil(Ogrenci** head, char* ogrNo) {
    Ogrenci* tmp = *head;
    while (tmp && strcmp(tmp->ogrNo, ogrNo) != 0) tmp = tmp->next;
    if (!tmp) { printf("Öğrenci bulunamadı.\n"); return; }
    if (tmp->prev) tmp->prev->next = tmp->next;
    else *head = tmp->next;
    if (tmp->next) tmp->next->prev = tmp->prev;
    free(tmp);
    ogrenciDosyaKaydet(*head);
    printf("Öğrenci silindi.\n");
}
void ogrenciGuncelle(Ogrenci* head, char* ogrNo) {
    Ogrenci* tmp = head;
    while (tmp && strcmp(tmp->ogrNo, ogrNo) != 0) tmp = tmp->next;
    if (!tmp) { printf("Öğrenci bulunamadı.\n"); return; }
    printf("Yeni Ad: "); fgets(tmp->ad, 50, stdin); trimNewline(tmp->ad);
    printf("Yeni Soyad: "); fgets(tmp->soyad, 50, stdin); trimNewline(tmp->soyad);
    ogrenciDosyaKaydet(head);
    printf("Öğrenci güncellendi.\n");
}
void ogrenciListele(Ogrenci* head) {
    printf("\n--- Öğrenciler ---\n");
    for (Ogrenci* o = head; o; o = o->next)
        printf("No: %s, Ad: %s, Soyad: %s, Puan: %d\n", o->ogrNo, o->ad, o->soyad, o->puan);
}

// --- KİTAP İŞLEMLERİ ---
void kitapEkle(Kitap** head) {
    Kitap* k = (Kitap*)malloc(sizeof(Kitap));
    printf("Kitap Adı: "); fgets(k->ad, 100, stdin); trimNewline(k->ad);
    printf("ISBN (13 hane): "); fgets(k->ISBN, 14, stdin); trimNewline(k->ISBN);
    printf("Adet: "); scanf("%d", &k->adet); clearInputBuffer();
    k->ornekler = NULL; k->next = NULL;
    // Kitap örnekleri oluştur
    int i;
    for (i = 1; i <= k->adet; i++) {
        KitapOrnek* o = (KitapOrnek*)malloc(sizeof(KitapOrnek));
        sprintf(o->etiketNo, "%s_%d", k->ISBN, i);
        strcpy(o->durum, "Rafta");
        o->next = k->ornekler;
        k->ornekler = o;
    }
    // Sona ekle
    if (!*head) *head = k;
    else {
        Kitap* tmp = *head;
        while (tmp->next) tmp = tmp->next;
        tmp->next = k;
    }
    kitapDosyaKaydet(*head);
    kitapOrnekDosyaKaydet(*head);
    printf("Kitap eklendi.\n");
}
void kitapSil(Kitap** head, char* ISBN) {
    Kitap* tmp = *head, *prev = NULL;
    while (tmp && strcmp(tmp->ISBN, ISBN) != 0) { prev = tmp; tmp = tmp->next; }
    if (!tmp) { printf("Kitap bulunamadı.\n"); return; }
    if (!prev) *head = tmp->next;
    else prev->next = tmp->next;
    // Kitap örneklerini sil
    KitapOrnek* o = tmp->ornekler;
    while (o) { KitapOrnek* del = o; o = o->next; free(del); }
    free(tmp);
    kitapDosyaKaydet(*head);
    kitapOrnekDosyaKaydet(*head);
    printf("Kitap silindi.\n");
}
void kitapGuncelle(Kitap* head, char* ISBN) {
    Kitap* tmp = head;
    while (tmp && strcmp(tmp->ISBN, ISBN) != 0) tmp = tmp->next;
    if (!tmp) { printf("Kitap bulunamadı.\n"); return; }
    printf("Yeni Ad: "); fgets(tmp->ad, 100, stdin); trimNewline(tmp->ad);
    kitapDosyaKaydet(head);
    printf("Kitap güncellendi.\n");
}
void kitapListele(Kitap* head) {
    printf("\n--- Kitaplar ---\n");
    for (Kitap* k = head; k; k = k->next) {
        printf("Ad: %s, ISBN: %s, Adet: %d\n", k->ad, k->ISBN, k->adet);
        for (KitapOrnek* o = k->ornekler; o; o = o->next)
            printf("  Etiket: %s, Durum: %s\n", o->etiketNo, o->durum);
    }
}

// --- KİTAP-YAZAR EŞLEŞTİRME ---
void kitapYazarEslestir(KitapYazar** dizi, int* size, char* ISBN, int yazarID) {
    *dizi = (KitapYazar*)realloc(*dizi, (*size+1)*sizeof(KitapYazar));
    strcpy((*dizi)[*size].ISBN, ISBN);
    (*dizi)[*size].yazarID = yazarID;
    (*size)++;
    kitapYazarKaydet(*dizi, *size);
    printf("Eşleştirme yapıldı.\n");
}
void kitapYazarGuncelle(KitapYazar* dizi, int size, char* ISBN, int eskiYazarID, int yeniYazarID) {
    int i;
    for (i = 0; i < size; i++)
        if (strcmp(dizi[i].ISBN, ISBN) == 0 && dizi[i].yazarID == eskiYazarID)
            dizi[i].yazarID = yeniYazarID;
    kitapYazarKaydet(dizi, size);
    printf("Güncellendi.\n");
}

// --- ÖDÜNÇ İŞLEMLERİ ---
void kitapOduncVer(Kitap* kitaplar, OduncIslem** dizi, int* size, char* etiketNo, char* ogrNo) {
    // Kitabı bul
    Kitap* k = kitaplar;
    KitapOrnek* o = NULL;
    int kitapBulundu = 0;
    
    while (k && !kitapBulundu) {
        o = k->ornekler;
        while (o && !kitapBulundu) {
            if (strcmp(o->etiketNo, etiketNo) == 0) {
                kitapBulundu = 1;
                break;
            }
            o = o->next;
        }
        if (!kitapBulundu) k = k->next;
    }
    
    if (!kitapBulundu) {
        printf("Kitap bulunamadı!\n");
        return;
    }
    
    if (strcmp(o->durum, "Rafta") != 0) {
        printf("Kitap zaten ödünç verilmiş!\n");
        return;
    }
    
    
    *dizi = (OduncIslem*)realloc(*dizi, (*size+1)*sizeof(OduncIslem));
    strcpy((*dizi)[*size].etiketNo, etiketNo);
    strcpy((*dizi)[*size].ogrNo, ogrNo);
    (*dizi)[*size].islemTuru = 0; // 0: Ödünç
    
    
    time_t t = time(NULL);
    struct tm* tm = localtime(&t);
    sprintf((*dizi)[*size].tarih, "%02d.%02d.%d", tm->tm_mday, tm->tm_mon+1, tm->tm_year+1900);
    
    
    strcpy(o->durum, ogrNo);
    
    
    kitapOrnekDosyaKaydet(kitaplar);
    oduncKaydet(*dizi, *size+1);
    (*size)++;
    
    printf("Kitap başarıyla ödünç verildi.\n");
}

void kitapTeslimAl(Kitap* kitaplar, OduncIslem** dizi, int* size, char* etiketNo) {
    // Kitabı bul
    Kitap* k = kitaplar;
    KitapOrnek* o = NULL;
    int kitapBulundu = 0;
    
    while (k && !kitapBulundu) {
        o = k->ornekler;
        while (o && !kitapBulundu) {
            if (strcmp(o->etiketNo, etiketNo) == 0) {
                kitapBulundu = 1;
                break;
            }
            o = o->next;
        }
        if (!kitapBulundu) k = k->next;
    }
    
    if (!kitapBulundu) {
        printf("Kitap bulunamadı!\n");
        return;
    }
    
    if (strcmp(o->durum, "Rafta") == 0) {
        printf("Kitap zaten rafta!\n");
        return;
    }
    
    // Ödünç işlemini kaydet
    *dizi = (OduncIslem*)realloc(*dizi, (*size+1)*sizeof(OduncIslem));
    strcpy((*dizi)[*size].etiketNo, etiketNo);
    strcpy((*dizi)[*size].ogrNo, o->durum); // Önceki öğrenci numarası
    (*dizi)[*size].islemTuru = 1; // 1: Teslim
    
    
    time_t t = time(NULL);
    struct tm* tm = localtime(&t);
    sprintf((*dizi)[*size].tarih, "%02d.%02d.%d", tm->tm_mday, tm->tm_mon+1, tm->tm_year+1900);
    
    
    strcpy(o->durum, "Rafta");
    
    kitapOrnekDosyaKaydet(kitaplar);
    oduncKaydet(*dizi, *size+1);
    (*size)++;
    
    printf("Kitap başarıyla teslim alındı.\n");
}

void oduncListele(OduncIslem* dizi, int size) {
    printf("\n=== ÖDÜNÇ LİSTESİ ===\n");
    if (size == 0) {
        printf("Henüz ödünç işlemi yapılmamış.\n");
        return;
    }
    
    int i;
    for (i = 0; i < size; i++) {
        printf("Etiket No: %s\n", dizi[i].etiketNo);
        printf("Öğrenci No: %s\n", dizi[i].ogrNo);
        printf("İşlem: %s\n", dizi[i].islemTuru == 0 ? "Ödünç Verildi" : "Teslim Alındı");
        printf("Tarih: %s\n", dizi[i].tarih);
        printf("------------------------\n");
    }
}

void anaMenu() {
    Yazar* yazarHead = NULL;
    Ogrenci* ogrHead = NULL;
    Kitap* kitapHead = NULL;
    KitapYazar* kyDizi = NULL;
    OduncIslem* oduncDizi = NULL;
    int kySayisi = 0;
    int oduncSayisi = 0;

    printf("Dosyalar yükleniyor...\n");
    yazarDosyaYukle(&yazarHead);
    ogrenciDosyaYukle(&ogrHead);
    kitapDosyaYukle(&kitapHead);
    kitapOrnekDosyaYukle(kitapHead);
    kitapYazarYukle(&kyDizi, &kySayisi);
    oduncYukle(&oduncDizi, &oduncSayisi);
    printf("Dosyalar yüklendi.\n");

    int secim;
    int programDevam = 1;

    while (programDevam == 1) {
        printf("\n=== KÜTÜPHANE OTOMASYONU ===\n");
        printf("1. Öğrenci İşlemleri\n");
        printf("2. Kitap İşlemleri\n");
        printf("3. Yazar İşlemleri\n");
        printf("4. Ödünç İşlemleri\n");
        printf("0. Çıkış\n");
        printf("Seçiminiz: ");
        
        if (scanf("%d", &secim) != 1) {
            printf("Geçersiz giriş! Lütfen bir sayı girin.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        if (secim == 0) {
            programDevam = 0;
        } else if (secim == 1) {
            int ogrSecim;
            int ogrDevam = 1;
            
            while (ogrDevam == 1) {
                printf("\n=== ÖĞRENCİ İŞLEMLERİ ===\n");
                printf("1. Öğrenci Ekle\n");
                printf("2. Öğrenci Sil\n");
                printf("3. Öğrenci Güncelle\n");
                printf("4. Öğrencileri Listele\n");
                printf("0. Ana Menüye Dön\n");
                printf("Seçiminiz: ");
                
                if (scanf("%d", &ogrSecim) != 1) {
                    printf("Geçersiz giriş! Lütfen bir sayı girin.\n");
                    clearInputBuffer();
                    continue;
                }
                clearInputBuffer();

                if (ogrSecim == 0) {
                    ogrDevam = 0;
                } else if (ogrSecim == 1) {
                    ogrenciEkle(&ogrHead);
                } else if (ogrSecim == 2) {
                    char no[9];
                    printf("Silinecek Öğrenci No: ");
                    fgets(no, 9, stdin);
                    trimNewline(no);
                    clearInputBuffer();
                    ogrenciSil(&ogrHead, no);
                } else if (ogrSecim == 3) {
                    char no[9];
                    printf("Güncellenecek Öğrenci No: ");
                    fgets(no, 9, stdin);
                    trimNewline(no);
                    clearInputBuffer();
                    ogrenciGuncelle(ogrHead, no);
                } else if (ogrSecim == 4) {
                    ogrenciListele(ogrHead);
                } else {
                    printf("Geçersiz seçim!\n");
                }
                
                pause();
            }
        } else if (secim == 2) {
            
            int kitapSecim;
            int kitapDevam = 1;
            
            while (kitapDevam == 1) {
                printf("\n=== KİTAP İŞLEMLERİ ===\n");
                printf("1. Kitap Ekle\n");
                printf("2. Kitap Sil\n");
                printf("3. Kitap Güncelle\n");
                printf("4. Kitapları Listele\n");
                printf("5. Kitap-Yazar Eşleştir\n");
                printf("0. Ana Menüye Dön\n");
                printf("Seçiminiz: ");
                
                if (scanf("%d", &kitapSecim) != 1) {
                    printf("Geçersiz giriş! Lütfen bir sayı girin.\n");
                    clearInputBuffer();
                    continue;
                }
                clearInputBuffer();

                if (kitapSecim == 0) {
                    kitapDevam = 0;
                } else if (kitapSecim == 1) {
                    kitapEkle(&kitapHead);
                } else if (kitapSecim == 2) {
                    char silinecekISBN[14];
                    printf("Silinecek kitabın ISBN'ini girin: ");
                    fgets(silinecekISBN, 14, stdin);
                    trimNewline(silinecekISBN);
                    clearInputBuffer();
                    kitapSil(&kitapHead, silinecekISBN);
                } else if (kitapSecim == 3) {
                    char guncellenecekISBN[14];
                    printf("Güncellenecek kitabın ISBN'ini girin: ");
                    fgets(guncellenecekISBN, 14, stdin);
                    trimNewline(guncellenecekISBN);
                    clearInputBuffer();
                    kitapGuncelle(kitapHead, guncellenecekISBN);
                } else if (kitapSecim == 4) {
                    kitapListele(kitapHead);
                } else if (kitapSecim == 5) {
                    char ISBN[14];
                    int yazarID;
                    printf("Kitap ISBN: ");
                    fgets(ISBN, 14, stdin);
                    trimNewline(ISBN);
                    clearInputBuffer();
                    printf("Yazar ID: ");
                    scanf("%d", &yazarID);
                    clearInputBuffer();
                    kitapYazarEslestir(&kyDizi, &kySayisi, ISBN, yazarID);
                } else {
                    printf("Geçersiz seçim!\n");
                }
                
                pause();
            }
        } else if (secim == 3) {
            int yazarSecim;
            int yazarDevam = 1;
            
            while (yazarDevam == 1) {
                printf("\n=== YAZAR İŞLEMLERİ ===\n");
                printf("1. Yazar Ekle\n");
                printf("2. Yazar Sil\n");
                printf("3. Yazar Güncelle\n");
                printf("4. Yazarları Listele\n");
                printf("0. Ana Menüye Dön\n");
                printf("Seçiminiz: ");
                
                if (scanf("%d", &yazarSecim) != 1) {
                    printf("Geçersiz giriş! Lütfen bir sayı girin.\n");
                    clearInputBuffer();
                    continue;
                }
                clearInputBuffer();

                if (yazarSecim == 0) {
                    yazarDevam = 0;
                } else if (yazarSecim == 1) {
                    yazarEkle(&yazarHead);
                } else if (yazarSecim == 2) {
                    int silinecekID;
                    printf("Silinecek yazarın ID'sini girin: ");
                    scanf("%d", &silinecekID);
                    clearInputBuffer();
                    yazarSil(&yazarHead, silinecekID, kyDizi, kySayisi);
                } else if (yazarSecim == 3) {
                    int guncellenecekID;
                    printf("Güncellenecek yazarın ID'sini girin: ");
                    scanf("%d", &guncellenecekID);
                    clearInputBuffer();
                    yazarGuncelle(yazarHead, guncellenecekID);
                } else if (yazarSecim == 4) {
                    yazarListele(yazarHead);
                } else {
                    printf("Geçersiz seçim!\n");
                }
                
                pause();
            }
        } else if (secim == 4) {
            int oduncSecim;
            int oduncDevam = 1;
            
            while (oduncDevam == 1) {
                printf("\n=== ÖDÜNÇ İŞLEMLERİ ===\n");
                printf("1. Kitap Ödünç Ver\n");
                printf("2. Kitap Teslim Al\n");
                printf("3. Ödünç Listesi\n");
                printf("0. Ana Menüye Dön\n");
                printf("Seçiminiz: ");
                
                if (scanf("%d", &oduncSecim) != 1) {
                    printf("Geçersiz giriş! Lütfen bir sayı girin.\n");
                    clearInputBuffer();
                    continue;
                }
                clearInputBuffer();

                if (oduncSecim == 0) {
                    oduncDevam = 0;
                } else if (oduncSecim == 1) {
                    char etiketNo[20];
                    char ogrNo[9];
                    printf("Ödünç verilecek kitabın etiket numarası: ");
                    fgets(etiketNo, 20, stdin);
                    trimNewline(etiketNo);
                    clearInputBuffer();
                    printf("Öğrenci numarası: ");
                    fgets(ogrNo, 9, stdin);
                    trimNewline(ogrNo);
                    clearInputBuffer();
                    kitapOduncVer(kitapHead, &oduncDizi, &oduncSayisi, etiketNo, ogrNo);
                } else if (oduncSecim == 2) {
                    char etiketNo[20];
                    printf("Teslim alınacak kitabın etiket numarası: ");
                    fgets(etiketNo, 20, stdin);
                    trimNewline(etiketNo);
                    clearInputBuffer();
                    kitapTeslimAl(kitapHead, &oduncDizi, &oduncSayisi, etiketNo);
                } else if (oduncSecim == 3) {
                    oduncListele(oduncDizi, oduncSayisi);
                } else {
                    printf("Geçersiz seçim!\n");
                }
                
                pause();
            }
        } else {
            printf("Geçersiz seçim! Lütfen 0-4 arası bir sayı girin.\n");
        }
    }

    // free işlemlerini yapalım kapanırken
    printf("\nProgram kapatılıyor...\n");
    printf("Bellek temizleniyor...\n");
    
    while (yazarHead != NULL) {
        Yazar* silinecek = yazarHead;
        yazarHead = yazarHead->next;
        free(silinecek);
    }

    while (ogrHead != NULL) {
        Ogrenci* silinecek = ogrHead;
        ogrHead = ogrHead->next;
        free(silinecek);
    }

    
    while (kitapHead != NULL) {
        Kitap* silinecek = kitapHead;
        kitapHead = kitapHead->next;
        
        
        while (silinecek->ornekler != NULL) {
            KitapOrnek* ornekSilinecek = silinecek->ornekler;
            silinecek->ornekler = silinecek->ornekler->next;
            free(ornekSilinecek);
        }
        free(silinecek);
    }

    free(kyDizi);
    free(oduncDizi);
    printf("Program kapatıldı.\n");
}

int main() {
    anaMenu();
    return 0;
}