#include "task.h"
#include <iostream>
#include <cctype>
#include <fstream>

using namespace std;

string hurufKecil(string teks) {
    for (char& huruf : teks) {
        huruf = static_cast<char>(tolower(static_cast<unsigned char>(huruf)));
    }
    return teks;
}

bool tambahTugas(const Task& tugasBaru, vector<Task>& daftarTugas) {
    if (tugasBaru.namaTugas.empty() || tugasBaru.kodeMataKuliah.empty()
        || tugasBaru.deadline.empty()) {
        return false;
    }

    for (const Task& tugas : daftarTugas) {
        if (tugas.idTugas == tugasBaru.idTugas) return false;
    }

    daftarTugas.push_back(tugasBaru);
    return true;
}

void tampilkanTugas(const vector<Task>& daftarTugas) {
    for (const Task& tugas : daftarTugas) {
        cout << tugas.idTugas << " | " << tugas.namaTugas << " | "
             << tugas.kodeMataKuliah << " | " << tugas.deadline << " | "
             << tugas.prioritas << " | " << tugas.status << endl;
    }
}

bool editTugas(vector<Task>& daftarTugas, int idTugas, const Task& dataBaru) {
    for (Task& tugas : daftarTugas) {
        if (tugas.idTugas == idTugas) {
            tugas.namaTugas = dataBaru.namaTugas;
            tugas.kodeMataKuliah = dataBaru.kodeMataKuliah;
            tugas.dosenPengampu = dataBaru.dosenPengampu;
            tugas.deskripsi = dataBaru.deskripsi;
            tugas.deadline = dataBaru.deadline;
            tugas.prioritas = dataBaru.prioritas;
            tugas.status = dataBaru.status;
            return true;
        }
    }
    return false;
}

bool hapusTugas(vector<Task>& daftarTugas, int idTugas) {
    for (auto it = daftarTugas.begin(); it != daftarTugas.end(); ++it) {
        if (it->idTugas == idTugas) {
            daftarTugas.erase(it);
            return true;
        }
    }
    return false;
}

vector<Task> cariTugas(const vector<Task>& daftarTugas, const string& kataKunci) {
    vector<Task> hasil;
    string kunci = hurufKecil(kataKunci);

    for (const Task& tugas : daftarTugas) {
        if (hurufKecil(tugas.namaTugas).find(kunci) != string::npos ||
            hurufKecil(tugas.kodeMataKuliah).find(kunci) != string::npos) {
            hasil.push_back(tugas);
        }
    }
    return hasil;
}

vector<Task> filterTugas(const vector<Task>& daftarTugas, const string& kriteria) {
    vector<Task> hasil;

    // Kriteria dapat berupa status, "Prioritas 1", "Prioritas 2", atau "Prioritas 3".
    for (const Task& tugas : daftarTugas) {
        if (kriteria == "Semua" || kriteria.empty()) {
            hasil.push_back(tugas);
        } else if (kriteria == tugas.status) {
            hasil.push_back(tugas);
        } else if (kriteria == "Prioritas 1" && tugas.prioritas == 1) {
            hasil.push_back(tugas);
        } else if (kriteria == "Prioritas 2" && tugas.prioritas == 2) {
            hasil.push_back(tugas);
        } else if (kriteria == "Prioritas 3" && tugas.prioritas == 3) {
            hasil.push_back(tugas);
        }
    }
    return hasil;
}

bool updateStatus(vector<Task>& daftarTugas, int idTugas, const string& statusBaru) {
    if (statusBaru != "Belum Dikerjakan" &&
        statusBaru != "Sedang Dikerjakan" &&
        statusBaru != "Selesai") {
        return false;
    }

    for (Task& tugas : daftarTugas) {
        if (tugas.idTugas == idTugas) {
            tugas.status = statusBaru;
            return true;
        }
    }
    return false;
}

void urutkanTugas(vector<Task>& daftarTugas, int pilihan) {
    for (int i = 0; i < static_cast<int>(daftarTugas.size()); i++) {
        for (int j = 0; j + 1 < static_cast<int>(daftarTugas.size()) - i; j++) {
            bool perluDitukar = false;

            if (pilihan == 1) {
                if (daftarTugas[j].deadline > daftarTugas[j + 1].deadline) {
                    perluDitukar = true;
                }
            } else if (pilihan == 2) {
                if (daftarTugas[j].prioritas > daftarTugas[j + 1].prioritas) {
                    perluDitukar = true;
                } else if (daftarTugas[j].prioritas == daftarTugas[j + 1].prioritas &&
                           daftarTugas[j].deadline > daftarTugas[j + 1].deadline) {
                    perluDitukar = true;
                }
            }

            if (perluDitukar) {
                Task sementara = daftarTugas[j];
                daftarTugas[j] = daftarTugas[j + 1];
                daftarTugas[j + 1] = sementara;
            }
        }
    }
}

void hitungRingkasan(const vector<Task>& daftarTugas) {
    int belum = 0, proses = 0, selesai = 0;

    for (const Task& tugas : daftarTugas) {
        if (tugas.status == "Belum Dikerjakan") belum++;
        else if (tugas.status == "Sedang Dikerjakan") proses++;
        else if (tugas.status == "Selesai") selesai++;
    }

    cout << "Total: " << daftarTugas.size()
         << " | Belum: " << belum
         << " | Sedang: " << proses
         << " | Selesai: " << selesai << endl;
}



// Membungkus nilai CSV agar koma dan tanda kutip tetap aman disimpan.
string amankanCSV(const string& nilai) {
    string hasil = "\"";
    for (char c : nilai) {
        if (c == '"') hasil += "\"\"";
        else hasil += c;
    }
    hasil += "\"";
    return hasil;
}

vector<string> pecahCSV(const string& baris) {
    vector<string> hasil;
    string nilai;
    bool dalamKutip = false;

    for (size_t i = 0; i < baris.size(); i++) {
        char c = baris[i];
        if (c == '"') {
            if (dalamKutip && i + 1 < baris.size() && baris[i + 1] == '"') {
                nilai += '"';
                i++;
            } else {
                dalamKutip = !dalamKutip;
            }
        } else if (c == ',' && !dalamKutip) {
            hasil.push_back(nilai);
            nilai.clear();
        } else {
            nilai += c;
        }
    }
    hasil.push_back(nilai);
    return hasil;
}

void simpanData(const vector<Task>& daftarTugas, const string& namaFile) {
    ofstream file(namaFile);
    if (!file.is_open()) return;

    file << "idTugas,namaTugas,mataKuliah,dosenPengampu,deskripsi,deadline,prioritas,status\n";
    for (const Task& t : daftarTugas) {
        file << t.idTugas << ","
             << amankanCSV(t.namaTugas) << ","
             << amankanCSV(t.kodeMataKuliah) << ","
             << amankanCSV(t.dosenPengampu) << ","
             << amankanCSV(t.deskripsi) << ","
             << amankanCSV(t.deadline) << ","
             << t.prioritas << ","
             << amankanCSV(t.status) << "\n";
    }
    file.close();
}

bool ubahKeInt(const string& teks, int& hasil) {
    if (teks.empty()) return false;

    hasil = 0;
    for (char karakter : teks) {
        if (karakter < '0' || karakter > '9') return false;
        hasil = hasil * 10 + (karakter - '0');
    }
    return true;
}

void bacaData(vector<Task>& daftarTugas, const string& namaFile) {
    ifstream file(namaFile);
    if (!file.is_open()) return;

    daftarTugas.clear();
    string baris;
    getline(file, baris); // Lewati header CSV.

    while (getline(file, baris)) {
        if (baris.empty()) continue;
        vector<string> kolom = pecahCSV(baris);
        if (kolom.size() < 7) continue;

        Task t;
        int idValid = 0;
        int prioritasValid = 0;

        if (!ubahKeInt(kolom[0], idValid)) continue;

        t.idTugas = idValid;
        t.namaTugas = kolom[1];
        t.kodeMataKuliah = kolom[2];

        if (kolom.size() >= 8) {
            if (!ubahKeInt(kolom[6], prioritasValid)) continue;

            t.dosenPengampu = kolom[3];
            t.deskripsi = kolom[4];
            t.deadline = kolom[5];
            t.prioritas = prioritasValid;
            t.status = kolom[7];
        } else {
            if (!ubahKeInt(kolom[5], prioritasValid)) continue;

            // Kompatibilitas dengan file CSV versi sebelumnya.
            t.dosenPengampu = "";
            t.deskripsi = kolom[3];
            t.deadline = kolom[4];
            t.prioritas = prioritasValid;
            t.status = kolom[6];
        }
        daftarTugas.push_back(t);
    }
    file.close();
}
