#include "searchhighlighter.h"
/*
SearchHighlighter::SearchHighlighter(QTextDocument* parent)
    : QSyntaxHighlighter(parent) {}

void SearchHighlighter::setSearchTerm(const QString& term) {
    searchTerm = term;          /////SF/////////SF////SF//////SF//////SF/////SF////////SF//////SF//////////SF
    rehighlight();
}

void SearchHighlighter::highlightBlock(const QString& text) {
    if (searchTerm.isEmpty())
        return;

    QTextCharFormat format;
    format.setBackground(Qt::yellow);

    int index = text.indexOf(searchTerm, 0, Qt::CaseInsensitive);
    while (index >= 0) {
        setFormat(index, searchTerm.length(), format);
        index = text.indexOf(searchTerm, index + searchTerm.length(), Qt::CaseInsensitive);
    }
}
*/
