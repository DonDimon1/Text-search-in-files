#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QDirIterator>     // Перебор файлов в директории
#include <QMessageBox>      // Для уведомлений
#include <QStringDecoder>   // Для дектодирования
#include <QStyleFactory>    // Для смены темы

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    //, reader()
{
    ui->setupUi(this);
    highlighter = new SearchHighlighter(darkMode, ui->textEdit->document());
    //showFullScreen();
}

MainWindow::~MainWindow() {
    delete ui;
}

// Окончание ввода в строку пути запускает поиск файлов в этой директории
void MainWindow::on_lineEdit_path_editingFinished() {

    //ui->label_path->setText("123");
    ui->label_found_count->setText("Пока что ничего не найдено");
    ClearOldMatches();                                                  // Убирает подсветку всех совпадений

    //ui->textEdit->setText(reader.findText(ui->lineEdit_path->text()));
    QString dirPath = ui->lineEdit_path->text();
    QString searchTerm = ui->lineEdit_key_word->text();
    ui->listWidget->clear();
    ui->textEdit->clear();

    if (dirPath.isEmpty()) {
        ui->label_found_count->setText("Укажите директорию поиска.");
        //QMessageBox::warning(this, "Ошибка", "Укажите директорию и строку поиска.");
        return;
    } else if (searchTerm.isEmpty()) {
        ui->label_found_count->setText("Укажите подстроку для поиска.");
        //return;
    }

    QDirIterator it(dirPath, QStringList() << "*.txt", QDir::Files, QDirIterator::Subdirectories);

    while (it.hasNext()) {
        QString filePath = it.next();
        QFile file(filePath);
        if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            QTextStream in(&file);
            QString content = ReadFile(file);                           // Читаем все символы в текущем файле

            if (content.contains(searchTerm, Qt::CaseInsensitive)) {    // Пробуем искать совпадения
                ui->listWidget->addItem(filePath);
            }
            file.close();
        }
    }

    if (ui->listWidget->count() == 0) {
        //QMessageBox::information(this, "Результаты", "Совпадений не найдено.");
        ui->label_found_count->setText("Пока что ничего не найдено");
    }
}

// Окончание ввода строки поиска
void MainWindow::on_lineEdit_key_word_editingFinished() {
    ClearOldMatches();

    if(ui->lineEdit_path->text().isEmpty()) {
        ui->label_found->setText("ОШИБКА");
        ui->label_found_count->setText("Заполните путь к директории");
    }
    else {
        ui->label_found->setText("Найдено:");
        on_lineEdit_path_editingFinished();
    }
}

// Выбрали файл в списке файлов
void MainWindow::on_listWidget_itemClicked(QListWidgetItem *item) {
    //ClearOldMatches();
    currentFilePath = item->text();
    QFile file(currentFilePath);
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) { //ReadWrite
        QTextStream in(&file);
        QString content = ReadFile(file);

        //ui->textEdit->setText(content);
        ui->textEdit->setPlainText(content);  // Вместо setText
        QString searchTerm = ui->lineEdit_key_word->text();

        if(!searchTerm.isEmpty()) {                                     // Если есть подстрока для поиска
            highlighter->setSearchTerm(searchTerm);                     // Подсвечиваем жёлтым все совпадения

            // Собираем позиции совпадений
            matches.clear();
            QTextDocument* doc = ui->textEdit->document();
            QTextCursor cursor(doc);
            QTextCursor matchCursor(doc);

            //cursor.beginEditBlock();
            while (!cursor.isNull() && !cursor.atEnd()) {
                cursor = doc->find(searchTerm, cursor); //, QTextDocument::FindCaseSensitively // По умолчанию без учёта регистра
                if (!cursor.isNull()) {
                    matches.append(cursor);
                }
            }
            //cursor.endEditBlock();

            ui->label_found->setText("Найдено:");
            currentIndex = -1;
            if (!matches.isEmpty()) {
                currentIndex = 0;
                highlightCurrentMatch();
            } else {
                ui->label_found_count->setText("Ничего не найдено");
            }
        }
        else {                                                          // Если подстроки для поиска нет
            highlighter->setSearchTerm("");                             // Снимаем все жёлтые подсветы
        }

        file.close();
    }
}

// Подсвечивает текущее совпадение красным
void MainWindow::highlightCurrentMatch() {
    clearExtraSelections();                                             // Удаляем старую подсветку

    if (currentIndex < 0 || currentIndex >= matches.size())             // Проверяем, что индекс допустим
        return;

    QTextCursor cursor = matches[currentIndex];                         // Получаем курсор текущего совпадения
    ui->textEdit->setTextCursor(cursor);                                // Переход к совпадению
    ui->textEdit->setFocus(Qt::OtherFocusReason);                       // если нужно переключить фокус принудительно

    // Подсветка совпадения
    QTextEdit::ExtraSelection selection;
    selection.cursor = cursor;

    QTextCharFormat format;                                             // Создаём стиль: красный фон, белый текст
    format.setBackground(Qt::red);
    format.setForeground(Qt::white);
    selection.format = format;


    ui->textEdit->setExtraSelections({ selection });                    // Устанавливаем дополнительную подсветку текущего совпадения
    ui->label_found_count->setText(QString("%1/%2").arg(currentIndex + 1).arg(matches.size())); // Обновляем счётчик
}

// Следующее совпадение
void MainWindow::on_pushButton_next_clicked() {
    if (matches.isEmpty())
        return;

    currentIndex = (currentIndex + 1) % matches.size();
    highlightCurrentMatch();
}

// Предыдущее совпадение
void MainWindow::on_pushButton_back_clicked() {
    if (matches.isEmpty())
        return;

    currentIndex = (currentIndex - 1 + matches.size()) % matches.size();
    highlightCurrentMatch();
}

// Убираем красную подсветку (все выделения), но не трогаем QSyntaxHighlighter
void MainWindow::clearExtraSelections() {
    ui->textEdit->setExtraSelections({});
}

// Убирает подсветку всех совпадений
void MainWindow::ClearOldMatches() {
    currentIndex = -1;                                                  // Обнуляем текущий индекс.
    matches.clear();                                                    // Очищаем старые совпадения
    clearExtraSelections();                                             // Убираем красную подсветку
    currentFilePath.clear();                                            // Обнуляем текущий файл
}

// Сохранить изменения файла
void MainWindow::on_pushButton_save_clicked() {
    if (currentFilePath.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Нет выбранного файла для сохранения.");
        return;
    }

    QFile file(currentFilePath);
    if(!file.open(QIODevice::WriteOnly | QIODevice::Text)) {  //file.isOpen()
        //throw 1;
        QMessageBox::warning(this, "Ошибка", "Не удалось открыть файл для записи.");
        return;
    }

    QTextStream out(&file);
    out << ui->textEdit->toPlainText();
    file.close();

    QMessageBox::information(this, "Сохранено", "Изменения сохранены в файл.");
}

//// Перекодировка из Windows-1251 -> UTF-8
QString MainWindow::decodeWindows1251toUTF8(const QByteArray& bytes) {
    static const QChar table[128] = {
        u'Ђ', u'Ѓ', u'‚', u'ѓ', u'„', u'…', u'†', u'‡', u'€', u'‰', u'Љ', u'‹', u'Њ', u'Ќ', u'Ћ', u'Џ',
        u'ђ', u'‘', u'’', u'“', u'”', u'•', u'–', u'—', u'�',  u'™', u'љ', u'›', u'њ', u'ќ', u'ћ', u'џ',
        u' ', u'Ў', u'ў', u'Ј', u'¤', u'Ґ', u'¦', u'§', u'Ё', u'©', u'Є', u'«', u'¬', u'\u00AD', u'®', u'Ї',
        u'°', u'±', u'І', u'і', u'ґ', u'µ', u'¶', u'·', u'ё', u'№', u'є', u'»', u'ј', u'Ѕ', u'ѕ', u'ї',
        u'А', u'Б', u'В', u'Г', u'Д', u'Е', u'Ж', u'З', u'И', u'Й', u'К', u'Л', u'М', u'Н', u'О', u'П',
        u'Р', u'С', u'Т', u'У', u'Ф', u'Х', u'Ц', u'Ч', u'Ш', u'Щ', u'Ъ', u'Ы', u'Ь', u'Э', u'Ю', u'Я',
        u'а', u'б', u'в', u'г', u'д', u'е', u'ж', u'з', u'и', u'й', u'к', u'л', u'м', u'н', u'о', u'п',
        u'р', u'с', u'т', u'у', u'ф', u'х', u'ц', u'ч', u'ш', u'щ', u'ъ', u'ы', u'ь', u'э', u'ю', u'я'
    };

    QString result;
    result.reserve(bytes.size());
    for (unsigned char byte : bytes) {
        if (byte < 128)
            result.append(QChar(byte));
        else
            result.append(table[byte - 128]);
    }
    return result;      // NRVO
}

// Читаем и декодируем текст из файла
QString MainWindow::ReadFile(QFile& file) {
    QByteArray rawData = file.readAll();
    QString content = QString::fromUtf8(rawData);                   // Попробуем UTF-8
    if (content.contains(QChar::ReplacementCharacter)) {
        content = MainWindow::decodeWindows1251toUTF8(rawData);

        if (content.contains(QChar::ReplacementCharacter)) {            // Если текст содержит нераспознаный символ
            QMessageBox::information(this, "Предупреждение", "Файл содержит нераспознаные символы. Пересохраните файл в кодировке utf-8.");
        }
    }

    return content;     // NRVO
}

// Светлая/тёмная тема
void MainWindow::on_pushButton_theme_clicked() {
    if (darkMode) {
        setLightTheme();
    } else {
        setDarkTheme();
    }
    darkMode = !darkMode;

    // Обновляем текст на кнопке
    ui->pushButton_theme->setText(darkMode ? "На светлую тему" : "На тёмную тему");

    //Меняем подсветку совпадений
    QString searchTerm = ui->lineEdit_key_word->text();
    if(!searchTerm.isEmpty())                                       // Если есть подстрока для поиска
        highlighter->setSearchTerm(searchTerm);                     // Подсвечиваем жёлтым все совпадения

}

void MainWindow::setDarkTheme() {
    qApp->setStyle(QStyleFactory::create("Fusion"));

    QPalette darkPalette;
    darkPalette.setColor(QPalette::Window, QColor(53, 53, 53));
    darkPalette.setColor(QPalette::WindowText, Qt::white);
    darkPalette.setColor(QPalette::Base, QColor(42, 42, 42));
    darkPalette.setColor(QPalette::AlternateBase, QColor(66, 66, 66));
    darkPalette.setColor(QPalette::ToolTipBase, Qt::white);
    darkPalette.setColor(QPalette::ToolTipText, Qt::white);
    darkPalette.setColor(QPalette::Text, Qt::white);
    darkPalette.setColor(QPalette::Button, QColor(53, 53, 53));
    darkPalette.setColor(QPalette::ButtonText, Qt::white);
    darkPalette.setColor(QPalette::BrightText, Qt::red);
    darkPalette.setColor(QPalette::Link, QColor(42, 130, 218));
    darkPalette.setColor(QPalette::Highlight, QColor(42, 130, 218));
    darkPalette.setColor(QPalette::HighlightedText, Qt::black);

    qApp->setPalette(darkPalette);
    qApp->setStyleSheet("QToolTip { color: #ffffff; background-color: #2a82da; border: 1px solid white; }");
}

void MainWindow::setLightTheme() {
    qApp->setStyle(QStyleFactory::create("Fusion"));

    QPalette lightPalette;
    lightPalette.setColor(QPalette::Window, QColor(240, 240, 240));
    lightPalette.setColor(QPalette::WindowText, Qt::black);
    lightPalette.setColor(QPalette::Base, Qt::white);
    lightPalette.setColor(QPalette::AlternateBase, QColor(225, 225, 225));
    lightPalette.setColor(QPalette::ToolTipBase, Qt::black);
    lightPalette.setColor(QPalette::ToolTipText, Qt::white);
    lightPalette.setColor(QPalette::Text, Qt::black);
    lightPalette.setColor(QPalette::Button, QColor(240, 240, 240));
    lightPalette.setColor(QPalette::ButtonText, Qt::black);
    lightPalette.setColor(QPalette::BrightText, Qt::red);
    lightPalette.setColor(QPalette::Link, QColor(0, 122, 204));
    lightPalette.setColor(QPalette::Highlight, QColor(0, 120, 215));
    lightPalette.setColor(QPalette::HighlightedText, Qt::white);

    qApp->setPalette(lightPalette);
    qApp->setStyleSheet("QToolTip { color: #ffffff; background-color: #007acc; border: 1px solid white; }");
}
// Надо удалить, но это каждый раз генерируется заново
void MainWindow::on_lineEdit_path_textChanged(const QString &arg1)
{

}




