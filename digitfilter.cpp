#include "digitfilter.h"

#include <QClipboard>
#include <QApplication>
#include <QEvent>
#include <QInputMethodEvent>
#include <QKeyEvent>
#include <QKeySequence>

#include <utility>

DigitFilter::DigitFilter(std::function<void(const QString &)> log, QObject *parent)
    : QObject(parent),
      m_log(std::move(log))
{
}

bool DigitFilter::eventFilter(QObject *watched, QEvent *event)
{
    Q_UNUSED(watched)

    switch (event->type()) {
    case QEvent::ContextMenu:
        reportBlockedInput(QStringLiteral("Контекстное меню заблокировано"));
        return true;
    case QEvent::DragEnter:
    case QEvent::DragMove:
    case QEvent::Drop:
        reportBlockedInput(QStringLiteral("Перетаскивание заблокировано"));
        return true;
    case QEvent::InputMethod: {
        const QInputMethodEvent *inputEvent = static_cast<QInputMethodEvent *>(event);
        for (const QChar character : inputEvent->commitString()) {
            if (!character.isDigit() || character.unicode() > 0x7f) {
                reportBlockedInput(QStringLiteral("Ввод заблокирован: разрешены только цифры"));
                return true;
            }
        }
        return false;
    }
    case QEvent::KeyPress: {
        const QKeyEvent *keyEvent = static_cast<QKeyEvent *>(event);
        const bool paste = keyEvent->matches(QKeySequence::Paste)
            || (keyEvent->key() == Qt::Key_Insert
                && keyEvent->modifiers().testFlag(Qt::ShiftModifier));
        if (paste) {
            const QString text = QApplication::clipboard()->text();
            for (const QChar character : text) {
                if (!character.isDigit() || character.unicode() > 0x7f) {
                    reportBlockedInput(QStringLiteral("Вставка заблокирована: в буфере есть нецифровые символы"));
                    return true;
                }
            }
            return false;
        }

        if (keyEvent->modifiers().testFlag(Qt::ControlModifier)
            || keyEvent->modifiers().testFlag(Qt::AltModifier)
            || keyEvent->modifiers().testFlag(Qt::MetaModifier)) {
            return false;
        }

        const QString text = keyEvent->text();
        for (const QChar character : text) {
            if (character.isPrint()
                && (!character.isDigit() || character.unicode() > 0x7f)) {
                reportBlockedInput(QStringLiteral("Ввод заблокирован: разрешены только цифры"));
                return true;
            }
        }
        return false;
    }
    default:
        return false;
    }
}

void DigitFilter::reportBlockedInput(const QString &reason) const
{
    if (m_log) {
        m_log(reason);
    }
}
