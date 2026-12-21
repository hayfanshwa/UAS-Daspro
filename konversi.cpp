#include "konversi.h"

QString keQString(const string& teks) {
    return QString::fromStdString(teks);
}

string keString(const QString& teks) {
    return teks.toStdString();
}
