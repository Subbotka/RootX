#ifndef LOADING_H
#define LOADING_H
#include <QWidget>
#include "mainwindow.h"
namespace Ui {
class Loading;
class MainWindow;
}

class Loading : public QWidget
{
    Q_OBJECT

public:
    explicit Loading(MainWindow *mainwindow, QWidget *parent);
    ~Loading();
    void ShowTimerWidget(int timer);
private:
    Ui::Loading *ui;
    MainWindow *m_mainwindow;

};

#endif // LOADING_H
