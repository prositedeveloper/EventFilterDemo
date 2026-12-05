#include "hotkeyfilter.h"

#include <QEvent>
#include <QKeyEvent>

#include <utility>

HotkeyFilter::HotkeyFilter(std::function<void()> findAction, QObject *parent)
    : QObject(parent),
      m_findAction(std::move(findAction))
{
}

bool HotkeyFilter::eventFilter(QObject *watched, QEvent *event)
{
    Q_UNUSED(watched)

    if (event->type() != QEvent::KeyPress) {
        return false;
    }

    const QKeyEvent *keyEvent = static_cast<QKeyEvent *>(event);
    const Qt::KeyboardModifiers modifiers = keyEvent->modifiers()
        & (Qt::ControlModifier | Qt::ShiftModifier | Qt::AltModifier | Qt::MetaModifier);
    if (keyEvent->key() == Qt::Key_F && modifiers == Qt::ControlModifier) {
        if (m_findAction) {
            m_findAction();
        }
        return true;
    }

    return false;
}
