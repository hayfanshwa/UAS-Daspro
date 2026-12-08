TASKLY - SMART STUDENT TASK MANAGER
===================================

Teknologi:
- C++
- Qt 6 Widgets
- CMake
- Penyimpanan data CSV (Tasks.csv)

FITUR YANG TERSEDIA
1. Tambah tugas
2. Lihat daftar tugas
3. Edit tugas
4. Hapus tugas dengan konfirmasi
5. Cari tugas berdasarkan nama atau mata kuliah
6. Filter berdasarkan status dan prioritas
7. Update status tugas
8. Urutkan berdasarkan deadline atau prioritas
9. Dashboard ringkasan
10. History tugas berstatus Selesai
11. Pengaturan tema terang/gelap
12. Impor dan ekspor CSV
13. Detail tugas

CARA MENJALANKAN (Qt Creator)
1. Pastikan Qt 6 Widgets dan CMake sudah terpasang.
2. Buka Qt Creator.
3. Pilih File > Open File or Project.
4. Pilih CMakeLists.txt pada folder Taskly.
5. Pilih kit Qt 6 yang tersedia.
6. Klik Configure Project.
7. Build, lalu Run.

CATATAN
- Tasks.csv akan dibuat otomatis ketika data pertama kali disimpan.
- Jika file belum ada, aplikasi tetap dapat dibuka dengan daftar tugas kosong.
- Format tanggal adalah YYYY-MM-DD.
- Prioritas: 1 = Tinggi, 2 = Sedang, 3 = Rendah.
- Status: Belum Dikerjakan, Sedang Dikerjakan, Selesai.
- Data History diambil dari tugas yang statusnya Selesai; tidak dibuat file terpisah.

PENYESUAIAN DARI PROPOSAL
- Nama fungsi inti dan parameter mengikuti tabel Rancangan Fungsi proposal.
- Mata kuliah pada form disimpan pada atribut kodeMataKuliah sebagai teks nama/kode mata kuliah.
- Rancangan struct MataKuliah disediakan di task.h untuk pengembangan data mata kuliah lebih lanjut.
- Implementasi GUI dibuat dengan Qt Widgets melalui C++ agar proyek dapat langsung dicoba.
