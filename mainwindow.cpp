#include "mainwindow.h"

#include "digitfilter.h"
#include "hotkeyfilter.h"

#include <QApplication>
#include <QCheckBox>
#include <QCloseEvent>
#include <QDateTime>
#include <QEvent>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QKeySequence>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QShortcut>
#include <QTextCursor>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QWidget(parent),
      m_firstInput(new QLineEdit(this)),
      m_secondInput(new QLineEdit(this)),
      m_logView(new QPlainTextEdit(this)),
      m_filterToggle(new QCheckBox(QStringLiteral("Включить фильтр цифр"), this)),
      m_clearButton(new QPushButton(QStringLiteral("Очистить поля (Ctrl+N)"), this)),
      m_digitFilter(new DigitFilter([this](const QString &message) {
          ++m_blockedCount;
          appendLog(message);
      }, this)),
      m_hotkeyFilter(new HotkeyFilter([this]() { findInLog(); }, this)),
      m_blockedCount(0)
{
    setWindowTitle(QStringLiteral("Демонстрация фильтрации событий"));
    resize(620, 480);

    m_firstInput->setPlaceholderText(QStringLiteral("Первое поле"));
    m_secondInput->setPlaceholderText(QStringLiteral("Второе поле"));
    m_logView->setReadOnly(true);
    m_filterToggle->setChecked(true);

    auto *layout = new QVBoxLayout(this);
    layout->addWidget(new QLabel(QStringLiteral("Введите только цифры:"), this));
    layout->addWidget(m_firstInput);
    layout->addWidget(m_secondInput);
    layout->addWidget(m_filterToggle);

    auto *buttons = new QHBoxLayout;
    auto *saveButton = new QPushButton(QStringLiteral("Сохранить (Ctrl+S)"), this);
    buttons->addWidget(saveButton);
    buttons->addWidget(m_clearButton);
    layout->addLayout(buttons);

    auto *logHeader = new QHBoxLayout;
    logHeader->addWidget(new QLabel(QStringLiteral("Журнал событий:"), this));
    auto *clearLogButton = new QPushButton(QStringLiteral("Очистить журнал"), this);
    logHeader->addWidget(clearLogButton);
    layout->addLayout(logHeader);
    layout->addWidget(m_logView);

    connect(m_filterToggle, &QCheckBox::toggled, this, [this](bool enabled) {
        setFilterEnabled(enabled);
    });
    connect(saveButton, &QPushButton::clicked, this, [this]() { saveDemoData(); });
    connect(m_clearButton, &QPushButton::clicked, this, [this]() { clearFields(); });
    connect(clearLogButton, &QPushButton::clicked, m_logView, &QPlainTextEdit::clear);

    auto *saveShortcut = new QShortcut(QKeySequence::Save, this);
    saveShortcut->setContext(Qt::ApplicationShortcut);
    connect(saveShortcut, &QShortcut::activated, this, [this]() { saveDemoData(); });

    auto *newShortcut = new QShortcut(QKeySequence::New, this);
    newShortcut->setContext(Qt::ApplicationShortcut);
    connect(newShortcut, &QShortcut::activated, this, [this]() { clearFields(); });

    setFilterEnabled(true);
    qApp->installEventFilter(m_hotkeyFilter);
    appendLog(QStringLiteral("Готово. Ctrl+S — сохранить, Ctrl+N — очистить, Ctrl+F — найти в журнале."));
}

bool MainWindow::event(QEvent *event)
{
    const bool handled = QWidget::event(event);
    if (event->type() == QEvent::Show) {
        appendLog(QStringLiteral("event(): окно показано"));
    }
    return handled;
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    const QMessageBox::StandardButton answer = QMessageBox::question(
        this,
        QStringLiteral("Подтверждение"),
        QStringLiteral("Закрыть приложение?"),
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No);

    if (answer == QMessageBox::Yes) {
        event->accept();
    } else {
        appendLog(QStringLiteral("closeEvent(): закрытие отменено"));
        event->ignore();
    }
}

void MainWindow::appendLog(const QString &message)
{
    const QString timestamp = QDateTime::currentDateTime().toString(QStringLiteral("HH:mm:ss"));
    m_logView->appendPlainText(QStringLiteral("[%1] %2").arg(timestamp, message));
    setWindowTitle(QStringLiteral("Демонстрация фильтрации событий — блокировок: %1").arg(m_blockedCount));
}

void MainWindow::setFilterEnabled(bool enabled)
{
    if (enabled) {
        m_firstInput->installEventFilter(m_digitFilter);
        m_secondInput->installEventFilter(m_digitFilter);
        appendLog(QStringLiteral("Фильтр цифр включен"));
    } else {
        m_firstInput->removeEventFilter(m_digitFilter);
        m_secondInput->removeEventFilter(m_digitFilter);
        appendLog(QStringLiteral("Фильтр цифр выключен"));
    }
}

void MainWindow::saveDemoData()
{
    appendLog(QStringLiteral("Ctrl+S: данные сохранены (демонстрация)"));
    QMessageBox::information(this, QStringLiteral("Сохранение"), QStringLiteral("Демонстрационные данные сохранены."));
}

void MainWindow::findInLog()
{
    bool accepted = false;
    const QString text = QInputDialog::getText(
        this,
        QStringLiteral("Поиск по журналу"),
        QStringLiteral("Что найти?"),
        QLineEdit::Normal,
        QString(),
        &accepted);
    if (!accepted || text.isEmpty()) {
        return;
    }

    if (!m_logView->find(text)) {
        m_logView->moveCursor(QTextCursor::Start);
        if (!m_logView->find(text)) {
            QMessageBox::information(this, QStringLiteral("Поиск"), QStringLiteral("Совпадений не найдено."));
        }
    }
}

void MainWindow::clearFields()
{
    m_firstInput->clear();
    m_secondInput->clear();
    appendLog(QStringLiteral("Ctrl+N: поля очищены"));
}
