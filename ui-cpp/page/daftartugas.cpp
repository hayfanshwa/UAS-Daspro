
#include "mainwindow.h"
#include "konversi.h"

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QComboBox>
#include <QTableWidget>
#include <QHeaderView>
#include <QAbstractItemView>
#include <QMessageBox>
#include <QInputDialog>
#include <QDialog>
#include <QFormLayout>
#include <QTextEdit>
#include <QDateEdit>
#include <QDialogButtonBox>
#include <QDate>
#include <QSettings>

int hitungPrioritas(const QDate& tanggalDeadline) {
    int sisaHari = QDate::currentDate().daysTo(tanggalDeadline);

    if (sisaHari <= 2) {
        return 1; // Tinggi
    }
    else if (sisaHari <= 5) {
        return 2; // Sedang
    }
    else {
        return 3; // Rendah
    }
}

void aturTombol(QPushButton *tombol) {
    tombol->setMinimumHeight(38);
    tombol->setStyleSheet(
        "QPushButton{background:#315D9B;color:white;"
        "font-weight:bold;padding:8px 16px;border-radius:6px;}"
        "QPushButton:hover{background:#244879;}"
        );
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

    tabelTugas = new QTableWidget(0, 7);

    tabelTugas->setHorizontalHeaderLabels({
        "ID",
        "Nama Tugas",
        "Mata Kuliah",
        "Nama Dosen",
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

void MainWindow::isiTabel(
    QTableWidget *tabel,
    const vector<Task>& data,
    bool history
    ) {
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
                       new QTableWidgetItem(keQString(t.dosenPengampu)));

        tabel->setItem(row, 4,
                       new QTableWidgetItem(keQString(t.deadline)));

        tabel->setItem(row, 5,
                       new QTableWidgetItem(
                           t.prioritas == 1 ? "Tinggi" :
                               (t.prioritas == 2 ? "Sedang" : "Rendah")
                           )
                       );

        if (!history) {
            tabel->setItem(row, 6,
                           new QTableWidgetItem(keQString(t.status)));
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

    QLineEdit *dosen = new QLineEdit;
    dosen->setPlaceholderText("Masukkan nama dosen pengampu");

    QTextEdit *deskripsi = new QTextEdit;
    deskripsi->setPlaceholderText("Tambahkan deskripsi tugas...");
    deskripsi->setFixedHeight(85);

    QDateEdit *deadline = new QDateEdit;
    deadline->setCalendarPopup(true);
    deadline->setDate(QDate::currentDate());
    deadline->setDisplayFormat("dd MMMM yyyy");

    QComboBox *status = new QComboBox;
    status->addItems({
        "Belum Dikerjakan",
        "Sedang Dikerjakan",
        "Selesai"
    });

    form->addRow("Nama Tugas:", nama);
    form->addRow("Mata Kuliah:", mataKuliah);
    form->addRow("Dosen Pengampu:", dosen);
    form->addRow("Deskripsi:", deskripsi);
    form->addRow("Deadline:", deadline);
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

    aturTema(
        pengaturanTema.value("tema", "Terang").toString()
        );

    if (dialog.exec() != QDialog::Accepted)
        return;

    if (nama->text().trimmed().isEmpty() ||
        mataKuliah->text().trimmed().isEmpty() ||
        dosen->text().trimmed().isEmpty()) {

        QMessageBox::warning(
            this,
            "Input Belum Lengkap",
            "Nama tugas, mata kuliah, dan dosen pengampu wajib diisi."
            );

        return;
    }

    Task t;

    t.idTugas = idBerikutnya++;

    t.namaTugas = keString(nama->text().trimmed());

    t.kodeMataKuliah = keString(mataKuliah->text().trimmed());

    t.dosenPengampu = keString(dosen->text().trimmed());

    t.deskripsi = keString(deskripsi->toPlainText());

    t.deadline = keString(
        deadline->date().toString("yyyy-MM-dd")
        );

    t.prioritas = hitungPrioritas(deadline->date());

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
        QMessageBox::warning(
            this,
            "Pilih tugas",
            "Pilih tugas yang ingin diedit terlebih dahulu."
            );
        return;
    }

    Task lama;
    bool ditemukan = false;

    for (const Task& t : daftarTugas) {
        if (t.idTugas == id) {
            lama = t;
            ditemukan = true;
            break;
        }
    }

    if (!ditemukan)
        return;

    QDialog dialog(this);
    dialog.setWindowTitle("Edit Tugas");

    QFormLayout form(&dialog);

    QLineEdit nama(keQString(lama.namaTugas));

    QLineEdit mataKuliah(keQString(lama.kodeMataKuliah));
    mataKuliah.setPlaceholderText("Masukkan nama mata kuliah");

    QLineEdit dosen(keQString(lama.dosenPengampu));
    dosen.setPlaceholderText("Masukkan nama dosen pengampu");

    QTextEdit deskripsi;
    deskripsi.setPlainText(keQString(lama.deskripsi));

    QDateEdit deadline;
    deadline.setCalendarPopup(true);
    deadline.setDate(
        QDate::fromString(
            keQString(lama.deadline),
            "yyyy-MM-dd"
            )
        );

    QComboBox status;
    status.addItems({
        "Belum Dikerjakan",
        "Sedang Dikerjakan",
        "Selesai"
    });

    status.setCurrentText(keQString(lama.status));

    form.addRow("Nama Tugas:", &nama);
    form.addRow("Mata Kuliah:", &mataKuliah);
    form.addRow("Dosen Pengampu:", &dosen);
    form.addRow("Deskripsi:", &deskripsi);
    form.addRow("Deadline:", &deadline);
    form.addRow("Status:", &status);

    QDialogButtonBox tombol(
        QDialogButtonBox::Save |
        QDialogButtonBox::Cancel
        );

    form.addRow(&tombol);

    connect(&tombol, &QDialogButtonBox::accepted,
            &dialog, &QDialog::accept);

    connect(&tombol, &QDialogButtonBox::rejected,
            &dialog, &QDialog::reject);

    QSettings pengaturanTema("Taskly", "Taskly");

    aturTema(
        pengaturanTema.value("tema", "Terang").toString()
        );

    if (dialog.exec() != QDialog::Accepted)
        return;

    if (nama.text().trimmed().isEmpty() ||
        mataKuliah.text().trimmed().isEmpty() ||
        dosen.text().trimmed().isEmpty()) {

        QMessageBox::warning(
            this,
            "Input belum lengkap",
            "Nama tugas, mata kuliah, dan dosen pengampu wajib diisi."
            );

        return;
    }

    Task baru;

    baru.idTugas = id;

    baru.namaTugas = keString(nama.text().trimmed());

    baru.kodeMataKuliah = keString(mataKuliah.text().trimmed());

    baru.dosenPengampu = keString(dosen.text().trimmed());

    baru.deskripsi = keString(deskripsi.toPlainText());

    baru.deadline = keString(
        deadline.date().toString("yyyy-MM-dd")
        );

    baru.prioritas = hitungPrioritas(deadline.date());

    baru.status = keString(status.currentText());

    if (editTugas(daftarTugas, id, baru)) {
        simpan();
        refreshSemua();

        QMessageBox::information(
            this,
            "Berhasil",
            "Informasi tugas berhasil diperbarui."
            );
    }
}

void MainWindow::hapusTugasTerpilih() {
    int id = idDariTabel(tabelTugas);

    if (id < 0) {
        QMessageBox::warning(
            this,
            "Pilih tugas",
            "Pilih tugas yang ingin dihapus."
            );
        return;
    }

    if (QMessageBox::question(
            this,
            "Konfirmasi",
            "Yakin ingin menghapus tugas ini?"
            ) != QMessageBox::Yes)
        return;

    if (hapusTugas(daftarTugas, id)) {
        simpan();
        refreshSemua();

        QMessageBox::information(
            this,
            "Berhasil",
            "Tugas berhasil dihapus."
            );
    }
}

void MainWindow::ubahStatusTerpilih() {
    int id = idDariTabel(tabelTugas);

    if (id < 0) {
        QMessageBox::warning(
            this,
            "Pilih tugas",
            "Pilih tugas terlebih dahulu."
            );
        return;
    }

    QStringList pilihan = {
        "Belum Dikerjakan",
        "Sedang Dikerjakan",
        "Selesai"
    };

    bool ok = false;

    QString status = QInputDialog::getItem(
        this,
        "Update Status",
        "Pilih status baru:",
        pilihan,
        0,
        false,
        &ok
        );

    if (!ok)
        return;

    if (updateStatus(daftarTugas, id, keString(status))) {
        simpan();
        refreshSemua();
    }
}

void MainWindow::tampilkanDetailTerpilih() {
    int id = idDariTabel(tabelTugas);

    if (id < 0) {
        QMessageBox::warning(
            this,
            "Pilih tugas",
            "Pilih tugas untuk melihat detail."
            );
        return;
    }

    for (const Task& t : daftarTugas) {
        if (t.idTugas == id) {

            QString namaPrioritas =
                t.prioritas == 1 ? "Tinggi" :
                    (t.prioritas == 2 ? "Sedang" : "Rendah");

            QString info =
                "Nama Tugas: " + keQString(t.namaTugas) +
                "\nMata Kuliah: " + keQString(t.kodeMataKuliah) +
                "\nDosen Pengampu: " + keQString(t.dosenPengampu) +
                "\nDeskripsi: " + keQString(t.deskripsi) +
                "\nDeadline: " + keQString(t.deadline) +
                "\nPrioritas: " + namaPrioritas +
                "\nStatus: " + keQString(t.status);

            QMessageBox::information(
                this,
                "Detail Tugas",
                info
                );

            return;
        }
    }
}

void MainWindow::cariDanFilter() {
    vector<Task> hasil = daftarTugas;

    if (!cariInput->text().trimmed().isEmpty()) {
        hasil = cariTugas(
            hasil,
            keString(cariInput->text().trimmed())
            );
    }

    if (filterStatus->currentText() != "Semua") {
        hasil = filterTugas(
            hasil,
            keString(filterStatus->currentText())
            );
    }

    if (filterPrioritas->currentIndex() > 0) {
        hasil = filterTugas(
            hasil,
            keString(filterPrioritas->currentText())
            );
    }

    isiTabel(tabelTugas, hasil, false);
}

int MainWindow::idDariTabel(QTableWidget *tabel) const {
    int baris = tabel->currentRow();

    if (baris < 0) {
        return -1;
    }

    return tabel->item(baris, 0)->text().toInt();
}
