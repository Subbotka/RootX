#include "Models/Head/mainwindow.h"
#include "./ui_mainwindow.h"
#include "ui_objects.h"
#include <QFile>
#include <QTextStream>
#include <QVBoxLayout>
#include <QTimer>
#include <QPushButton>
#include <QMenu>
#include <QAction>
#include <QDebug>
#include <QCursor>
#include <QMouseEvent>
#include <QString>
#include "Models/Head/imagecontroller.h"
#include "Models/Head/elements.h"
#include "Models/Head/notify.h"

int MainWindow::base_size = 100;

void OperaFile::AddFile(const QString& fileName, const QString& content, const QString& filePath) {
    if (dataCount >= MAX_FILES) {
        return;
    }

    QFile file(filePath);
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        QString fileContent = in.readAll();
        data[dataCount] = {fileName, fileContent, filePath};
        dataCount++;
        file.close();
    }
}


void OperaFile::DelFile(int index) {
    if (index < 0 || index >= dataCount) return;
    for (int i = index; i < dataCount - 1; ++i) {
        data[i] = data[i + 1];
    }
    --dataCount;
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , lastDataCount(0)
    , activeBtnIndex(-1)
    , btnPressed(false)
    , m_object(nullptr)
    , m_element(nullptr)
    , m_gameLauncher(nullptr)
{
    ui->setupUi(this);

    originalPos = ui->imagelabel->pos();
    setMinimumSize(1680, 1050);
    setMaximumSize(1680, 1050);
    m_load = new Loading(this, this);
    m_load->ShowTimerWidget(4);
    m_imageController = new ImageController(this);
    m_imageController->setupHandAction(ui->actionhanddd, ui->imagelabel);
    ui->leftPanel_widget->hide();
    AddCategotyList();
    setBackgroundImage();//



    ui->verticalLayout->setAlignment(Qt::AlignTop);
    ui->verticalLayout->setContentsMargins(0, 0, 0, 0);
    ui->verticalLayout->setSpacing(2);

    updateTimer = new QTimer(this);
    connect(updateTimer, &QTimer::timeout, this, &MainWindow::updateFileList);
    updateTimer->start(100);
    this->installEventFilter(this);

    m_gameLauncher = new GameLauncher(this);
    m_gameLauncher->setParentWidget(this);

}

MainWindow::~MainWindow()
{
    delete m_gameLauncher;
    delete ui;
    delete m_object;
}

void MainWindow::setBackgroundImage()
{
    QPixmap bkgnd(":/new/prefix1/app_thing/fon2.png");

    bkgnd = bkgnd.scaled(this->centralWidget()->size(),
                         Qt::IgnoreAspectRatio,
                         Qt::SmoothTransformation);

    QPalette palette;
    palette.setBrush(QPalette::Window, bkgnd);

    this->centralWidget()->setAutoFillBackground(true);
    this->centralWidget()->setPalette(palette);
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);
    setBackgroundImage();
}


RootObj tempData;
bool MainWindow::eventFilter(QObject* obj, QEvent* event) {

    QMouseEvent* mouseEvent = static_cast<QMouseEvent*>(event);

    if (event->type() == QEvent::MouseButtonRelease && mouseEvent->button() == Qt::LeftButton) {
        QPoint globalPos = QCursor::pos();
        QPoint localPos = ui->imagelabel->mapFromGlobal(globalPos);
        if (ui->imagelabel->rect().contains(localPos) && btnPressed && activeBtnIndex != -1) {
            if (statusActivWidget) {
                tracer_file(ui->imagelabel, tempData.fileName, tempData.content, tempData.filePath);
                tempData = RootObj{};
                statusActivWidget = false;
            }
            btnPressed = false;
            activeBtnIndex = -1;
            return true;
        }
        btnPressed = false;
        activeBtnIndex = -1;
    }

    return QMainWindow::eventFilter(obj, event);
}


void MainWindow::updateFileList() {
    if (operaFile.dataCount > lastDataCount) {

        for (int i = lastDataCount; i < operaFile.dataCount; ++i) {
            QString name = operaFile.data[i].fileName + " | # " + QString::number(i + 1);
            QString content = operaFile.data[i].content;
            QString filePath = operaFile.data[i].filePath;
            QPushButton* btn = new QPushButton(name);
            btn->setFixedHeight(50);
            btn->setStyleSheet("QPushButton { background-color: white; border: 1px solid #cccccc; text-align: left; padding-left: 10px; }");
            btn->setContextMenuPolicy(Qt::CustomContextMenu);

            QMenu* menu = new QMenu(btn);
            QAction* delAction = menu->addAction("Удалить");

            connect(delAction, &QAction::triggered, this, [this, btn, i, name]() {
                ui->verticalLayout_4->removeWidget(btn);
                btn->deleteLater();
                operaFile.DelFile(i);
                lastDataCount = 0;
                Notify *notify = new Notify(this, this);
                notify->Show("Удаление", name + " Удален !", "", 3);
            });

            connect(btn, &QPushButton::customContextMenuRequested, [menu](const QPoint& pos) {
                menu->exec(QCursor::pos());
            });

            connect(btn, &QPushButton::pressed, this, [this, i, name, content, filePath] () {
                statusActivWidget = true;
                if (tempData.fileName.isEmpty() && tempData.content.isEmpty()) {
                    qDebug() << "Запись пустая";
                }
                tempData = {name, content, filePath};
                btnPressed = true;
                activeBtnIndex = i;
            });

            ui->verticalLayout_4->addWidget(btn);
        }
    }

    lastDataCount = operaFile.dataCount;
}

void MainWindow::on_pushButton_clicked() {
    showFileFolder(operaFile);
}

void MainWindow::on_action_2_triggered() {
    showFileFolder(operaFile);
}
void MainWindow::on_action_11_triggered() {
    showRightPanel = showRightPanel ? false : true;
    showRightPanel ? ui->rightPanel_widget->show() : ui->rightPanel_widget->hide();
    qDebug() << showRightPanel;
}

void MainWindow::tracer_file(QWidget* imagelabel, const QString& namefile, const QString& content, const QString& filePath) {
    if (!imagelabel) return;

    Objects *m_test = new Objects(namefile, content, filePath, this);
    m_test->setParent(ui->imagelabel);
    m_test->setGeometry(10, 10, 200, 100);
    m_test->show();
    m_test->OpenInTree(namefile, content, filePath); // Open
}

void MainWindow::catchTarget(QString namefile, QString content, QString filePath, QWidget *parent) {
    m_obj = {namefile, content, filePath};
    m_target = parent;
    ui->selected_action->setText("Выбрано: " + m_obj.fileName);
}


void MainWindow::on_pushButton_3_clicked()
{
    showRightPanel = showRightPanel ? false : true;
    showRightPanel ? ui->rightPanel_widget->show() : ui->rightPanel_widget->hide();
}


void MainWindow::on_copy_action_triggered()
{
    if (m_obj.fileName.isEmpty()) return;
    QString copyName = m_obj.fileName + " Копия";
    if (m_obj.fileName != copyName) {
        tracer_file(ui->imagelabel,copyName, m_obj.content, m_obj.filePath);
    }
}


void MainWindow::on_forward_action_triggered()
{
    if (m_target) {
        m_target->raise();
    }
    else {
        Notify *notify = new Notify(this, this);
        notify->Show("Ошибка", "Объект не найден !", "", 3);
    }
}

void MainWindow::on_back_action_triggered()
{
    if (m_target) {
        m_target->lower();
    }
    else {
        Notify *notify = new Notify(this, this);
        notify->Show("Ошибка", "Объект не найден !", "", 3);
    }
}

void MainWindow::on_add_object_action_triggered()
{
    Elements *m_element = new Elements(this, ui->imagelabel);
    m_element->AddElement();
}

void MainWindow::on_action_6_triggered()
{
    if (m_gameLauncher) {
        m_gameLauncher->launchGame();
    }
}

void MainWindow::on_clear_action_triggered()
{
    QList<QWidget*> children = ui->imagelabel->findChildren<QWidget*>();
    for (QWidget* child : children) {
        child->close();
        child->deleteLater();
    }
    m_obj = RootObj();
    m_target = nullptr;
    Notify *notify = new Notify(this, this);
    notify->Show("Отчистка", "Все объекты и элементы удалены !", "", 3);

}


void MainWindow::on_pushButton_2_clicked()
{
    showLeftPanel = showLeftPanel ? false : true;
    showLeftPanel ? ui->leftPanel_widget->show() : ui->leftPanel_widget->hide();
}


void MainWindow::on_action_8_triggered()
{
    showLeftPanel = showLeftPanel ? false : true;
    showLeftPanel ? ui->leftPanel_widget->show() : ui->leftPanel_widget->hide();
}

void MainWindow::on_to_original_triggered()
{
    ui->imagelabel->move(originalPos);
}

