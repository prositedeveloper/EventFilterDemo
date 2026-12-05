#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>

class DigitFilter;
class HotkeyFilter;
class QCheckBox;
class QCloseEvent;
class QLineEdit;
class QPlainTextEdit;
class QPushButton;
class QEvent;

class MainWindow : public QWidget
{
public:
    explicit MainWindow(QWidget *parent = nullptr);

protected:
    bool event(QEvent *event) override;
    void closeEvent(QCloseEvent *event) override;

private:
    void appendLog(const QString &message);
    void setFilterEnabled(bool enabled);
    void saveDemoData();
    void findInLog();
    void clearFields();

    QLineEdit *m_firstInput;
    QLineEdit *m_secondInput;
    QPlainTextEdit *m_logView;
    QCheckBox *m_filterToggle;
    QPushButton *m_clearButton;
    DigitFilter *m_digitFilter;
    HotkeyFilter *m_hotkeyFilter;
    int m_blockedCount;
};

#endif
