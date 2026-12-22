#include "mainwindow.h"

#include <QWidget>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QGroupBox>
#include <QTableWidget>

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

    QTableWidget *tabel = new QTableWidget(0, 6);
    tabel->setObjectName("tabelDashboard");
    tabel->setHorizontalHeaderLabels({
        "Nama Tugas",
        "Mata Kuliah",
        "Nama Dosen",
        "Deadline",
        "Prioritas",
        "Status"
    });
    tabel->setMinimumHeight(220);
    aturStyleTabel(tabel);
    lay->addWidget(tabel, 1);
    return w;
}
