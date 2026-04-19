#ifndef NOTIFY_H
#define NOTIFY_H

#include <QWidget>
#include <QString>
#include <QTimer>
#include <QLabel>
#include <QResizeEvent>

class MainWindow;

class Notify : public QWidget
{
    Q_OBJECT

public:
    Notify(MainWindow *mainwindow, QWidget *parent = nullptr);
    void Show(const QString &title, const QString &maintext, const QString &iconPath, int time);

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void updateProgress();
    void updateProgressBarWidth();
    void hideNotification();

private:
    MainWindow *m_mainwindow;
    QLabel *m_titleLabel;
    QLabel *m_textLabel;
    QLabel *m_iconLabel;
    QWidget *m_progressBar;

    int m_duration;
    int m_remaining;
    QTimer *m_timer;

    int m_posX;
    int m_posY;
};

#endif
