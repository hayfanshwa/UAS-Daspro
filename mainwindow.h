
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
    int idBerikutnya = 1;
    QString namaFile = "Tasks.csv";
    QStackedWidget *halaman;
    QTableWidget *tabelTugas;
    QTableWidget *tabelHistory;
    QLineEdit *cariInput;
    QComboBox *filterStatus;
    QComboBox *filterPrioritas;
    QComboBox *urutCombo;
    QLabel *totalLabel;
    QLabel *belumLabel;
    QLabel *prosesLabel;
    QLabel *selesaiLabel;
    
    void buatTampilan();
    QWidget* buatDashboard();
    QWidget* buatDaftarTugas();
    QWidget* buatHistory();
    QWidget* buatPengaturan();
    void buatSidebar();

    void refreshSemua();
    void isiTabel(QTableWidget *tabel,
                  const vector<Task>& data,
                  bool history);

    void tambahDialog();
    void editTugasTerpilih();
    void hapusTugasTerpilih();
    void ubahStatusTerpilih();
    void tampilkanDetailTerpilih();
    void cariDanFilter();
    void simpan();

    void cekPengingat();
    QTimer *timerPengingat;

    int idDariTabel(QTableWidget *tabel) const;
};

#endif
