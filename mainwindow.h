#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTextCursor>
#include <QLabel>
#include <qlistwidget.h>
#include "readingfile.h"
#include "searchhighlighter.h"


QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void highlightCurrentMatch();                       // Подсвечивает текущее совпадение красным
    void clearExtraSelections();                        // Убирает подсветку текущего совпадения
    void setDarkTheme();
    void setLightTheme();
    QString decodeWindows1251toUTF8(const QByteArray& bytes); // Перекодировка из Windows-1251 -> UTF-8
    QString ReadFile(QFile& file);                      // Получить текст из файла

private:
    void ClearOldMatches();                             // Убирает подсветку всех совпадений

private slots:
    void on_lineEdit_path_editingFinished();

    void on_lineEdit_path_textChanged(const QString &arg1);

    void on_lineEdit_key_word_editingFinished();

    void on_pushButton_next_clicked();

    void on_pushButton_back_clicked();

    void on_listWidget_itemClicked(QListWidgetItem *item);

    void on_pushButton_save_clicked();

    void on_pushButton_theme_clicked();

private:
    Ui::MainWindow *ui;
    ReadingFile reader;
    SearchHighlighter* highlighter; // Управление подсветкой
    QList<QTextCursor> matches;     // Список всех совпадений
    QString currentFilePath;        // Путь к открытому файлу
    int currentIndex = -1;          // Текущий индекс активного совпадения
    bool darkMode = false;          // Светлая/тёмная тема
};
#endif // MAINWINDOW_H
