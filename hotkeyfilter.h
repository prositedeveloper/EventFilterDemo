#ifndef HOTKEYFILTER_H
#define HOTKEYFILTER_H

#include <QObject>

#include <functional>

class HotkeyFilter : public QObject
{
public:
    explicit HotkeyFilter(std::function<void()> findAction, QObject *parent = nullptr);

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    std::function<void()> m_findAction;
};

#endif
