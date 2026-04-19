#include "Models/Head/notify.h"
#include "Models/Head/mainwindow.h"
#include "ui_mainwindow.h"
#include <QPainter>
#include <QPainterPath>
#include <QTimer>
#include <QLabel>
#include <QGraphicsOpacityEffect>

Notify::Notify(MainWindow *mainwindow, QWidget *parent)
    : QWidget(parent)
    , m_mainwindow(mainwindow)
    , m_posX(0)
    , m_posY(0)
    , m_duration(0)
    , m_remaining(0)
{
    setWindowFlags(Qt::FramelessWindowHint | Qt::Tool | Qt::WindowStaysOnTopHint);
    setAttribute(Qt::WA_TranslucentBackground);
    setFixedSize(280, 120);

    m_iconLabel = new QLabel(this);
    m_iconLabel->setScaledContents(true);
    QGraphicsOpacityEffect *iconOpacity = new QGraphicsOpacityEffect(m_iconLabel);
    iconOpacity->setOpacity(0.3);
    m_iconLabel->setGraphicsEffect(iconOpacity);
    m_iconLabel->lower();

    m_titleLabel = new QLabel(this);
    m_titleLabel->setStyleSheet("color: #333333; font-size: 15px; font-weight: bold;");
    m_titleLabel->raise();

    m_textLabel = new QLabel(this);
    m_textLabel->setStyleSheet("color: #555555; font-size: 13px;");
    m_textLabel->setWordWrap(true);
    m_textLabel->raise();

    m_progressBar = new QWidget(this);
    m_progressBar->setFixedHeight(3);
    m_progressBar->setStyleSheet("background: #888888; border-radius: 1px;");

    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, &Notify::updateProgress);

    hide();
}

void Notify::Show(const QString &title, const QString &maintext, const QString &iconPath, int time)
{
    if (m_timer->isActive()) {
        m_timer->stop();
    }

    m_titleLabel->setText(title);
    m_textLabel->setText(maintext);

    if (!iconPath.isEmpty()) {
        QPixmap pixmap(iconPath);
        if (!pixmap.isNull()) {
            m_iconLabel->setPixmap(pixmap);
        }
    } else {
        m_iconLabel->clear();
    }

    m_duration = time * 1000;
    m_remaining = m_duration;

    QWidget *imageLabel = m_mainwindow->ui->imagelabel;
    if (imageLabel) {
        QPoint globalPos = imageLabel->mapToGlobal(QPoint(0, imageLabel->height() - height()));
        move(globalPos);
    }

    m_progressBar->setFixedWidth(width() - 24);
    updateProgressBarWidth();

    show();
    raise();
    activateWindow();

    m_timer->start(50);
}

void Notify::updateProgress()
{
    m_remaining -= 50;

    if (m_remaining <= 0) {
        m_timer->stop();
        hideNotification();
        return;
    }

    updateProgressBarWidth();
}

void Notify::updateProgressBarWidth()
{
    if (m_duration <= 0) return;

    double progress = (double)m_remaining / m_duration;
    int barWidth = (int)((width() - 24) * progress);
    m_progressBar->setFixedWidth(barWidth);
}

void Notify::hideNotification()
{
    hide();
}

void Notify::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);

    m_iconLabel->setGeometry(width() / 2, 0, width() / 2, height());

    int textX = 20;
    int textW = width() / 2 - 15;
    m_titleLabel->setGeometry(textX, 10, textW, 25);
    m_textLabel->setGeometry(textX, 40, textW, height() - 60);

    m_progressBar->setGeometry(10, height() - 8, width() - 20, 3);
}

void Notify::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    QRect rect = this->rect();
    int radius = 10;

    QPainterPath path;
    path.addRoundedRect(rect, radius, radius);

    QColor bgColor(255, 255, 255, 240);
    painter.fillPath(path, bgColor);

    QPen borderPen(QColor(220, 220, 220, 200), 1);
    painter.setPen(borderPen);
    painter.drawPath(path);
}
