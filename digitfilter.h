#ifndef DIGITFILTER_H
#define DIGITFILTER_H

#include <QObject>

#include <functional>

class DigitFilter : public QObject
{
public:
    explicit DigitFilter(std::function<void(const QString &)> log, QObject *parent = nullptr);

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void reportBlockedInput(const QString &reason) const;

    std::function<void(const QString &)> m_log;
};

#endif
