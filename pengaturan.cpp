#include "mainwindow.h"
#include "konversi.h"

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QGroupBox>
#include <QComboBox>
#include <QCheckBox>
#include <QPushButton>
#include <QSettings>
#include <QFileDialog>
#include <QMessageBox>
#include <QApplication>
#include <QPalette>
#include <QColor>
#include <QDate>
#include <QStringList>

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
