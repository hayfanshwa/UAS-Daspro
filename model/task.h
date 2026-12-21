#ifndef TASK_H
#define TASK_H

#include <string>
#include <vector>
using namespace std;

struct Task {
    int idTugas;
    string namaTugas;
    string kodeMataKuliah; // Mata kuliah yang dipilih dari daftar
    string dosenPengampu;  // Dosen pengampu mata kuliah
    string deskripsi;
    string deadline;       // Format YYYY-MM-DD
    int prioritas;          // 1 = Tinggi, 2 = Sedang, 3 = Rendah
    string status;          // Belum Dikerjakan, Sedang Dikerjakan, Selesai
};

struct MataKuliah {
    string kodeMK;
    string namaMK;
    string dosenPengampu;
};

// Nama dan parameter fungsi mengikuti rancangan proposal.
bool tambahTugas(const Task& tugasBaru, vector<Task>& daftarTugas);
void tampilkanTugas(const vector<Task>& daftarTugas);
bool editTugas(vector<Task>& daftarTugas, int idTugas, const Task& dataBaru);
bool hapusTugas(vector<Task>& daftarTugas, int idTugas);
vector<Task> cariTugas(const vector<Task>& daftarTugas, const string& kataKunci);
vector<Task> filterTugas(const vector<Task>& daftarTugas, const string& kriteria);
bool updateStatus(vector<Task>& daftarTugas, int idTugas, const string& statusBaru);
void urutkanTugas(vector<Task>& daftarTugas, int pilihan);
void simpanData(const vector<Task>& daftarTugas, const string& namaFile);
void bacaData(vector<Task>& daftarTugas, const string& namaFile);
void hitungRingkasan(const vector<Task>& daftarTugas);

#endif
