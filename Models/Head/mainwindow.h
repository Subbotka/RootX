#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QResizeEvent>//
#include <QMainWindow>
#include <QString>
#include <QVBoxLayout>
#include <QTimer>
#include <QMouseEvent>
#include <QLabel>
#include <QTextEdit>
#include <QPoint>
#include <QFileDialog>
#include "objects.h"
#include "imagecontroller.h"
#include "gamelauncher.h"
#include "loading.h"
#include <QVector>
class Objects;
class Elements;
class Loading;
QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

struct RootObj {
    QString fileName;
    QString content;
    QString filePath;
};

class OperaFile {
public:
    static const int MAX_FILES = 100;
    RootObj data[MAX_FILES];
    int dataCount = 0;

    void AddFile(const QString& fileName, const QString& content, const QString& filePath);
    void DelFile(int index);
    bool IsFull() const { return dataCount >= MAX_FILES; }

};


class ListObject {
public:
    struct Item {
        QString name;
        QString iconPath;
        std::function<void(TFile*, const QString&)> createAction;
    };
    struct Category {
        QString name;
        QVector<Item> items;
    };
    QVector<Item> itemsGistogram;
    QVector<Item> itemsGraph;
    QVector<Item> itemsShapes;
    QVector<Category> category;
    void initData();

};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    Ui::MainWindow *ui;
    ImageController *m_imageController;
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    OperaFile operaFile;
    ListObject listobject;

    void tracer_file(QWidget* imagelabel, const QString& namefile, const QString& content,  const QString& filePath);
    void setBackgroundImage();//
    void catchTarget(QString namefile, QString content, QString filePath, QWidget *parent);
    bool showLeftPanel = false;

protected:
    bool eventFilter(QObject* obj, QEvent* event) override;
    void resizeEvent(QResizeEvent *event) override;//

private slots:
    void on_pushButton_clicked();
    void updateFileList();
    void on_action_2_triggered();
    void on_action_11_triggered();
    void on_pushButton_3_clicked();
    void on_add_object_action_triggered();
    void on_copy_action_triggered();
    void on_forward_action_triggered();
    void on_back_action_triggered();
    void on_clear_action_triggered();
    void on_action_6_triggered();
    void on_pushButton_2_clicked();
    void on_action_8_triggered();
    void on_to_original_triggered();

private:
    void AddCategotyList();
    QPoint originalPos;
    QVBoxLayout* scrollLayout = nullptr;
    QTimer* updateTimer = nullptr;
    int lastDataCount = 0;
    bool btnPressed = false;
    bool showRightPanel = true;
    bool statusActivWidget = false;
    int activeBtnIndex = -1;

    RootObj m_obj;
    QWidget *m_target;
    Elements *m_element;
    Objects *m_object;
    Loading *m_load;

    static int base_size;
    GameLauncher *m_gameLauncher;

};

void showFileFolder(OperaFile& operaFile);

#endif // MAINWINDOW_H
