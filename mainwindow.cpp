#include "mainwindow.h"

#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QInputDialog>
#include <QDialog>
#include <QFormLayout>
#include <QTextEdit>
#include <QDateEdit>
#include <QDialogButtonBox>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QMenu>
#include <QAction>
#include <QGroupBox>
#include <QAbstractItemView>
#include <QDate>
#include <QApplication>
#include <QStatusBar>
#include <QCheckBox>
#include <QTimer>
#include <QSettings>
#include <QPalette>
#include <QColor>

static QString keQString(const string& teks) {
    return QString::fromStdString(teks);
}

static string keString(const QString& teks) {
    return teks.toStdString();
}

void aturTombol(QPushButton *tombol) {
    tombol->setMinimumHeight(38);
    tombol->setStyleSheet(
        "QPushButton{background:#315D9B;color:white;"
        "font-weight:bold;padding:8px 16px;border-radius:6px;}"
        "QPushButton:hover{background:#244879;}"
    );
}

void aturStyleTabel(QTableWidget *tabel) {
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

QGroupBox* buatKartuDashboard(const QString& nama, QLabel *angka,
                              const QString& warna) {
    QGroupBox *box = new QGroupBox(nama);
    box->setMinimumHeight(120);
    box->setStyleSheet(
        "QGroupBox {"
        "background-color:" + warna + ";"
        "border:none;"
        "border-radius:12px;"
        "margin-top:8px;"
        "padding:12px;"
        "font-size:13px;"
        "font-weight:bold;"
        "color:#40516A;"
        "}"
        "QGroupBox::title {"
        "subcontrol-origin:margin;"
        "left:12px;"
        "padding:0 4px;"
        "}"
    );

    QVBoxLayout *v = new QVBoxLayout(box);
    angka->setStyleSheet(
        "font-size:32px;"
        "font-weight:bold;"
        "color:#263B59;"
    );
    v->addWidget(angka);
    v->addStretch();

    return box;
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

QWidget* MainWindow::buatDashboard() {
    QWidget *w = new QWidget;
    QVBoxLayout *lay = new QVBoxLayout(w);

    lay->setContentsMargins(25, 25, 25, 25);
    lay->setSpacing(16);

    QLabel *judul = new QLabel("Halo, Mahasiswa!");
    judul->setStyleSheet(
        "font-size:27px;"
        "font-weight:bold;"
        "color:#263B59;"
    );
    QLabel *deskripsi = new QLabel(
        "Kelola tugas kuliahmu dengan lebih mudah dan teratur."
    );
    deskripsi->setStyleSheet(
        "font-size:13px;"
        "color:#7A8799;"
    );
    lay->addWidget(judul);
    lay->addWidget(deskripsi);

    QGridLayout *grid = new QGridLayout;
    grid->setSpacing(15);

    totalLabel = new QLabel("0");
    belumLabel = new QLabel("0");
    prosesLabel = new QLabel("0");
    selesaiLabel = new QLabel("0");
    grid->addWidget(
        buatKartuDashboard("Total Tugas", totalLabel, "#E4EDFA"),
        0, 0
    );
    grid->addWidget(
        buatKartuDashboard("Belum Dikerjakan", belumLabel, "#FBE5E5"),
        0, 1
    );
    grid->addWidget(
        buatKartuDashboard("Sedang Dikerjakan", prosesLabel, "#FFF1CC"),
        0, 2
    );
    grid->addWidget(
        buatKartuDashboard("Selesai", selesaiLabel, "#DDF3E4"),
        0, 3
    );
    lay->addLayout(grid);

    QLabel *sub = new QLabel("Tugas Terdekat");

    sub->setStyleSheet(
        "font-size:19px;"
        "font-weight:bold;"
        "color:#263B59;"
        "margin-top:10px;"
    );
    lay->addWidget(sub);

    QTableWidget *tabel = new QTableWidget(0, 5);
    tabel->setObjectName("tabelDashboard");
    tabel->setHorizontalHeaderLabels({
        "Nama Tugas",
        "Mata Kuliah",
        "Deadline",
        "Prioritas",
        "Status"
    });
    tabel->setMinimumHeight(220);
    aturStyleTabel(tabel);
    lay->addWidget(tabel, 1);
    return w;
}

QWidget* MainWindow::buatDaftarTugas() {
    QWidget *w = new QWidget;
    QVBoxLayout *lay = new QVBoxLayout(w);
    QHBoxLayout *header = new QHBoxLayout;
    QLabel *judul = new QLabel("Daftar Tugas");
    judul->setStyleSheet(
        "font-size:24px;"
        "font-weight:bold;"
        "color:#263B59;"
    );

    QPushButton *tambah = new QPushButton("+ Tambah Tugas");
    aturTombol(tambah);
    header->addWidget(judul);
    header->addStretch();
    header->addWidget(tambah);

    lay->addLayout(header);

    QHBoxLayout *baris = new QHBoxLayout;

    cariInput = new QLineEdit;
    cariInput->setPlaceholderText(
        "Cari nama tugas atau mata kuliah..."
    );
    filterStatus = new QComboBox;
    filterStatus->addItems({
        "Semua",
        "Belum Dikerjakan",
        "Sedang Dikerjakan",
        "Selesai"
    });
    filterPrioritas = new QComboBox;
    filterPrioritas->addItems({
        "Semua Prioritas",
        "Prioritas 1",
        "Prioritas 2",
        "Prioritas 3"
    });
    urutCombo = new QComboBox;
    urutCombo->addItems({
        "Urutkan: Default",
        "Deadline",
        "Prioritas"
    });
    baris->addWidget(cariInput, 2);
    baris->addWidget(filterStatus);
    baris->addWidget(filterPrioritas);
    baris->addWidget(urutCombo);

    lay->addLayout(baris);

    tabelTugas = new QTableWidget(0, 6);
    tabelTugas->setHorizontalHeaderLabels({
        "ID",
        "Nama Tugas",
        "Mata Kuliah",
        "Deadline",
        "Prioritas",
        "Status"
    });
    tabelTugas->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
    );
    tabelTugas->setSelectionBehavior(
        QAbstractItemView::SelectRows
    );
    tabelTugas->setSelectionMode(
        QAbstractItemView::SingleSelection
    );
    tabelTugas->setEditTriggers(
        QAbstractItemView::NoEditTriggers
    );
    lay->addWidget(tabelTugas);

    QHBoxLayout *aksi = new QHBoxLayout;
    QPushButton *edit = new QPushButton("Edit");
    QPushButton *hapus = new QPushButton("Hapus");
    QPushButton *status = new QPushButton("Ubah Status");
    QPushButton *detail = new QPushButton("Detail");

    aksi->addWidget(edit);
    aksi->addWidget(hapus);
    aksi->addWidget(status);
    aksi->addWidget(detail);
    aksi->addStretch();

    lay->addLayout(aksi);

    connect(tambah, &QPushButton::clicked,
            this, &MainWindow::tambahDialog);
    connect(edit, &QPushButton::clicked,
            this, &MainWindow::editTugasTerpilih);
    connect(hapus, &QPushButton::clicked,
            this, &MainWindow::hapusTugasTerpilih);
    connect(status, &QPushButton::clicked,
            this, &MainWindow::ubahStatusTerpilih);
    connect(detail, &QPushButton::clicked,
            this, &MainWindow::tampilkanDetailTerpilih);
    connect(cariInput, &QLineEdit::textChanged,
            this, &MainWindow::cariDanFilter);
    connect(filterStatus, &QComboBox::currentTextChanged,
            this, &MainWindow::cariDanFilter);
    connect(filterPrioritas, &QComboBox::currentTextChanged,
            this, &MainWindow::cariDanFilter);
    connect(urutCombo, &QComboBox::currentIndexChanged,
            this, &MainWindow::aturPengurutan);
    return w;
}

QWidget* MainWindow::buatHistory() {
    QWidget *w = new QWidget;
    QVBoxLayout *lay = new QVBoxLayout(w);

    lay->setContentsMargins(25, 25, 25, 25);
    lay->setSpacing(16);

    QLabel *judul = new QLabel("Riwayat Tugas");
    judul->setStyleSheet(
        "font-size:27px;"
        "font-weight:bold;"
        "color:#263B59;"
    );
    QLabel *deskripsi = new QLabel(
        "Lihat kembali tugas-tugas yang telah berhasil kamu selesaikan."
    );
    deskripsi->setStyleSheet(
        "font-size:13px;"
        "color:#7A8799;"
    );
    lay->addWidget(judul);
    lay->addWidget(deskripsi);

    QGroupBox *info = new QGroupBox("Informasi Riwayat");
    info->setMinimumHeight(85);
    info->setStyleSheet(
        "QGroupBox {"
        "background-color:#DDF3E4;"
        "border:none;"
        "border-radius:10px;"
        "margin-top:8px;"
        "padding:12px;"
        "font-size:13px;"
        "font-weight:bold;"
        "color:#315D49;"
        "}"
        "QGroupBox::title {"
        "subcontrol-origin:margin;"
        "left:12px;"
        "padding:0 4px;"
        "}"
    );
    QVBoxLayout *infoLayout = new QVBoxLayout(info);
    QLabel *keterangan = new QLabel(
        "Di sini kamu dapat melihat kembali tugas-tugas "
        "yang sudah berstatus Selesai."
    );
    keterangan->setWordWrap(true);
    keterangan->setStyleSheet(
        "font-size:13px;"
        "color:#40516A;"
        "font-weight:normal;"
    );
    infoLayout->addWidget(keterangan);
    lay->addWidget(info);

    tabelHistory = new QTableWidget(0, 5);
    tabelHistory->setHorizontalHeaderLabels({
        "ID",
        "Nama Tugas",
        "Mata Kuliah",
        "Deadline",
        "Prioritas"
    });
    tabelHistory->setMinimumHeight(250);
    aturStyleTabel(tabelHistory);
    lay->addWidget(tabelHistory, 1);
    return w;
}

QWidget* MainWindow::buatPengaturan() {
    QWidget *w = new QWidget;
    QVBoxLayout *lay = new QVBoxLayout(w);
    lay->setContentsMargins(25, 25, 25, 25);
    lay->setSpacing(18);

    QLabel *judul = new QLabel("Pengaturan");
    judul->setStyleSheet(
        "font-size:27px;"
        "font-weight:bold;"
        "color:#263B59;"
    );
    QLabel *deskripsi = new QLabel(
        "Atur pengingat dan kelola data tugasmu."
    );
    deskripsi->setStyleSheet(
        "font-size:13px;"
        "color:#7A8799;"
    );
    lay->addWidget(judul);
    lay->addWidget(deskripsi);

    // Pengaturan tema aplikasi.
    QGroupBox *tema = new QGroupBox("Tampilan Aplikasi");
    QVBoxLayout *temaLay = new QVBoxLayout(tema);
    QLabel *labelTema = new QLabel("Pilih tema aplikasi:");
    QComboBox *pilihanTema = new QComboBox;
    pilihanTema->addItems({"Terang", "Gelap"});

    QSettings pengaturanTema("Taskly", "Taskly");
    pilihanTema->setCurrentText(
        pengaturanTema.value("tema", "Terang").toString()
    );
    pilihanTema->setMinimumHeight(35);
    temaLay->addWidget(labelTema);
    temaLay->addWidget(pilihanTema);
    lay->addWidget(tema);

    connect(pilihanTema, &QComboBox::currentTextChanged,
            this, &MainWindow::simpanPilihanTema);

    QGroupBox *pengingat = new QGroupBox("Pengingat Tugas");

    pengingat->setStyleSheet(
        "QGroupBox {"
        "background:white;"
        "border:1px solid #E0E6EF;"
        "border-radius:10px;"
        "margin-top:10px;"
        "padding:15px;"
        "font-size:14px;"
        "font-weight:bold;"
        "color:#263B59;"
        "}"
        "QGroupBox::title {"
        "subcontrol-origin:margin;"
        "left:12px;"
        "padding:0 5px;"
        "}"
    );
    QVBoxLayout *pengingatLay = new QVBoxLayout(pengingat);
    QSettings pengaturan("Taskly", "Taskly");
    QCheckBox *aktifPengingat =
        new QCheckBox("Aktifkan pengingat tugas");

    aktifPengingat->setChecked(
        pengaturan.value("pengingat/aktif", false).toBool()
    );
    aktifPengingat->setStyleSheet(
        "font-size:13px;"
        "color:#40516A;"
        "padding:5px;"
    );
    QHBoxLayout *waktuLay = new QHBoxLayout;
    QLabel *labelWaktu = new QLabel(
        "Ingatkan sebelum deadline:"
    );
    labelWaktu->setStyleSheet(
        "font-size:13px;"
        "color:#40516A;"
    );
    QComboBox *pilihanWaktu = new QComboBox;
    pilihanWaktu->addItems({
        "1 hari sebelumnya",
        "2 hari sebelumnya",
        "3 hari sebelumnya"
    });
    pilihanWaktu->setCurrentIndex(
        pengaturan.value("pengingat/waktu", 2).toInt()
    );
    pilihanWaktu->setMinimumHeight(35);
    waktuLay->addWidget(labelWaktu);
    waktuLay->addWidget(pilihanWaktu);
    waktuLay->addStretch();
    pengingatLay->addWidget(aktifPengingat);
    pengingatLay->addLayout(waktuLay);

    connect(aktifPengingat, &QCheckBox::toggled,
            this, &MainWindow::simpanStatusPengingat);
    connect(pilihanWaktu, &QComboBox::currentIndexChanged,
            this, &MainWindow::simpanWaktuPengingat);
    lay->addWidget(pengingat);

    QGroupBox *data = new QGroupBox("Pengelolaan Data");
    data->setStyleSheet(
        "QGroupBox {"
        "background:white;"
        "border:1px solid #E0E6EF;"
        "border-radius:10px;"
        "margin-top:10px;"
        "padding:15px;"
        "font-size:14px;"
        "font-weight:bold;"
        "color:#263B59;"
        "}"
        "QGroupBox::title {"
        "subcontrol-origin:margin;"
        "left:12px;"
        "padding:0 5px;"
        "}"
    );
    QVBoxLayout *dataLay = new QVBoxLayout(data);
    QLabel *keteranganData = new QLabel(
        "Simpan atau pindahkan data tugas menggunakan file CSV."
    );
    keteranganData->setWordWrap(true);
    keteranganData->setStyleSheet(
        "font-size:13px;"
        "color:#7A8799;"
        "font-weight:normal;"
    );
    QHBoxLayout *tombolLay = new QHBoxLayout;
    QPushButton *ekspor = new QPushButton("Ekspor Data CSV");
    QPushButton *impor = new QPushButton("Impor Data CSV");

    ekspor->setMinimumHeight(40);
    impor->setMinimumHeight(40);
    ekspor->setStyleSheet(
        "QPushButton {"
        "background:#315D9B;"
        "color:white;"
        "font-weight:bold;"
        "border:none;"
        "border-radius:6px;"
        "padding:8px 15px;"
        "}"
        "QPushButton:hover {"
        "background:#244879;"
        "}"
    );
    impor->setStyleSheet(
        "QPushButton {"
        "background:#E4EDFA;"
        "color:#315D9B;"
        "font-weight:bold;"
        "border:none;"
        "border-radius:6px;"
        "padding:8px 15px;"
        "}"
        "QPushButton:hover {"
        "background:#D5E2F5;"
        "}"
    );
    tombolLay->addWidget(ekspor);
    tombolLay->addWidget(impor);
    dataLay->addWidget(keteranganData);
    dataLay->addLayout(tombolLay);

    connect(ekspor, &QPushButton::clicked,
            this, &MainWindow::eksporDataCSV);
    connect(impor, &QPushButton::clicked,
            this, &MainWindow::imporDataCSV);
    lay->addWidget(data);

    QLabel *info = new QLabel(
        "TASKLY\n"
        "Smart Student Task Manager\n"
        "Proyek UAS Dasar Pemrograman"
    );
    info->setStyleSheet(
        "background:#E4EDFA;"
        "color:#263B59;"
        "font-size:13px;"
        "padding:18px;"
        "border-radius:8px;"
    );
    lay->addWidget(info);
    lay->addStretch();
    return w;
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

void MainWindow::simpanPilihanTema(const QString& temaDipilih) {
    QSettings setting("Taskly", "Taskly");
    setting.setValue("tema", temaDipilih);
    aturTema(temaDipilih);
}

void MainWindow::simpanStatusPengingat(bool aktif) {
    QSettings setting("Taskly", "Taskly");
    setting.setValue("pengingat/aktif", aktif);
}

void MainWindow::simpanWaktuPengingat(int indeks) {
    QSettings setting("Taskly", "Taskly");
    setting.setValue("pengingat/waktu", indeks);
}

void MainWindow::eksporDataCSV() {
    QString path = QFileDialog::getSaveFileName(
        this, "Ekspor Data", "Tasks.csv", "CSV (*.csv)"
    );

    if (!path.isEmpty()) {
        simpanData(daftarTugas, path.toStdString());
        QMessageBox::information(this, "Berhasil", "Data berhasil diekspor.");
    }
}

void MainWindow::imporDataCSV() {
    QString path = QFileDialog::getOpenFileName(
        this, "Impor Data", "", "CSV (*.csv)"
    );

    if (path.isEmpty()) {
        return;
    }

    vector<Task> dataBaru;
    bacaData(dataBaru, path.toStdString());
    daftarTugas = dataBaru;
    idBerikutnya = 1;

    for (const Task& t : daftarTugas) {
        idBerikutnya = qMax(idBerikutnya, t.idTugas + 1);
    }

    simpan();
    refreshSemua();
    QMessageBox::information(this, "Berhasil", "Data berhasil diimpor.");
}

void MainWindow::isiTabel(QTableWidget *tabel, const vector<Task>& data, bool history) {
    tabel->setRowCount(0);

    for (const Task& t : data) {
        int row = tabel->rowCount();
        tabel->insertRow(row);
        tabel->setItem(row, 0,
            new QTableWidgetItem(QString::number(t.idTugas)));
        tabel->setItem(row, 1,
            new QTableWidgetItem(keQString(t.namaTugas)));
        tabel->setItem(row, 2,
            new QTableWidgetItem(keQString(t.kodeMataKuliah)));
        tabel->setItem(row, 3,
            new QTableWidgetItem(keQString(t.deadline)));
        tabel->setItem(row, 4,
            new QTableWidgetItem(
                t.prioritas == 1 ? "Tinggi" :
                (t.prioritas == 2 ? "Sedang" : "Rendah")
            ));
        if (!history) {
            tabel->setItem(row, 5,
                new QTableWidgetItem(keQString(t.status)));
        }
    }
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
            if (urut.size() > 5) urut.resize(5);
            dash->setRowCount(0);
            for (const Task& t : urut) {
                int r = dash->rowCount();
                dash->insertRow(r);
                dash->setItem(r, 0, new QTableWidgetItem(keQString(t.namaTugas)));
                dash->setItem(r, 1, new QTableWidgetItem(keQString(t.kodeMataKuliah)));
                dash->setItem(r, 2, new QTableWidgetItem(keQString(t.deadline)));
                dash->setItem(r, 3, new QTableWidgetItem(t.prioritas == 1 ? "Tinggi" : (t.prioritas == 2 ? "Sedang" : "Rendah")));
                dash->setItem(r, 4, new QTableWidgetItem(keQString(t.status)));
            }
        }
    }
}

void MainWindow::tambahDialog() {
    QDialog dialog(this);

    dialog.setWindowTitle("Tambah Tugas");
    dialog.setMinimumWidth(450);
    dialog.setStyleSheet(
        "QDialog {"
        "background-color:#F7F9FC;"
        "}"
        "QLabel {"
        "color:#263B59;"
        "font-size:13px;"
        "}"
        "QLineEdit, QTextEdit, QDateEdit, QComboBox {"
        "background:white;"
        "border:1px solid #D5DEEA;"
        "border-radius:6px;"
        "padding:8px;"
        "font-size:13px;"
        "color:#263B59;"
        "}"
        "QLineEdit:focus, QTextEdit:focus, "
        "QDateEdit:focus, QComboBox:focus {"
        "border:1px solid #315D9B;"
        "}"
        "QPushButton {"
        "min-width:90px;"
        "min-height:32px;"
        "border-radius:6px;"
        "padding:5px 12px;"
        "font-weight:bold;"
        "}"
    );
    QFormLayout *form = new QFormLayout(&dialog);
    form->setContentsMargins(25, 25, 25, 20);
    form->setSpacing(15);
    form->setLabelAlignment(Qt::AlignLeft);
    form->setFieldGrowthPolicy(
        QFormLayout::ExpandingFieldsGrow
    );
    QLineEdit *nama = new QLineEdit;
    nama->setPlaceholderText("Masukkan nama tugas");
    QLineEdit *mataKuliah = new QLineEdit;
    mataKuliah->setPlaceholderText("Masukkan nama mata kuliah");
    QTextEdit *deskripsi = new QTextEdit;
    deskripsi->setPlaceholderText("Tambahkan deskripsi tugas...");
    deskripsi->setFixedHeight(85);
    QDateEdit *deadline = new QDateEdit;
    deadline->setCalendarPopup(true);
    deadline->setDate(QDate::currentDate());
    deadline->setDisplayFormat("dd MMMM yyyy");
    QComboBox *prioritas = new QComboBox;
    prioritas->addItems({
        "Tinggi",
        "Sedang",
        "Rendah"
    });
    QComboBox *status = new QComboBox;
    status->addItems({
        "Belum Dikerjakan",
        "Sedang Dikerjakan",
        "Selesai"
    });
    form->addRow("Nama Tugas:", nama);
    form->addRow("Mata Kuliah:", mataKuliah);
    form->addRow("Deskripsi:", deskripsi);
    form->addRow("Deadline:", deadline);
    form->addRow("Prioritas:", prioritas);
    form->addRow("Status:", status);

    QDialogButtonBox *tombol = new QDialogButtonBox(
        QDialogButtonBox::Save |
        QDialogButtonBox::Cancel
    );
    tombol->button(QDialogButtonBox::Save)
        ->setText("Simpan");
    tombol->button(QDialogButtonBox::Cancel)
        ->setText("Batal");
    tombol->button(QDialogButtonBox::Save)
        ->setStyleSheet(
            "background:#315D9B;"
            "color:white;"
            "border:none;"
        );
    tombol->button(QDialogButtonBox::Cancel)
        ->setStyleSheet(
            "background:#E4EDFA;"
            "color:#315D9B;"
            "border:none;"
        );
    form->addRow(tombol);

    connect(tombol, &QDialogButtonBox::accepted,
            &dialog, &QDialog::accept);
    connect(tombol, &QDialogButtonBox::rejected,
            &dialog, &QDialog::reject);

    QSettings pengaturanTema("Taskly", "Taskly");
    aturTema(pengaturanTema.value("tema", "Terang").toString());

    if (dialog.exec() != QDialog::Accepted)
        return;

    if (nama->text().trimmed().isEmpty() ||
        mataKuliah->text().trimmed().isEmpty()) {
        QMessageBox::warning(
            this,
            "Input Belum Lengkap",
            "Nama tugas dan mata kuliah wajib diisi."
        );
        return;
    }
    Task t;
    t.idTugas = idBerikutnya++;
    t.namaTugas = keString(nama->text().trimmed());
    t.kodeMataKuliah = keString(mataKuliah->text().trimmed());
    t.deskripsi = keString(deskripsi->toPlainText());
    t.deadline = keString(
        deadline->date().toString("yyyy-MM-dd")
    );
    t.prioritas = prioritas->currentIndex() + 1;
    t.status = keString(status->currentText());

    if (tambahTugas(t, daftarTugas)) {
        simpan();
        refreshSemua();
        QMessageBox::information(
            this,
            "Berhasil",
            "Tugas berhasil ditambahkan."
        );
    }
}

void MainWindow::editTugasTerpilih() {
    int id = idDariTabel(tabelTugas);
    if (id < 0) {
        QMessageBox::warning(this, "Pilih tugas", "Pilih tugas yang ingin diedit terlebih dahulu.");
        return;
    }

    Task lama;
    bool ditemukan = false;
    for (const Task& t : daftarTugas) if (t.idTugas == id) { lama = t; ditemukan = true; break; }
    if (!ditemukan) return;

    QDialog dialog(this);
    dialog.setWindowTitle("Edit Tugas");
    QFormLayout form(&dialog);
    QLineEdit nama(keQString(lama.namaTugas)), mataKuliah(keQString(lama.kodeMataKuliah));
    QTextEdit deskripsi;
    deskripsi.setPlainText(keQString(lama.deskripsi));
    QDateEdit deadline;
    deadline.setCalendarPopup(true);
    deadline.setDate(QDate::fromString(keQString(lama.deadline), "yyyy-MM-dd"));
    QComboBox prioritas, status;
    prioritas.addItems({"Tinggi", "Sedang", "Rendah"});
    prioritas.setCurrentIndex(lama.prioritas - 1);
    status.addItems({"Belum Dikerjakan", "Sedang Dikerjakan", "Selesai"});
    status.setCurrentText(keQString(lama.status));

    form.addRow("Nama Tugas:", &nama);
    form.addRow("Mata Kuliah:", &mataKuliah);
    form.addRow("Deskripsi:", &deskripsi);
    form.addRow("Deadline:", &deadline);
    form.addRow("Prioritas:", &prioritas);
    form.addRow("Status:", &status);
    QDialogButtonBox tombol(QDialogButtonBox::Save | QDialogButtonBox::Cancel);
    form.addRow(&tombol);
    connect(&tombol, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(&tombol, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    QSettings pengaturanTema("Taskly", "Taskly");
    aturTema(pengaturanTema.value("tema", "Terang").toString());

    if (dialog.exec() != QDialog::Accepted) return;
    if (nama.text().trimmed().isEmpty() || mataKuliah.text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Input belum lengkap", "Nama tugas dan mata kuliah wajib diisi.");
        return;
    }

    Task baru;
    baru.idTugas = id;
    baru.namaTugas = keString(nama.text().trimmed());
    baru.kodeMataKuliah = keString(mataKuliah.text().trimmed());
    baru.deskripsi = keString(deskripsi.toPlainText());
    baru.deadline = keString(deadline.date().toString("yyyy-MM-dd"));
    baru.prioritas = prioritas.currentIndex() + 1;
    baru.status = keString(status.currentText());

    if (editTugas(daftarTugas, id, baru)) {
        simpan();
        refreshSemua();
        QMessageBox::information(this, "Berhasil", "Informasi tugas berhasil diperbarui.");
    }
}

void MainWindow::hapusTugasTerpilih() {
    int id = idDariTabel(tabelTugas);
    if (id < 0) {
        QMessageBox::warning(this, "Pilih tugas", "Pilih tugas yang ingin dihapus.");
        return;
    }
    if (QMessageBox::question(this, "Konfirmasi", "Yakin ingin menghapus tugas ini?") != QMessageBox::Yes)
        return;

    if (hapusTugas(daftarTugas, id)) {
        simpan();
        refreshSemua();
        QMessageBox::information(this, "Berhasil", "Tugas berhasil dihapus.");
    }
}

void MainWindow::ubahStatusTerpilih() {
    int id = idDariTabel(tabelTugas);
    if (id < 0) {
        QMessageBox::warning(this, "Pilih tugas", "Pilih tugas terlebih dahulu.");
        return;
    }
    QStringList pilihan = {"Belum Dikerjakan", "Sedang Dikerjakan", "Selesai"};
    bool ok = false;
    QString status = QInputDialog::getItem(this, "Update Status", "Pilih status baru:", pilihan, 0, false, &ok);
    if (!ok) return;

    if (updateStatus(daftarTugas, id, keString(status))) {
        simpan();
        refreshSemua();
    }
}

void MainWindow::tampilkanDetailTerpilih() {
    int id = idDariTabel(tabelTugas);
    if (id < 0) {
        QMessageBox::warning(this, "Pilih tugas", "Pilih tugas untuk melihat detail.");
        return;
    }
    for (const Task& t : daftarTugas) {
        if (t.idTugas == id) {
            QString info = "Nama Tugas: " + keQString(t.namaTugas) +
                "\nMata Kuliah: " + keQString(t.kodeMataKuliah) +
                "\nDeskripsi: " + keQString(t.deskripsi) +
                "\nDeadline: " + keQString(t.deadline) +
                "\nPrioritas: " + QString::number(t.prioritas) +
                "\nStatus: " + keQString(t.status);
            QMessageBox::information(this, "Detail Tugas", info);
            return;
        }
    }
}

void MainWindow::cariDanFilter() {
    vector<Task> hasil = daftarTugas;
    if (!cariInput->text().trimmed().isEmpty())
        hasil = cariTugas(hasil, keString(cariInput->text().trimmed()));

    if (filterStatus->currentText() != "Semua")
        hasil = filterTugas(hasil, keString(filterStatus->currentText()));

    if (filterPrioritas->currentIndex() > 0)
        hasil = filterTugas(hasil, keString(filterPrioritas->currentText()));

    isiTabel(tabelTugas, hasil, false);
}

void MainWindow::simpan() {
    simpanData(daftarTugas, namaFile.toStdString());
}

void MainWindow::aturTema(const QString& tema) {
    bool gelap = (tema == "Gelap");

    // Mengatur warna dasar aplikasi untuk tema terang dan gelap.
    QPalette pal;

    if (gelap) {
        pal.setColor(QPalette::Window, QColor("#1B2029"));
        pal.setColor(QPalette::WindowText, QColor("#E6EDF7"));
        pal.setColor(QPalette::Base, QColor("#252B36"));
        pal.setColor(QPalette::AlternateBase, QColor("#202733"));
        pal.setColor(QPalette::Text, QColor("#E6EDF7"));
        pal.setColor(QPalette::Button, QColor("#29384D"));
        pal.setColor(QPalette::ButtonText, QColor("#E6EDF7"));
    } else {
        pal.setColor(QPalette::Window, QColor("#F7F9FC"));
        pal.setColor(QPalette::WindowText, QColor("#263B59"));
        pal.setColor(QPalette::Base, QColor("#FFFFFF"));
        pal.setColor(QPalette::AlternateBase, QColor("#F5F8FC"));
        pal.setColor(QPalette::Text, QColor("#263B59"));
        pal.setColor(QPalette::Button, QColor("#E4EDFA"));
        pal.setColor(QPalette::ButtonText, QColor("#263B59"));
    }

    // Aksen biru dipakai pada kedua tema.
    pal.setColor(QPalette::Highlight, QColor("#315D9B"));
    pal.setColor(QPalette::HighlightedText, QColor("#FFFFFF"));
    QApplication::setPalette(pal);
    if (gelap) {
        qApp->setStyleSheet(
            "QWidget { background-color:#1B2029; color:#E6EDF7; }"
            "QLineEdit, QTextEdit, QDateEdit, QComboBox {"
            "background-color:#252B36; color:#E6EDF7;"
            "border:1px solid #465367; }"
        );
    } else {
        qApp->setStyleSheet("");
    }

    // Simpan style asli setiap widget agar tema dapat diganti bolak-balik.
    QStringList warnaTerang = {
        "#F7F9FC", "#E7EEF9", "#E4EDFA", "#F5F8FC",
        "#E0E6EF", "#EDF0F5", "#D5DEEA", "#D5E2F5",
        "#DCE5F2", "#C9D7EA", "#263B59", "#40516A",
        "#7A8799", "#DDF3E4", "#FBE5E5", "#FFF1CC",
        "#315D49"
    };
    QStringList warnaGelap = {
        "#1B2029", "#252F40", "#29384D", "#202733",
        "#3A4658", "#303A49", "#465367", "#34445C",
        "#34445C", "#40516A", "#E6EDF7", "#C5D0E0",
        "#A1AEC0", "#263D34", "#452D35", "#463B26",
        "#A7D7B5"
    };

    QList<QWidget*> semuaWidget = findChildren<QWidget*>();
    semuaWidget.prepend(this);

    for (QWidget *widget : semuaWidget) {
        if (!widget->property("styleTerangDisimpan").toBool()) {
            widget->setProperty("styleTerangAsli", widget->styleSheet());
            widget->setProperty("styleTerangDisimpan", true);
        }

        QString style = widget->property("styleTerangAsli").toString();
        if (gelap) {
            for (int i = 0; i < warnaTerang.size(); ++i)
                style.replace(warnaTerang[i], warnaGelap[i], Qt::CaseInsensitive);

            style.replace("background-color:white", "background-color:#252B36", Qt::CaseInsensitive);
            style.replace("background:white", "background:#252B36", Qt::CaseInsensitive);
        }
        widget->setStyleSheet(style);
    }
}

void MainWindow::perbaruiPrioritasOtomatis() { //Fitur Baru Buat Level Prioritasnya Jadi Otomatis KeUpdate
    QDate hariIni = QDate::currentDate();
    bool adaPerubahan = false;

    for (Task& t : daftarTugas) {
        if (t.status == "Selesai") continue;

        QDate tglDeadline = QDate::fromString(
            keQString(t.deadline), "yyyy-MM-dd"
        );
        if (!tglDeadline.isValid()) continue;

        int sisaHari = hariIni.daysTo(tglDeadline);
        int prioritasBaru;

        if (sisaHari <= 2) {
            prioritasBaru = 1; // Tinggi
        } else if (sisaHari <= 5) {
            prioritasBaru = 2; // Sedang
        } else {
            prioritasBaru = 3; // Rendah
        }

        if (t.prioritas != prioritasBaru) {
            t.prioritas = prioritasBaru;
            adaPerubahan = true;
        }
    }

    if (adaPerubahan) {
        simpan();
    }
}


void MainWindow::cekPengingat() {
    perbaruiPrioritasOtomatis(); 
    refreshSemua();              

    QSettings pengaturan("Taskly", "Taskly");
    bool aktif = pengaturan.value(
        "pengingat/aktif", false
    ).toBool();

    if (!aktif) return;
    int hariIngatkan = pengaturan.value(
        "pengingat/waktu", 2
    ).toInt() + 1;

    QDate hariIni = QDate::currentDate();
    for (const Task& t : daftarTugas) {
        if (t.status == "Selesai")
            continue;
        QDate deadline = QDate::fromString(
            keQString(t.deadline), "yyyy-MM-dd"
        );
        if (!deadline.isValid())
            continue;
        int selisih = hariIni.daysTo(deadline);

        if (selisih >= 0 && selisih <= hariIngatkan) {
            QString kunci = "pengingat/terakhir/" +
                            QString::number(t.idTugas);
            QString tanggalHariIni =
                hariIni.toString("yyyy-MM-dd");
            if (pengaturan.value(kunci).toString()
                == tanggalHariIni)
                continue;
            pengaturan.setValue(kunci, tanggalHariIni);
            QMessageBox::information(
                this,
                "Pengingat Tugas",
                "Tugas: " + keQString(t.namaTugas) +
                "\nDeadline: " + keQString(t.deadline) +
                "\nSegera selesaikan tugasmu!"
            );
        }
    }
}
int MainWindow::idDariTabel(QTableWidget *tabel) const {
    int baris = tabel->currentRow();

    if (baris < 0) {
        return -1;
    }

    return tabel->item(baris, 0)->text().toInt();
}
