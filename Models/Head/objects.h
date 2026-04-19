#ifndef OBJECTS_H
#define OBJECTS_H

#include <QWidget>
#include <QDebug>
#include <QMessageBox>
#include <QMouseEvent>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include "TH1.h"
#include "TCanvas.h"
#include "Models/Lib/TCanvasWidget.h"
#include <TFile.h>
#include <TKey.h>
#include <TROOT.h>
#include <TTree.h>
#include <TBranch.h>
#include <TLeaf.h>
#include <QTreeWidget>
#include <QTreeWidgetItem>
#include <QInputDialog>

class MainWindow;

namespace Ui {
class Objects;
}

class Objects : public QWidget
{
    Q_OBJECT

public:
    Ui::Objects *ui;
    explicit Objects(const QString& namefile,
                     const QString& content,
                     const QString& filePath,
                     MainWindow *mainwindow = nullptr,
                     QWidget *parent = nullptr);
    TCanvasWidget* tCanvas = nullptr;
    ~Objects();

    void OpenInTree(const QString& namefile, const QString& content, const QString& filePath);
    void OpenInCanvas(QTreeWidgetItem *item, int column);
    void AddObject();
    void setupEditPanel();

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private slots:
    void on_close_button_clicked();
    void onTreeItemClicked(QTreeWidgetItem *item, int column);
    void on_app_button_clicked();
    void on_update_button_clicked();
    void onEditNameClicked();
    void onDuplicateClicked();
    void onDeleteClicked();
    void onApplyParamsClicked();

private:
    void addDirectoryItems(TDirectory *dir, QTreeWidgetItem *parentItem);
    void populateEditPanel(QTreeWidgetItem *item);
    void updateObjectName(TObject *obj, const QString &newName);
    void duplicateObject(TObject *obj);
    void deleteObject(TObject *obj);
    bool saveFile();
    void refreshTree();

    MainWindow *m_mainwindow;
    QPoint m_dragPosition;
    bool m_dragging = false;
    bool m_resizing = false;
    TFile *currentFile;
    QPoint m_resizeStartPos;
    QRect m_originalGeometry;
    QTreeWidget *treeWidget;
    QTreeWidgetItem *currentItem;
    TObject *currentObject;

    QString m_namefile;
    QString m_content;
    QString m_filePath;

    QLineEdit *nameEdit;
    QPushButton *editNameBtn;
    QPushButton *duplicateBtn;
    QPushButton *deleteBtn;
    QLabel *typeLabel;
    QLabel *infoLabel;

    QLineEdit *paramTitleEdit;
    QLineEdit *paramXMinEdit;
    QLineEdit *paramXMaxEdit;
    QLineEdit *paramYMinEdit;
    QLineEdit *paramYMaxEdit;
    QLineEdit *paramBinsEdit;
    QLineEdit *paramFormulaEdit;
    QLineEdit *paramTF1XMinEdit;
    QLineEdit *paramTF1XMaxEdit;
    QPushButton *applyParamsBtn;
};

#endif
