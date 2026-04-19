#include "Models/Head/mainwindow.h"
#include "QDebug"

void showFileFolder(OperaFile& operaFile) {
    QString fileName = QFileDialog::getOpenFileName();
    if(fileName.isEmpty()) return;
    qDebug() << "Выбран файл:" << fileName;

    QFileInfo fileInfo(fileName);
    QString pureName = fileInfo.fileName();

    QFile file(fileName);
    if(!file.open(QIODevice::ReadOnly)) {return;}

    QString content = QString::fromUtf8(file.readAll());
    file.close();

    // Сохраняем ПОЛНЫЙ путь к файлу, а не только директорию!
    operaFile.AddFile(pureName, content, fileName);  // <-- ИСПРАВЛЕНО: передаем fileName
}

