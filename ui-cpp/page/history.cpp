#include "mainwindow.h"

#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QGroupBox>
#include <QTableWidget>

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
        "Nama Dosen",
        "Deadline",
        "Prioritas"
    });
    tabelHistory->setMinimumHeight(250);
    aturStyleTabel(tabelHistory);
    lay->addWidget(tabelHistory, 1);
    return w;
}
