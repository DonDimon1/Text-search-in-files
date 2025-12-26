// Этот файл пока что не используется

#ifndef READINGFILE_H
#define READINGFILE_H

#include <QString>

class ReadingFile
{
public:
    ReadingFile();
    QString& findText(QString path);

private:
    QString mainText;

};

#endif // READINGFILE_H
