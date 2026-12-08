#include <iostream>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <clocale>
#include <iomanip>
using namespace std;
using namespace std::chrono;
void rastgeleDiziOlustur(int dizi[], int n) {
    for (int i = 0; i < n; i++) {
        dizi[i] = (rand() * rand()) % 1000000;
    }
}
void diziKopyala(int kaynak[], int hedef[], int n) {
    for (int i = 0; i < n; i++) {
        hedef[i] = kaynak[i];
    }
}
void bubbleSort(int dizi[], int n) {
    for (int i = 0; i < n - 1; i++) {
        bool degisimOlduMu = false;
        int sinir = n - i - 1;
        for (int j = 0; j < sinir; j++) {
            if (dizi[j] > dizi[j + 1]) {
                int gecici = dizi[j];
                dizi[j] = dizi[j + 1];
                dizi[j + 1] = gecici;
                degisimOlduMu = true;
            }
        }
        if (!degisimOlduMu) break;
    }
}
void selectionSort(int dizi[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIndis = i;
        for (int j = i + 1; j < n; j++) {
            if (dizi[j] < dizi[minIndis]) {
                minIndis = j;
            }
        }
        if (minIndis != i) {
            int gecici = dizi[i];
            dizi[i] = dizi[minIndis];
            dizi[minIndis] = gecici;
        }
    }
}
void insertionSort(int dizi[], int n) {
    for (int i = 1; i < n; i++) {
        int anahtar = dizi[i];
        int j = i - 1;

        while (j >= 0 && dizi[j] > anahtar) {
            dizi[j + 1] = dizi[j];
            j = j - 1;
        }
        dizi[j + 1] = anahtar;
    }
}
void quickSort(int dizi[], int sol, int sag) {
    int i = sol, j = sag;
    int pivot = dizi[sol + (sag - sol) / 2];
    while (i <= j) {
        while (dizi[i] < pivot) i++;
        while (dizi[j] > pivot) j--;
        if (i <= j) {
            int gecici = dizi[i];
            dizi[i] = dizi[j];
            dizi[j] = gecici;
            i++;
            j--;
        }
    }
    if (sol < j) quickSort(dizi, sol, j);
    if (i < sag) quickSort(dizi, i, sag);
}
int main() {
    setlocale(LC_ALL, "Turkish");
    srand((unsigned int)time(0));
    int boyutlar[] = { 1000, 10000, 100000 };
    int testSayisi = 3;
    cout << "          SIRALAMA ALGORİTMALARI PERFORMANS ANALİZİ (C++)            " << endl;
    for (int b = 0; b < testSayisi; b++) {
        int n = boyutlar[b];
        int* anaDizi = new int[n];
        int* testDizisi = new int[n];
        rastgeleDiziOlustur(anaDizi, n);
        cout << " DİZİ BOYUTU: " << n << " Eleman" << endl;
        cout << left << setw(25) << "Algoritma"
            << setw(20) << "Süre (Milisaniye)"
            << setw(15) << "Süre (Saniye)" << endl;
        diziKopyala(anaDizi, testDizisi, n);
        cout << left << setw(25) << "1. Bubble Sort" << "Hesaplanıyor... (100.000'de ~15-30 sn sürer)" << flush;
        auto baslangic = high_resolution_clock::now();
        bubbleSort(testDizisi, n);
        auto bitis = high_resolution_clock::now();
        double sureMs = duration<double, milli>(bitis - baslangic).count();
        cout << "\r" << left << setw(25) << "1. Bubble Sort"
            << fixed << setprecision(3) << setw(20) << sureMs
            << setprecision(4) << setw(10) << (sureMs / 1000.0) << " sn            " << endl;
        diziKopyala(anaDizi, testDizisi, n);
        cout << left << setw(25) << "2. Selection Sort" << "Hesaplanıyor... (100.000'de ~5-15 sn sürer)" << flush;
        baslangic = high_resolution_clock::now();
        selectionSort(testDizisi, n);
        bitis = high_resolution_clock::now();
        sureMs = duration<double, milli>(bitis - baslangic).count();
        cout << "\r" << left << setw(25) << "2. Selection Sort"
            << fixed << setprecision(3) << setw(20) << sureMs
            << setprecision(4) << setw(10) << (sureMs / 1000.0) << " sn            " << endl;
        diziKopyala(anaDizi, testDizisi, n);
        cout << left << setw(25) << "3. Insertion Sort" << "Hesaplanıyor... (100.000'de ~3-8 sn sürer)" << flush;
        baslangic = high_resolution_clock::now();
        insertionSort(testDizisi, n);
        bitis = high_resolution_clock::now();
        sureMs = duration<double, milli>(bitis - baslangic).count();
        cout << "\r" << left << setw(25) << "3. Insertion Sort"
            << fixed << setprecision(3) << setw(20) << sureMs
            << setprecision(4) << setw(10) << (sureMs / 1000.0) << " sn            " << endl;
        diziKopyala(anaDizi, testDizisi, n);
        cout << left << setw(25) << "4. Quick Sort" << "Hesaplanıyor..." << flush;
        baslangic = high_resolution_clock::now();
        quickSort(testDizisi, 0, n - 1);
        bitis = high_resolution_clock::now();
        sureMs = duration<double, milli>(bitis - baslangic).count();
        cout << "\r" << left << setw(25) << "4. Quick Sort"
            << fixed << setprecision(3) << setw(20) << sureMs
            << setprecision(4) << setw(10) << (sureMs / 1000.0) << " sn            " << endl;
        cout << endl;
        delete[] anaDizi;
        delete[] testDizisi;
    }
    cout << "Tüm analizler başarıyla tamamlandı! Çıkmak için Enter'a basın..." << endl;
    cin.get();
    return 0;
}
