#include "Models/Head/loading.h"
#include "ui_loading.h"
#include <QTimer>
#include <QPropertyAnimation>
#include <QGraphicsOpacityEffect>
#include <QEasingCurve>
Loading::Loading(MainWindow *mainwindow, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Loading)
    , m_mainwindow(mainwindow)
{
    ui->setupUi(this);


}

Loading::~Loading()
{
    delete ui;
}
void Loading::ShowTimerWidget(int timer) {
    this->show();
    this->raise();

    QTimer::singleShot(1000 * timer, this, [this]() {

        auto *effect = new QGraphicsOpacityEffect(this);
        effect->setOpacity(1.0);
        this->setGraphicsEffect(effect);

        auto *anim = new QPropertyAnimation(effect, "opacity");
        anim->setDuration(800);              // Время исчезновения (мс)
        anim->setStartValue(1.0);            // От видимого
        anim->setEndValue(0.0);              // До прозрачного
        anim->setEasingCurve(QEasingCurve::OutQuad);

        anim->start(QPropertyAnimation::DeleteWhenStopped);
        connect(anim, &QPropertyAnimation::finished, this, [this]() {
            this->hide();
            this->setGraphicsEffect(nullptr); // Сбрасываем эффект
        });
        m_mainwindow->setMinimumSize(0, 0);
        m_mainwindow->setMaximumSize(16777215, 16777215); // QWIDGETSIZE_MAX
        m_mainwindow->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);

    });
}
