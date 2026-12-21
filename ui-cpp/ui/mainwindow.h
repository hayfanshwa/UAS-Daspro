#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QTableWidget>
#include <QLabel>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QTimer>
#include <QString>
#include <vector>
#include "task.h"

using namespace std;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    vector<Task> daftarTugas;
    void perbaruiPrioritasOtomatis();
    int idBerikutnya = 1;
    QString namaFile = "Tasks.csv";

    // Komponen halaman aplikasi
    QStackedWidget *halaman = nullptr;
    QTableWidget *tabelTugas = nullptr;
    QTableWidget *tabelHistory = nullptr;
    QLineEdit *cariInput = nullptr;
    QComboBox *filterStatus = nullptr;
    QComboBox *filterPrioritas = nullptr;
    QComboBox *urutCombo = nullptr;
    QLabel *totalLabel = nullptr;
    QLabel *belumLabel = nullptr;
    QLabel *prosesLabel = nullptr;
    QLabel *selesaiLabel = nullptr;

    // Membuat halaman aplikasi
    void buatTampilan();
    QWidget* buatDashboard();
    QWidget* buatDaftarTugas();
    QWidget* buatHistory();
    QWidget* buatPengaturan();

    void bukaDashboard();
    void bukaDaftarTugas();
    void bukaHistory();
    void bukaPengaturan();

    // Mengelola tampilan dan data tugas
    void refreshSemua();
    void isiTabel(QTableWidget *tabel,
                  const vector<Task>& data,
                  bool history);
    void aturStyleTabel(QTableWidget *tabel);

    void tambahDialog();
    void editTugasTerpilih();
    void hapusTugasTerpilih();
    void ubahStatusTerpilih();
    void tampilkanDetailTerpilih();
    void cariDanFilter();
    void simpan();
    void aturPengurutan(int indeks);
    void simpanPilihanTema(const QString& temaDipilih);
    void simpanStatusPengingat(bool aktif);
    void simpanWaktuPengingat(int indeks);
    void eksporDataCSV();
    void imporDataCSV();

    // Pengingat dan tema aplikasi
    void cekPengingat();
    void aturTema(const QString& tema);
    QTimer *timerPengingat = nullptr;

    int idDariTabel(QTableWidget *tabel) const;
};

#endif
