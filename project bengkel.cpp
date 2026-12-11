#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cstdlib>
using namespace std;

struct pelanggan {
    int id;
    string nama;
    string noHP;
    string platNomor;
    string merek;
    string keluhan;
    string diagnosa;
    string tanggalMasuk;
    string tanggalKeluar;
    string status;
    float totalBiaya;
};

pelanggan data[100];
int jumlah = 0;



string ambilData(string baris, int urutan) {
    int nomorField = 1;
    string isiField = "";
    int panjang = baris.length();
    
    for (int i = 0; i <= panjang; i++) {
        if (baris[i] == '|') {
            if (nomorField == urutan) {
                return isiField;
            }
            nomorField++;
            isiField = "";
        } else {
            isiField += baris[i];
        }
    }
    if (nomorField == urutan) {
        return isiField;
    }
    return "";
}


string hurufKecil (string teks) {
	int panjang = teks.length();
    for (int i = 0; i < panjang; i++) {
        if (teks[i] >= 'A' && teks[i] <= 'Z') {
            teks[i] = teks[i] + 32;
        }
    }
    return teks;
}

string pilihStatus(int pilihan) {
    if (pilihan == 1) return "Antri";
    if (pilihan == 2) return "Proses";
    if (pilihan == 3) return "Selesai";
    if (pilihan == 4) return "Diambil";
    if (pilihan == 5) return "Batal";

    return "";
}

int nilaiStatus(string status) {
    if (status == "Antri") return 1;
    if (status == "Proses") return 2;
    if (status == "Selesai") return 3;
    if (status == "Diambil") return 4;
    if (status == "Batal") return 5;

    return 99;
}
void enter() {
    cout << endl;
    cout << "Tekan Enter Untuk Kembali...";
    cin.get();
}

void bersihkanLayar() {
    system("cls");
}

void bacaData() {
    ifstream file("data_servis.txt");
    string baris;

    jumlah = 0;

    if (!file.is_open()) {
        return;
    }
    while (getline(file, baris)) {
        if (baris != "" && jumlah < 100) {
            data[jumlah].id = atoi(ambilData(baris, 1).c_str());
            data[jumlah].nama = ambilData(baris, 2);
            data[jumlah].noHP = ambilData(baris, 3);
            data[jumlah].platNomor = ambilData(baris,4);
            data[jumlah].merek = ambilData(baris, 5);
            data[jumlah].keluhan = ambilData(baris, 6);
            data[jumlah].diagnosa = ambilData(baris, 7);
            data[jumlah].tanggalMasuk = ambilData(baris, 8);
            data[jumlah].tanggalKeluar = ambilData(baris, 9);
            data[jumlah].status = ambilData(baris, 10);
            data[jumlah].totalBiaya = atof(ambilData(baris, 11).c_str());

            jumlah++;
        }
    }
    file.close();
}

void simpanData() {
    ofstream file("data_servis.txt");

    for (int i = 0; i < jumlah; i++) {
        file << data[i].id << "|" 
        << data[i].nama << "|" 
        << data[i].noHP << "|"
        << data[i].platNomor << "|"
        << data[i].merek << "|"
        << data[i].keluhan << "|"
        << data[i].diagnosa << "|"
        << data[i].tanggalMasuk << "|"
        << data[i].tanggalKeluar << "|"
        << data[i].status << "|"
        << data[i].totalBiaya << "|" << endl;
    }
    
    file.close();
}

void tambahRiwayat(string teks) {
    ofstream file("riwayat.txt", ios::app);

    if (file.is_open()) {
        file << "[RIWAYAT] " << teks << endl;
        file.close();
    }
}

void tampilkanSatuData(pelanggan p) {
    cout << "-------------------------------------------------" << endl;
    cout << "ID Servis      : " << p.id << endl;
    cout << "Nama           : " << p.nama << endl;
    cout << "No HP          : " << p.noHP << endl;
    cout << "Plat Nomor     : " << p.platNomor << endl;
    cout << "Merek          : " << p.merek << endl;
    cout << "Keluhan        : " << p.keluhan << endl;
    cout << "Diagnosa       : " << p.diagnosa << endl;
    cout << "Tanggal Masuk  : " << p.tanggalMasuk << endl;
    cout << "Tanggal Keluar : " << p.tanggalKeluar << endl;
    cout << "Status         : " << p.status << endl;
    cout << "Total Biaya    : Rp." << fixed << setprecision(0) << p.totalBiaya << endl;
    cout << "-------------------------------------------------" << endl;
    cout << endl;
}

int cariIDRekursif(int index, int cariID) {
    if (index >= jumlah) {
        return -1;
    }

    if (data[index].id == cariID) {
        return index;
    }
    return cariIDRekursif(index + 1, cariID);
}

pelanggan* cariDataID(int id) {
    int index = cariIDRekursif(0, id);

    if (index == -1) {
        return NULL;
    }
    return &data[index];
}

int IDotomatis() {
    int idMax = 0;

    for (int i = 0; i < jumlah; i++) {
        if (data[i].id > idMax) {
            idMax = data[i].id;
        }
    }
    return idMax + 1;
}

void tambahData() {
    bersihkanLayar();
    int jumlahTambah;

    if (jumlah >= 100) {
        cout << "Data sudah penuh" << endl;
        return;
    }
    
    pelanggan p;
    cout << "=== TAMBAH DATA SERVIS ===" << endl;
    cout << "Masukkan jumlah data yang ingin ditambahkan: ";
    cin >> jumlahTambah;
    cin.ignore();
    
    if (jumlahTambah <= 0) {
		cout << "Jumlah data tidak valid" << endl;
		return;
	}
	int sisaKapasitas = 100 - jumlah;
	
	if (jumlahTambah > sisaKapasitas) {
		cout << "Jumlah yang dimasukkan melebihi kapasitas." << endl;
        cout << "Sisa kapasitas hanya " << sisaKapasitas << " data." << endl;
        cout << "Program hanya akan menambahkan " << sisaKapasitas << " data." << endl;
        jumlahTambah = sisaKapasitas;
	}
	for (int i = 0; i < jumlahTambah; i++) {
		pelanggan p;
		
		p.id = IDotomatis();
		cout << endl;
		cout << "ID Servis otomatis : " << p.id << endl;
		cout << "Nama pelanggan     : ";
		getline(cin, p.nama);
    
		cout << "No HP              : ";
		getline(cin, p.noHP);

		cout << "Plat Nomor         : ";
		getline(cin, p.platNomor);

		cout << "Merek Mobil        : ";
		getline(cin, p.merek);

		cout << "Keluhan            : ";
		getline(cin, p.keluhan);

		cout << "Diagnosa           : ";
		getline(cin, p.diagnosa);

		if (p.diagnosa == "") {
        p.diagnosa = "Belum dicek";
		}

		cout << "Tanggal Masuk      : ";
		getline(cin, p.tanggalMasuk);
		p.tanggalKeluar = "-";
		p.status = "Antri";
		p.totalBiaya = 0;
		data[jumlah] = p;
		jumlah++;
		cout << endl;
		tambahRiwayat("Admin menambah data ID " + to_string(p.id) + " - " + p.platNomor);
	}
    simpanData();
    cout << "Semua data berhasil disimpan" << endl;
    cout << endl;
    enter();
}

void tampilkanSemuaData() {
    bersihkanLayar();
    if (jumlah == 0) {
        cout << "Belum ada data servis" << endl;
        return;
    }

    cout << "==== SEMUA DATA SERVIS ====" << endl;
    for (int i = 0; i < jumlah; i++) {
        tampilkanSatuData(data[i]);
    }
}

void byStatus() {
    bersihkanLayar();

    int pilihan;
    string cariStatus;
    int ketemu = 0;

    cout << "=== PILIH STATUS ===" << endl;
    cout << "1. Antri" << endl;
    cout << "2. Proses" << endl;
    cout << "3. Selesai" << endl;
    cout << "4. Diambil" << endl;
    cout << "5. Dibatalkan" << endl;
    cout << "Pilih Status: " << endl;
    cin >> pilihan;
    cin.ignore();

    cariStatus = pilihStatus(pilihan);

    if (cariStatus == "") {
        cout << "Pilihan status tidak valid" << endl;
        return;
    }

    bersihkanLayar();
    cout << "=== DATA STATUS: " << cariStatus << " ===" << endl;

    for (int i = 0; i < jumlah; i++) {
        if (data[i].status == cariStatus) {
            tampilkanSatuData(data[i]);
            ketemu++;
        }
    }
    if (ketemu == 0) {
        cout << "Data tidak ditemukan" << endl;
    }
}

void urutData(pelanggan arr[], int n, int menu) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            bool tukar = false;

            //BERDASARKAN ID
            if (menu == 1) {
                if (arr[j].id >> arr[j + 1].id) {
                    tukar = true;
                }
            }

            //Berdasarkan nama
            else if (menu == 2) {
                if (hurufKecil(arr[j].nama) > hurufKecil(arr[j + 1].nama)) {
                    tukar = true;
                }
            }
            
            //Berdasar statsu
            else if (menu == 3) {
                if (nilaiStatus(arr[j].status) > nilaiStatus(arr[j + 1].status)) {
                    if (arr[j].id > arr[j + 1].id) {
                        tukar =  true;
                    }
                }
            }

            if (tukar == true) {
                pelanggan temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void sortData() {
    int pilihan;
    pelanggan temp[100];

    if (jumlah == 0) {
        cout << "Belum ada data servis" << endl;
        return;
    }

    do {
        bersihkanLayar();
        cout << "============== SORTING DATA ==============" << endl;
        cout << "1. Sorting berdasarkan ID" << endl;
        cout << "2. Sorting berdasarkan Nama" << endl;
        cout << "3. Sorting berdasarkan Status" << endl;
        cout << "4. Kembali" << endl;
        cout << ">> Pilih Menu Sorting: " << endl;
        cin >> pilihan;
        cin.ignore();

        if (pilihan >= 1 && pilihan <= 3) {
            for (int i = 0; i < jumlah; i++) {
                temp[i] = data[i];
            }
            urutData(temp, jumlah, pilihan);
            cout << "==== HASIL SORTING ====" << endl;
            for (int i = 0; i < jumlah; i++) {
                tampilkanSatuData(temp[i]);
            }
            enter();
        } else if (pilihan == 4) {
            cout << "Kembali ke menu tampilkan data" << endl;
        } else {
            cout << "Pilihan tidak valid" << endl;
        }
    } while (pilihan != 4);
}

void tampilkanData() {
    int pilihan;

    do {
        bersihkanLayar();
        cout << "================== MENU TAMPILKAN DATA ===================" << endl;
        cout << "1. Tampilkan Semua Data" << endl;
        cout << "2. Tampilkan data berdasarkan status" << endl;
        cout << "3. Tampilan data dengan Sorting" << endl;
        cout << "4. Kembali" << endl;
        cout << ">> Pilih Menu: ";
        cin >> pilihan;
        cin.ignore();

        if (pilihan == 1) {
            tampilkanSemuaData();
            enter();
        } else if (pilihan == 2) {
            byStatus();
            enter();
        } else if (pilihan == 3) {
            sortData();
        } else if (pilihan == 4) {
            cout << "Kembali ke Menu Admin" << endl;
        } else {
            cout << "Pilihan tidak valid" << endl;
        }
    } while (pilihan != 4);
}

void cariData() {
    int pilihan;

    do {
        bersihkanLayar();
        cout << "=============== CARI DATA ==============" << endl;
        cout << "1. Cari Berdasarkan ID" << endl;
        cout << "2. Cari Berdasarkan Plat Nomor" << endl;
        cout << "3. Kembali" << endl;
        cout << ">> Pilih Menu: ";
        cin >> pilihan;
        cin.ignore();
        cout << endl;

        if (pilihan == 1) {
			bersihkanLayar();
            int id;

            cout << ">> Masukkan ID Servis: ";
            cin >> id;
            cin.ignore();

            int index = cariIDRekursif(0, id);

            if (index != -1) {
                tampilkanSatuData(data[index]);
                enter();
            } else {
                cout << "Data tidak ditemukan" << endl;
            }
        } else if (pilihan == 2) {
			bersihkanLayar();
            string cariPlat;
            int ketemu = 0;

            cout << ">> Masukkan Plat Nomor: ";
            getline(cin, cariPlat);
            cariPlat = hurufKecil(cariPlat);

            for (int i = 0; i < jumlah; i++) {
                string plat = hurufKecil(data[i].platNomor);

                if (plat.find(cariPlat) != string::npos) {
                    tampilkanSatuData(data[i]);
                    ketemu++;
                    enter();
                }
            }

            if (ketemu == 0) {
                cout << "Data tidak ditemukan" << endl;
            }
        } else if (pilihan == 3) {
            cout << "Kembali ke menu Admin" << endl;
        } else {
            cout << "Pilihan tidak valid" << endl;
        }
    } while (pilihan != 3);
}

void editData() {
    int id;

    cout << "Masukkan ID data yang ingin diedit: ";
    cin >> id;
    cin.ignore();

    int index = cariIDRekursif(0, id);

    if (index == -1) {
        cout << "Data tidak ditemukan" << endl;
        return;
    }

    pelanggan* p = &data[index];

    int pilihan;

    do {
        cout << "=========== DATA YANG DI EDIT =============" << endl;
        tampilkanSatuData(*p);

        cout << "=========== EDIT DATA ===========" << endl;
        cout << "1. Nama" << endl;
        cout << "2. No HP" << endl;
        cout << "3. Plat Nomor" << endl;
        cout << "4. Merek" << endl;
        cout << "5. Keluhan" << endl;
        cout << "6. Diagnosa" << endl;
        cout << "7. Tanggal Masuk" << endl;
        cout << "8. Tanggal Keluar" << endl;
        cout << "9. Total Biaya" << endl;
        cout << "10. Selesai Edit" << endl;
        cout << ">> Pilih field: ";
        cin >> pilihan;
        cin.ignore();

        if (pilihan == 1) {
            cout << "Nama baru: ";
            getline(cin, (*p).nama);
        } else if (pilihan == 2) {
            cout << "No HP baru: ";
            getline(cin, (*p).nama);
        } else if (pilihan == 3) {
            cout << "Plat Nomor baru: ";
            getline(cin, (*p).platNomor);
        } else if (pilihan == 4) {
            cout << "Merek baru: ";
            getline(cin, (*p).merek);
        } else if (pilihan == 5) {
            cout << "Keluhan baru: ";
            getline(cin, (*p).keluhan);
        } else if (pilihan == 6) {
            cout << "Diagnosa baru: ";
            getline(cin, (*p).diagnosa);
        } else if (pilihan == 7) {
            cout << "Tanggal Masuk baru: ";
            getline(cin, (*p).tanggalMasuk);
        } else if (pilihan == 8) {
            cout << "Tanggal Keluar baru: ";
            getline(cin, (*p).tanggalKeluar);
        } else if (pilihan == 9) {
            cout << "Total Biaya baru: ";
            cin >> (*p).totalBiaya;
        } else if (pilihan == 10) {
            simpanData();
            tambahRiwayat("Admint mengedit data ID " + to_string((*p).id) + " - " + (*p).platNomor);
            cout << "Data Berhasil Disimpan" << endl;
        } else {
            cout << "Pilihan Tidak Valid" << endl;
        }
    } while (pilihan != 10);
}

void hapusData() {
    int id;

    cout << "Masukkan ID data yang ingin dihapus: ";
    cin >> id;
    cin.ignore();

    int index = cariIDRekursif(0, id);

    if (index == -1) {
        cout << "Data tidak ditemukan" << endl;
        return;
    }

    cout << "=== DATA YANG AKAN DIHAPUS ===" << endl;
    tampilkanSatuData(data[index]);

    string konfirmasi;

    cout << "Yakin ingin menghapus data ini? (y/n): ";
    getline(cin, konfirmasi);

    if (konfirmasi == "y" || konfirmasi == "Y") {
        int idHapus = data[index].id;
        string platHapus = data[index].platNomor;

        for (int i = index; i < jumlah - 1; i++) {
            data[i] = data[i + 1];
        }
        jumlah--;

        simpanData();
        tambahRiwayat("Admint menghapus data ID " + to_string(idHapus) + " - " + platHapus);
        cout << "Data berhasil dihapus" << endl;
    } else {
        cout << "Penghapusan dibatalkan" << endl;
    }
} 
void ubahStatus() {
    int id;

    cout << "Masukkan ID Servis: ";
    cin >> id;
    cin.ignore();

    pelanggan* p = cariDataID(id);

    if (p == NULL) {
        cout << "Data tidak ditemukan" << endl;
        return;
    }

    cout << "==== DATA SERVIS ====" << endl;
    tampilkanSatuData(*p);

    string statusLama = (*p).status;

    int pilihan;

    cout << "==== PILIH STATUS BARU ====" << endl;
    cout << "1. Antri" << endl;
    cout << "2. Proses" << endl;
    cout << "3. Selesai" << endl;
    cout << "4. Diambil" << endl;
    cout << "5. Batal" << endl;
    cout << "Pilih status baru: ";
    cin >> pilihan;
    cin.ignore();

    string statusBaru = pilihStatus(pilihan);

    if (statusBaru == "") {
        cout << "Pilihan status tidak valid" << endl;
        return;
    }
    (*p).status = statusBaru;

    if (statusBaru == "Selesai") {
        cout << "Tanggal keluar: ";
        getline(cin, (*p).tanggalKeluar);
        cout << "Total Biaya: ";
        cin >> (*p).totalBiaya;
        cin.ignore();
    }
    simpanData();
    tambahRiwayat("Admin mengubah status ID " + to_string((*p).id) + " dari " + statusLama + " ke " + statusBaru);

    cout << "Status servis berhasil diubah" << endl;
}

void lihatRiwayat() {
    ifstream file("riwayat.txt");
    string baris;
    bool adaIsi = false;

    cout << "==== RIWAYAT AKTIVITAS ADMIN ====" << endl;

    if (!file.is_open()) {
        cout << "Belum ada riwayat aktivitas" << endl;
        return;
    }
    while (getline(file, baris)) {
        if (baris != "") {
            cout << baris << endl;
            adaIsi = true;
        }
    }

    if (!adaIsi) {
        cout << "Belum ada riwayat aktivitas" << endl;
    }

    file.close();
}

bool loginAdmin() {
	bersihkanLayar();
    string username, password;
    cout << endl;
    cout << "==== LOGIN ADMIN ====" << endl;
    cout << "Username: ";
    getline(cin, username);

    cout << "Password: ";
    getline(cin, password);
    

    if (username == "admin" && password == "123") {
        cout << "Login Berhasil" << endl;
        return true;
    } else {
        cout << "Username atau password salah" << endl;
        return false;
    }
}

void tampilkanDataPelanggan(pelanggan p) {
	cout << endl;
    cout << "==== STATUS SERVIS ====" << endl;
    cout << "Plat Nomor     : " << p.platNomor << endl;
    cout << "Merek Mobil    : " << p.merek << endl;
    cout << "Keluhan        : " << p.keluhan << endl;
    cout << "Diagnosa       : " << p.diagnosa << endl;
    cout << "Status         : " << p.status << endl;
    cout << "Tanggal Masuk  :" << p.tanggalMasuk << endl;

    if (p.status == "Selesai" || p.status == "Diambil") {
        cout << "Tanggal Keluar: " << p.tanggalKeluar << endl;
        cout << "Total Biaya   : Rp." << fixed << setprecision(0) << p.totalBiaya << endl;
    } else {
        cout << "Total Biaya   : Belum tersedia" << endl;
    }
}

void menuPelanggan() {
    int pilihan;

    do {
		bersihkanLayar();
        cout << "========== MENU PELANGGAN ==========" << endl;
        cout << "1. Cek Status Servis" << endl;
        cout << "2. Kembali" << endl;
        cout << "------------------------------------" << endl;
        cout << ">> Pilih menu: ";
        cin >> pilihan;
        cin.ignore();
        cout << endl;

        if (pilihan == 1) {
            string plat;
            int ketemu = 0;

            cout << "Masukkan plat nomor: ";
            getline(cin, plat);
            plat = hurufKecil(plat);
            
            for (int i = 0; i < jumlah; i++) {
                string platData = hurufKecil(data[i].platNomor);

                if (platData.find(plat) != string::npos) {
                    tampilkanDataPelanggan(data[i]);
                    ketemu++;
                    
                } 
            } enter();

            if (ketemu == 0) {
                cout << "Data servis tidak ditemukan" << endl;
            }
        } else if (pilihan == 2) {
            cout << "Kembali ke menu utama" << endl;
        } else {
            cout << "Pilihan tidak valid" << endl;
        }
    } while (pilihan != 2);
}

void menuAdmin() {
    int pilihan;

    do {
        bersihkanLayar();
        cout << endl;
        cout << "======== MENU ADMIN =========" << endl;
        cout << "1. Tambah Data Servis" << endl;
        cout << "2. Tampilkan Data" << endl;
        cout << "3. Cari Data" << endl;
        cout << "4. Edit Data" << endl;
        cout << "5. Hapus Data" << endl;
        cout << "6. Ubah Status Servis" << endl;
        cout << "7. Lihat Riwayat Aktivitas" << endl;
        cout << "8. Logout" << endl;
        cout << "--------------------------------" << endl;
        cout << ">> Pilih menu: ";
        cin >> pilihan;
        cin.ignore();
        cout << endl;

        if (pilihan == 1) {
            tambahData();
        } else if (pilihan == 2) {
            tampilkanData();
        } else if (pilihan == 3) {
            cariData();
        } else if (pilihan == 4) {
            editData();
        } else if (pilihan == 5) {
            hapusData();
            enter();
        } else if (pilihan == 6) {
            ubahStatus();
            enter();
        } else if (pilihan == 7) {
            lihatRiwayat();
            enter();
        } else if (pilihan == 8) {
            cout << "Logout berhasil" << endl;
        } else {
            cout << "Pilihan tidak valid" << endl;;
        }
    } while (pilihan != 8);
}

void menuUtama() {
    int pilihan;

    do {
        bersihkanLayar();
        cout << endl;
        cout << "===========================================" << endl;
        cout << "       SISTEM MANAJEMEN BENGKEL MOBIL      " << endl;
        cout << "===========================================" << endl;
        cout << "1. Login Admin" << endl;
        cout << "2. Menu Pelanggan" << endl;
        cout << "3. Keluar" << endl;
        cout << "-------------------------------------------" << endl;
        cout << ">> Pilih menu: ";
        cin >> pilihan;
        cin.ignore();

        if (pilihan == 1) {
            if (loginAdmin()) {
                menuAdmin();
            }
        } else if (pilihan == 2) {
            menuPelanggan();
        } else if (pilihan == 3) {
            cout << "Program selesai" << endl;;
        } else {
            cout << "Pilihan tidak valid" << endl;;
        }

    } while (pilihan != 3);
}

int main() {
    bacaData();
    menuUtama();

    return 0;
}
