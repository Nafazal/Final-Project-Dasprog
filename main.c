#include <ctype.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define maks_barang 100
#define panjang_kelompok 20
#define panjang_nama 100
#define panjang_deskripsi 200
#define nama_file_data "data_inventory.txt"

struct barang {
    char kelompok[panjang_kelompok];
    char nama[panjang_nama];
    char deskripsi[panjang_deskripsi];
    int harga;
};

const char *daftar_kelompok[5] = {
    "baju",
    "diapers",
    "maternity",
    "mainan",
    "asesories"
};

void bersihkan_layar(void) {
    system("cls");
}

void jeda_layar(void) {
    printf("\nTekan tombol apa saja untuk kembali ke menu...");
    _getch();
}

void hapus_baris_baru(char teks[]) {
    int panjang = (int)strlen(teks);
    while (panjang > 0 && (teks[panjang - 1] == '\n' || teks[panjang - 1] == '\r')) {
        teks[panjang - 1] = '\0';
        panjang--;
    }
}

void baca_teks(const char pesan[], char hasil[], int ukuran) {
    while (1) {
        printf("%s", pesan);
        if (fgets(hasil, ukuran, stdin) == NULL) {
            hasil[0] = '\0';
            return;
        }
        hapus_baris_baru(hasil);

        /* Cek apakah teks kosong atau hanya berisi spasi */
        int hanya_spasi = 1;
        int ada_pemisah = 0;
        for (int i = 0; hasil[i] != '\0'; i++) {
            if (!isspace((unsigned char)hasil[i])) {
                hanya_spasi = 0;
            }
            if (hasil[i] == '|') {
                ada_pemisah = 1;
            }
        }

        if (hanya_spasi) {
            printf("Input tidak boleh kosong. Silakan coba lagi.\n");
        } else if (ada_pemisah) {
            printf("Karakter '|' tidak diperbolehkan. Silakan coba lagi.\n");
        } else {
            return;
        }
    }
}

int baca_angka(const char pesan[], int nilai_minimum, int nilai_maksimum) {
    char penampung[64];
    char *akhir;
    long nilai;

    while (1) {
        printf("%s", pesan);
        if (fgets(penampung, sizeof(penampung), stdin) == NULL) {
            return nilai_minimum;
        }
        hapus_baris_baru(penampung);

        if (penampung[0] == '\0') {
            printf("Input tidak boleh kosong. Masukkan angka.\n");
            continue;
        }

        nilai = strtol(penampung, &akhir, 10);
        while (*akhir != '\0' && isspace((unsigned char)*akhir)) {
            akhir++;
        }

        if (*akhir != '\0') {
            printf("Input harus berupa angka yang valid.\n");
        } else if (nilai < nilai_minimum || nilai > nilai_maksimum) {
            printf("Angka harus di antara %d sampai %d.\n", nilai_minimum, nilai_maksimum);
        } else {
            return (int)nilai;
        }
    }
}

void muat_data(struct barang daftar_barang[], int *jumlah_barang) {
    FILE *berkas = fopen(nama_file_data, "r");
    char baris[400];

    *jumlah_barang = 0;
    if (berkas == NULL) {
        return;
    }

    while (*jumlah_barang < maks_barang && fgets(baris, sizeof(baris), berkas) != NULL) {
        hapus_baris_baru(baris);
        if (baris[0] == '\0') {
            continue;
        }

        struct barang barang_baru;
        int jumlah_terbaca = scanf(
            baris,
            "%19[^|]|%99[^|]|%199[^|]|%d",
            barang_baru.kelompok,
            barang_baru.nama,
            barang_baru.deskripsi,
            &barang_baru.harga
        );

        if (jumlah_terbaca == 4) {
            daftar_barang[*jumlah_barang] = barang_baru;
            (*jumlah_barang)++;
        }
    }

    fclose(berkas);
}

void simpan_data(struct barang daftar_barang[], int jumlah_barang) {
    FILE *berkas = fopen(nama_file_data, "w");
    if (berkas == NULL) {
        printf("Gagal membuka file %s untuk menyimpan data!\n", nama_file_data);
        return;
    }

    for (int i = 0; i < jumlah_barang; i++) {
        fprintf(
            berkas,
            "%s|%s|%s|%d\n",
            daftar_barang[i].kelompok,
            daftar_barang[i].nama,
            daftar_barang[i].deskripsi,
            daftar_barang[i].harga
        );
    }

    fclose(berkas);
}

void pilih_kelompok(char hasil_kelompok[]) {
    printf("\nPilih kelompok menu:\n");
    for (int i = 0; i < 5; i++) {
        printf("  %d. %s\n", i + 1, daftar_kelompok[i]);
    }
    int pilihan = baca_angka("Masukkan nomor kelompok (1-5): ", 1, 5);
    strcpy(hasil_kelompok, daftar_kelompok[pilihan - 1]);
}

void tampilkan_daftar_ringkas(struct barang daftar_barang[], int jumlah_barang) {
    printf("\nDaftar Data Inventory:\n");
    printf("------------------------------------------------------------------------\n");
    for (int i = 0; i < jumlah_barang; i++) {
        printf(
            "%2d. [%-9s] %-22s | Rp %-8d | %s\n",
            i + 1,
            daftar_barang[i].kelompok,
            daftar_barang[i].nama,
            daftar_barang[i].harga,
            daftar_barang[i].deskripsi
        );
    }
    printf("------------------------------------------------------------------------\n");
}

void tambah_data(struct barang daftar_barang[], int *jumlah_barang) {
    bersihkan_layar();
    printf("==================================================\n");
    printf("                   TAMBAH DATA\n");
    printf("==================================================\n");

    if (*jumlah_barang >= maks_barang) {
        printf("Kapasitas penyimpanan penuh (maksimal %d item).\n", maks_barang);
        jeda_layar();
        return;
    }

    struct barang barang_baru;
    pilih_kelompok(barang_baru.kelompok);
    baca_teks("Masukkan nama menu      : ", barang_baru.nama, panjang_nama);
    baca_teks("Masukkan deskripsi menu : ", barang_baru.deskripsi, panjang_deskripsi);
    barang_baru.harga = baca_angka("Masukkan harga (Rp)     : ", 0, 100000000);

    daftar_barang[*jumlah_barang] = barang_baru;
    (*jumlah_barang)++;
    simpan_data(daftar_barang, *jumlah_barang);

    printf("\nData berhasil ditambahkan dan disimpan ke %s!\n", nama_file_data);
    jeda_layar();
}

void ubah_data(struct barang daftar_barang[], int jumlah_barang) {
    bersihkan_layar();
    printf("==================================================\n");
    printf("                    UBAH DATA\n");
    printf("==================================================\n");

    if (jumlah_barang == 0) {
        printf("Belum ada data untuk diubah.\n");
        jeda_layar();
        return;
    }

    tampilkan_daftar_ringkas(daftar_barang, jumlah_barang);
    int nomor = baca_angka("Pilih nomor menu yang ingin diubah (0 untuk batal): ", 0, jumlah_barang);
    if (nomor == 0) {
        return;
    }

    int indeks = nomor - 1;
    printf("\nData saat ini:\n");
    printf("  Kelompok  : %s\n", daftar_barang[indeks].kelompok);
    printf("  Nama      : %s\n", daftar_barang[indeks].nama);
    printf("  Deskripsi : %s\n", daftar_barang[indeks].deskripsi);
    printf("  Harga     : Rp %d\n", daftar_barang[indeks].harga);

    printf("\nPilih bagian yang ingin diubah:\n");
    printf("  1. Nama menu\n");
    printf("  2. Deskripsi menu\n");
    printf("  3. Harga\n");
    printf("  4. Kelompok menu\n");
    printf("  5. Ubah semua\n");
    printf("  0. Batal\n");

    int pilihan = baca_angka("Pilihan Anda (0-5): ", 0, 5);
    if (pilihan == 0) {
        printf("\nPerubahan dibatalkan.\n");
        jeda_layar();
        return;
    }

    if (pilihan == 1 || pilihan == 5) {
        baca_teks("Masukkan nama menu baru      : ", daftar_barang[indeks].nama, panjang_nama);
    }
    if (pilihan == 2 || pilihan == 5) {
        baca_teks("Masukkan deskripsi menu baru : ", daftar_barang[indeks].deskripsi, panjang_deskripsi);
    }
    if (pilihan == 3 || pilihan == 5) {
        daftar_barang[indeks].harga = baca_angka("Masukkan harga baru (Rp)     : ", 0, 100000000);
    }
    if (pilihan == 4 || pilihan == 5) {
        pilih_kelompok(daftar_barang[indeks].kelompok);
    }

    simpan_data(daftar_barang, jumlah_barang);
    printf("\nData berhasil diubah dan disimpan!\n");
    jeda_layar();
}

void hapus_data(struct barang daftar_barang[], int *jumlah_barang) {
    bersihkan_layar();
    printf("==================================================\n");
    printf("                    HAPUS DATA\n");
    printf("==================================================\n");

    if (*jumlah_barang == 0) {
        printf("Belum ada data untuk dihapus.\n");
        jeda_layar();
        return;
    }

    tampilkan_daftar_ringkas(daftar_barang, *jumlah_barang);
    int nomor = baca_angka("Pilih nomor menu yang ingin dihapus (0 untuk batal): ", 0, *jumlah_barang);
    if (nomor == 0) {
        return;
    }

    int indeks = nomor - 1;
    char konfirmasi[16];
    printf("\nAnda akan menghapus: [%s] %s (Rp %d)\n",
           daftar_barang[indeks].kelompok,
           daftar_barang[indeks].nama,
           daftar_barang[indeks].harga);
    baca_teks("Yakin ingin menghapus data ini? (y/t): ", konfirmasi, sizeof(konfirmasi));

    if (tolower((unsigned char)konfirmasi[0]) == 'y') {
        for (int i = indeks; i < *jumlah_barang - 1; i++) {
            daftar_barang[i] = daftar_barang[i + 1];
        }
        (*jumlah_barang)--;
        simpan_data(daftar_barang, *jumlah_barang);
        printf("\nData berhasil dihapus!\n");
    } else {
        printf("\nPenghapusan dibatalkan.\n");
    }

    jeda_layar();
}

void tampilkan_data(struct barang daftar_barang[], int jumlah_barang) {
    bersihkan_layar();
    printf("==================================================\n");
    printf("       DAFTAR MENU TOKO PERLENGKAPAN BAYI\n");
    printf("==================================================\n");

    if (jumlah_barang == 0) {
        printf("\nBelum ada data inventory yang tersimpan.\n");
        jeda_layar();
        return;
    }

    for (int indeks_kelompok = 0; indeks_kelompok < 5; indeks_kelompok++) {
        printf("\n[ Kelompok: %s ]\n", daftar_kelompok[indeks_kelompok]);
        printf("------------------------------------------------------------------------\n");

        int nomor_urut = 0;
        for (int i = 0; i < jumlah_barang; i++) {
            if (strcmp(daftar_barang[i].kelompok, daftar_kelompok[indeks_kelompok]) == 0) {
                nomor_urut++;
                printf(
                    "  %2d. %-24s | Rp %-8d | %s\n",
                    nomor_urut,
                    daftar_barang[i].nama,
                    daftar_barang[i].harga,
                    daftar_barang[i].deskripsi
                );
            }
        }

        if (nomor_urut == 0) {
            printf("  (Belum ada menu pada kelompok ini)\n");
        }
    }

    printf("\n------------------------------------------------------------------------\n");
    printf("Total keseluruhan item: %d\n", jumlah_barang);
    jeda_layar();
}

int pilih_menu_utama(void) {
    const char *daftar_menu[5] = {
        "(T)ambah Data",
        "(U)bah Data",
        "(H)apus Data",
        "Tampi(l)kan Data",
        "(K)eluar"
    };
    int sorotan = 0;

    while (1) {
        bersihkan_layar();
        printf("==================================================\n");
        printf("    INVENTORY TOKO PERLENGKAPAN BAYI\n");
        printf("==================================================\n");
        printf("Navigasi: Panah Atas/Bawah + Enter, atau huruf (T/U/H/L/K)\n\n");

        for (int i = 0; i < 5; i++) {
            if (i == sorotan) {
                printf("  >> %s <<\n", daftar_menu[i]);
            } else {
                printf("     %s\n", daftar_menu[i]);
            }
        }

        int tombol = _getch();
        if (tombol == 0 || tombol == 224) {
            int tombol_lanjutan = _getch();
            if (tombol_lanjutan == 72) {
                sorotan = (sorotan - 1 + 5) % 5;
            } else if (tombol_lanjutan == 80) {
                sorotan = (sorotan + 1) % 5;
            }
        } else if (tombol == 13) {
            return sorotan;
        } else {
            char huruf = (char)tolower(tombol);
            if (huruf == 't') {
                return 0;
            } else if (huruf == 'u') {
                return 1;
            } else if (huruf == 'h') {
                return 2;
            } else if (huruf == 'l') {
                return 3;
            } else if (huruf == 'k') {
                return 4;
            }
        }
    }
}

int main(void) {
    struct barang daftar_barang[maks_barang];
    int jumlah_barang = 0;
    int sedang_berjalan = 1;

    muat_data(daftar_barang, &jumlah_barang);

    while (sedang_berjalan) {
        int pilihan = pilih_menu_utama();

        switch (pilihan) {
            case 0:
                tambah_data(daftar_barang, &jumlah_barang);
                break;
            case 1:
                ubah_data(daftar_barang, jumlah_barang);
                break;
            case 2:
                hapus_data(daftar_barang, &jumlah_barang);
                break;
            case 3:
                tampilkan_data(daftar_barang, jumlah_barang);
                break;
            case 4:
                bersihkan_layar();
                printf("Terima kasih telah menggunakan aplikasi inventory!\n");
                sedang_berjalan = 0;
                break;
        }
    }

    return 0;
}
