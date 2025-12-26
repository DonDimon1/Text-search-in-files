#include "readingfile.h"
#include <QFile>
#include <QTextStream>

ReadingFile::ReadingFile() {}

QString& ReadingFile::findText(QString path) {
    QFile inputFile(path);
    inputFile.open(QIODevice::ReadOnly);
    if (!inputFile.isOpen()) {
        //throw "Ошибка открытия файла: " + path;
        //return "Ошибка открытия файла, проверьте правильность пути.";
        static QString error = "Ошибка открытия файла, проверьте правильность пути.";
        return error;
    }

    QTextStream stream(&inputFile);
    mainText = "";
    for (QString line = stream.readLine();
         !line.isNull();
         line = stream.readLine()) {
        line += "\n";
        mainText += line;
    };
    /*
    QTextStream stream(&inputFile);
    QString result = "";
    for (QString line = stream.readLine();
            !line.isNull();
            line = stream.readLine()) {
        line += "\n";
        result += line;
    };

    result.chop(1); // Удаляем последний \n
    return result;  //NRVO TODO работает или нет
    */

    mainText.chop(1); // Удаляем последний \n
    return mainText;
}
