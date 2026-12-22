#include "mainwindow.h"
#include "konversi.h"

#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QTableWidget>
#include <QHeaderView>
#include <QAbstractItemView>
#include <QSettings>
#include <QTimer>
#include <QDate>

QPushButton* buatTombolMenu(const QString& teks, const QString& styleMenu,
                            bool menuAktif) {
    QPushButton *tombol = new QPushButton(teks);
    tombol->setMinimumHeight(44);
    tombol->setCheckable(true);
    tombol->setAutoExclusive(true);
    tombol->setStyleSheet(styleMenu);

    if (menuAktif) {
        tombol->setChecked(true);
    }

    return tombol;
}


//mengatur tabel
void MainWindow::aturStyleTabel(QTableWidget *tabel) {
    tabel->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tabel->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tabel->setSelectionBehavior(QAbstractItemView::SelectRows);
    tabel->setSelectionMode(QAbstractItemView::SingleSelection);
    tabel->setAlternatingRowColors(true);
    tabel->verticalHeader()->setVisible(false);
    tabel->verticalHeader()->setDefaultSectionSize(38);

    tabel->setStyleSheet(
        "QTableWidget {"
        "background-color:white;"
        "alternate-background-color:#F5F8FC;"
        "border:1px solid #E0E6EF;"
        "border-radius:8px;"
        "gridline-color:#EDF0F5;"
        "selection-background-color:#D5E2F5;"
        "selection-color:#263B59;"
        "}"
        "QHeaderView::section {"
        "background-color:#E7EEF9;"
        "color:#263B59;"
        "font-weight:bold;"
        "padding:10px;"
        "border:none;"
        "}"
    );
}


MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {

    setWindowTitle("Taskly - Smart Student Task Manager");
    resize(1100, 700);

    bacaData(daftarTugas, namaFile.toStdString());

    for (const Task& t : daftarTugas)
        idBerikutnya = qMax(idBerikutnya, t.idTugas + 1);

    perbaruiPrioritasOtomatis();

    buatTampilan();
    refreshSemua();

    QSettings pengaturanTema("Taskly", "Taskly");
    aturTema(pengaturanTema.value("tema", "Terang").toString());

    timerPengingat = new QTimer(this);

    connect(timerPengingat, &QTimer::timeout,
            this, &MainWindow::cekPengingat);

    timerPengingat->start(60000);
    cekPengingat();
}

MainWindow::~MainWindow() {}

void MainWindow::buatTampilan() {
    QWidget *pusat = new QWidget; 
    QHBoxLayout *utama = new QHBoxLayout(pusat);

    utama->setContentsMargins(0, 0, 0, 0);
    utama->setSpacing(0);

    QWidget *sidebar = new QWidget;
    sidebar->setFixedWidth(190);
    sidebar->setStyleSheet(
        "background-color:#E7EEF9;"
    );
    QVBoxLayout *menu = new QVBoxLayout(sidebar);
    menu->setContentsMargins(10, 15, 10, 15);
    menu->setSpacing(8);

    QLabel *logo = new QLabel("✓  TASKLY");
    logo->setStyleSheet(
        "font-size:22px;"
        "font-weight:bold;"
        "color:#315D9B;"
        "padding:18px 10px;"
    );
    menu->addWidget(logo);
    halaman = new QStackedWidget;
    halaman->addWidget(buatDashboard());
    halaman->addWidget(buatDaftarTugas());
    halaman->addWidget(buatHistory());
    halaman->addWidget(buatPengaturan());

    QString styleMenu =
        "QPushButton {"
        "text-align:left;"
        "padding-left:15px;"
        "border:0;"
        "border-radius:7px;"
        "color:#263B59;"
        "font-weight:600;"
        "background:transparent;"
        "}"
        "QPushButton:hover {"
        "background:#D5E2F5;"
        "}"
        "QPushButton:checked {"
        "background:#315D9B;"
        "color:white;"
        "}";

    QPushButton *menuDashboard = buatTombolMenu("⌂  Dashboard", styleMenu, true);
    QPushButton *menuDaftar = buatTombolMenu("☷  Daftar Tugas", styleMenu, false);
    QPushButton *menuHistory = buatTombolMenu("◷  History", styleMenu, false);
    QPushButton *menuPengaturan = buatTombolMenu("⚙  Pengaturan", styleMenu, false);

    connect(menuDashboard, &QPushButton::clicked,
            this, &MainWindow::bukaDashboard);
    connect(menuDaftar, &QPushButton::clicked,
            this, &MainWindow::bukaDaftarTugas);
    connect(menuHistory, &QPushButton::clicked,
            this, &MainWindow::bukaHistory);
    connect(menuPengaturan, &QPushButton::clicked,
            this, &MainWindow::bukaPengaturan);

    menu->addWidget(menuDashboard);
    menu->addWidget(menuDaftar);
    menu->addWidget(menuHistory);
    menu->addWidget(menuPengaturan);
    menu->addStretch();

    QPushButton *keluar = new QPushButton("Keluar");

    keluar->setMinimumHeight(40);
    keluar->setStyleSheet(
        "QPushButton {"
        "background:#DCE5F2;"
        "color:#263B59;"
        "font-weight:bold;"
        "border:0;"
        "border-radius:7px;"
        "padding:8px;"
        "}"
        "QPushButton:hover {"
        "background:#C9D7EA;"
        "}"
    );
    connect(keluar, &QPushButton::clicked,
            this, &QWidget::close);
    menu->addWidget(keluar);
    utama->addWidget(sidebar);
    utama->addWidget(halaman, 1);

    setCentralWidget(pusat);
}

void MainWindow::bukaDashboard() {
    halaman->setCurrentIndex(0);
    refreshSemua();
}

void MainWindow::bukaDaftarTugas() {
    halaman->setCurrentIndex(1);
    refreshSemua();
}

void MainWindow::bukaHistory() {
    halaman->setCurrentIndex(2);
    refreshSemua();
}

void MainWindow::bukaPengaturan() {
    halaman->setCurrentIndex(3);
    refreshSemua();
}

void MainWindow::aturPengurutan(int indeks) {
    if (indeks == 1) {
        urutkanTugas(daftarTugas, 1);
    } else if (indeks == 2) {
        urutkanTugas(daftarTugas, 2);
    }
    refreshSemua();
}

void MainWindow::refreshSemua() {
    if (tabelTugas) isiTabel(tabelTugas, daftarTugas, false);

    vector<Task> selesai;
    int belum = 0, proses = 0, jumlahSelesai = 0;
    for (const Task& t : daftarTugas) {
        if (t.status == "Selesai") { selesai.push_back(t); jumlahSelesai++; }
        else if (t.status == "Sedang Dikerjakan") proses++;
        else belum++;
    }
    if (tabelHistory) isiTabel(tabelHistory, selesai, true);

    if (totalLabel) totalLabel->setText(QString::number(daftarTugas.size()));
    if (belumLabel) belumLabel->setText(QString::number(belum));
    if (prosesLabel) prosesLabel->setText(QString::number(proses));
    if (selesaiLabel) selesaiLabel->setText(QString::number(jumlahSelesai));

    if (halaman && halaman->count() > 0) {
        QTableWidget *dash = halaman->widget(0)->findChild<QTableWidget*>("tabelDashboard");

        if (dash) {
            vector<Task> urut = daftarTugas;
            urutkanTugas(urut, 1);

            if (urut.size() > 5)
                urut.resize(5);

            dash->setRowCount(0);

            for (const Task& t : urut) {
                int r = dash->rowCount();
                dash->insertRow(r);
                dash->setItem(r, 0, new QTableWidgetItem(keQString(t.namaTugas)));
                dash->setItem(r, 1, new QTableWidgetItem(keQString(t.kodeMataKuliah)));
                dash->setItem(r, 2, new QTableWidgetItem(keQString(t.dosenPengampu)));
                dash->setItem(r, 3, new QTableWidgetItem(keQString(t.deadline)));
                dash->setItem(r, 4, new QTableWidgetItem(
                                        t.prioritas == 1 ? "Tinggi" :
                                            (t.prioritas == 2 ? "Sedang" : "Rendah")
                                        ));
                dash->setItem(r, 5, new QTableWidgetItem(keQString(t.status)));
            }
        }
    }
}

void MainWindow::simpan() {
    simpanData(daftarTugas, namaFile.toStdString());
}

