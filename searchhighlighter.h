#ifndef SEARCHHIGHLIGHTER_H
#define SEARCHHIGHLIGHTER_H

#include <QSyntaxHighlighter>

// Подсветка всех совпадений жёлтым
class SearchHighlighter : public QSyntaxHighlighter {                   // QSyntaxHighlighter автоматически вызывается при обновлении документа
    Q_OBJECT
public:
    SearchHighlighter(bool& darkMode, QTextDocument* parent = nullptr)
        : darkMode(darkMode), QSyntaxHighlighter(parent) {}

    void setSearchTerm(const QString& term) {
        searchTerm = term;
        rehighlight();                                                  // Заставляем Qt заново обработать все строки
    }

protected:
    // Устанавливаем новую подстроку для поиска.
    void highlightBlock(const QString& text) override {
        if (searchTerm.isEmpty())
            return;

        QTextCharFormat format;
        if(darkMode)                                                    // Цвет подсветки зависит от темы приложения
            format.setBackground(Qt::darkYellow);
        else
            format.setBackground(Qt::yellow);

        int index = text.indexOf(searchTerm, 0, Qt::CaseInsensitive);   // Формат для подсветки: жёлтый фон
        while (index >= 0) {                                            // Ищем все вхождения подстроки в строке text (нечувствительно к регистру).
            setFormat(index, searchTerm.length(), format);              // Применяет подсветку к нужному диапазону
            index = text.indexOf(searchTerm, index + searchTerm.length(), Qt::CaseInsensitive);
        }
    }

private:
    QString searchTerm;                                                 // Храним текущую подстроку, которую нужно подсветить
    bool& darkMode;                                                     // Ссылка на значение темы приложения
};

/*
class SearchHighlighter : public QSyntaxHighlighter {
    Q_OBJECT
public:
    SearchHighlighter(QTextDocument* parent = nullptr);
    void setSearchTerm(const QString& term);

protected:
    void highlightBlock(const QString& text) override;

private:
    QString searchTerm;
};
*/
#endif // SEARCHHIGHLIGHTER_H
