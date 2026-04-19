#include "Models/Head/objects.h"
#include "ui_objects.h"
#include "Models/Head/mainwindow.h"
#include "ui_mainwindow.h"
#include "Models/Head/imagecontroller.h"

#include <QMouseEvent>
#include <QDebug>

#include "TGraph.h"
#include "TPaveText.h"
#include "TH1.h"
#include "TH2.h"
#include "TH3.h"
#include "TPaveText.h"
#include "TCanvas.h"
#include "Models/Lib/TCanvasWidget.h"
#include <TFile.h>
#include <TKey.h>
#include <TROOT.h>
#include <TTree.h>
#include <TBranch.h>
#include <TLeaf.h>
#include <TH1F.h>
#include <TH1.h>
#include "TF1.h"
#include <TVirtualPad.h>
#include <TGraph2D.h>
#include <vector>
#include <algorithm>
#include <QMessageBox>
#include <QInputDialog>
#include <QScrollArea>
#include <QGroupBox>
#include "TF1.h"




Objects::Objects(const QString& namefile,
                 const QString& content,
                 const QString& filePath,
                 MainWindow *mainwindow,
                 QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Objects)
    , m_mainwindow(mainwindow)
    , treeWidget(nullptr)
    , currentFile(nullptr)
{
    ui->setupUi(this);
    setMouseTracking(true);
    //this->setStyleSheet("background-color: white;");
    ui->title_label->setText(namefile);
    m_namefile = namefile;
    m_content = content;
    m_filePath = filePath;
    setupEditPanel();
}

Objects::~Objects()
{
    delete ui;
}

void Objects::setupEditPanel()
{
    QLayout *oldLayout = ui->widget_4->layout();
    if (oldLayout) {
        QLayoutItem *child;
        while ((child = oldLayout->takeAt(0)) != nullptr) {
            if (child->widget()) {
                child->widget()->setParent(nullptr);
                delete child->widget();
            }
            delete child;
        }
        delete oldLayout;
    }

    QVBoxLayout *mainLayout = new QVBoxLayout(ui->widget_4);
    mainLayout->setContentsMargins(5, 5, 5, 5);
    mainLayout->setSpacing(5);

    QLabel *headerLabel = new QLabel("Редактор", ui->widget_4);
    headerLabel->setStyleSheet("font-weight: bold;");
    mainLayout->addWidget(headerLabel);

    QFrame *line = new QFrame(ui->widget_4);
    line->setFrameShape(QFrame::HLine);
    mainLayout->addWidget(line);

    QHBoxLayout *nameRow = new QHBoxLayout();
    nameRow->setSpacing(5);
    QLabel *nameLbl = new QLabel("Имя:", ui->widget_4);
    nameRow->addWidget(nameLbl);
    nameEdit = new QLineEdit(ui->widget_4);
    nameRow->addWidget(nameEdit, 1);
    editNameBtn = new QPushButton("OK", ui->widget_4);
    editNameBtn->setFixedWidth(40);
    nameRow->addWidget(editNameBtn);
    mainLayout->addLayout(nameRow);

    QFrame *sep1 = new QFrame(ui->widget_4);
    sep1->setFrameShape(QFrame::HLine);
    mainLayout->addWidget(sep1);

    typeLabel = new QLabel("Тип: -", ui->widget_4);
    mainLayout->addWidget(typeLabel);

    infoLabel = new QLabel("Инфо: -", ui->widget_4);
    infoLabel->setWordWrap(true);
    mainLayout->addWidget(infoLabel);

    QFrame *sep2 = new QFrame(ui->widget_4);
    sep2->setFrameShape(QFrame::HLine);
    mainLayout->addWidget(sep2);

    QLabel *paramsLabel = new QLabel("Параметры:", ui->widget_4);
    paramsLabel->setStyleSheet("font-weight: bold;");
    mainLayout->addWidget(paramsLabel);

    paramTitleEdit = new QLineEdit(ui->widget_4);
    paramTitleEdit->setPlaceholderText("Title...");
    mainLayout->addWidget(paramTitleEdit);

    QHBoxLayout *xRow = new QHBoxLayout();
    xRow->setSpacing(5);
    paramXMinEdit = new QLineEdit(ui->widget_4);
    paramXMinEdit->setPlaceholderText("X min");
    xRow->addWidget(paramXMinEdit);
    paramXMaxEdit = new QLineEdit(ui->widget_4);
    paramXMaxEdit->setPlaceholderText("X max");
    xRow->addWidget(paramXMaxEdit);
    mainLayout->addLayout(xRow);

    QHBoxLayout *yRow = new QHBoxLayout();
    yRow->setSpacing(5);
    paramYMinEdit = new QLineEdit(ui->widget_4);
    paramYMinEdit->setPlaceholderText("Y min");
    yRow->addWidget(paramYMinEdit);
    paramYMaxEdit = new QLineEdit(ui->widget_4);
    paramYMaxEdit->setPlaceholderText("Y max");
    yRow->addWidget(paramYMaxEdit);
    mainLayout->addLayout(yRow);

    paramBinsEdit = new QLineEdit(ui->widget_4);
    paramBinsEdit->setPlaceholderText("Bins...");
    mainLayout->addWidget(paramBinsEdit);

    QLabel *formulaLabel = new QLabel("Функция:", ui->widget_4);
    formulaLabel->setStyleSheet("font-weight: bold;");
    mainLayout->addWidget(formulaLabel);

    paramFormulaEdit = new QLineEdit(ui->widget_4);
    paramFormulaEdit->setPlaceholderText("sin(x), x^2, exp(-x)...");
    mainLayout->addWidget(paramFormulaEdit);

    QLabel *tf1Label = new QLabel("TF1 диапазон:", ui->widget_4);
    tf1Label->setStyleSheet("font-weight: bold;");
    mainLayout->addWidget(tf1Label);

    QHBoxLayout *tf1Row = new QHBoxLayout();
    tf1Row->setSpacing(5);
    paramTF1XMinEdit = new QLineEdit(ui->widget_4);
    paramTF1XMinEdit->setPlaceholderText("xmin");
    tf1Row->addWidget(paramTF1XMinEdit);
    paramTF1XMaxEdit = new QLineEdit(ui->widget_4);
    paramTF1XMaxEdit->setPlaceholderText("xmax");
    tf1Row->addWidget(paramTF1XMaxEdit);
    mainLayout->addLayout(tf1Row);

    applyParamsBtn = new QPushButton("Применить", ui->widget_4);
    mainLayout->addWidget(applyParamsBtn);

    QFrame *sep3 = new QFrame(ui->widget_4);
    sep3->setFrameShape(QFrame::HLine);
    mainLayout->addWidget(sep3);

    duplicateBtn = new QPushButton("Дублировать", ui->widget_4);
    mainLayout->addWidget(duplicateBtn);

    deleteBtn = new QPushButton("Удалить", ui->widget_4);
    mainLayout->addWidget(deleteBtn);

    mainLayout->addStretch();

    connect(editNameBtn, &QPushButton::clicked, this, &Objects::onEditNameClicked);
    connect(duplicateBtn, &QPushButton::clicked, this, &Objects::onDuplicateClicked);
    connect(deleteBtn, &QPushButton::clicked, this, &Objects::onDeleteClicked);
    connect(nameEdit, &QLineEdit::returnPressed, this, &Objects::onEditNameClicked);
    connect(applyParamsBtn, &QPushButton::clicked, this, &Objects::onApplyParamsClicked);

    ui->widget_4->setLayout(mainLayout);
}

void Objects::populateEditPanel(QTreeWidgetItem *item)
{
    currentItem = item;

    if (!item) {
        nameEdit->setText("");
        typeLabel->setText("Тип: -");
        infoLabel->setText("Информация: -");
        return;
    }

    QVariant data = item->data(0, Qt::UserRole);
    if (!data.isValid()) {
        nameEdit->setText(item->text(0));
        typeLabel->setText("Тип: " + item->text(1));
        infoLabel->setText("Информация: QTreeWidgetItem без объекта");
        return;
    }

    quintptr ptr = data.value<quintptr>();
    currentObject = reinterpret_cast<TObject*>(ptr);

    QString txt = item->text(0);
    int pos = txt.indexOf(' ');
    if (pos >= 0 && pos < txt.length() - 1) {
        txt = txt.mid(pos + 1);
    }
    nameEdit->setText(txt);
    typeLabel->setText("Тип: " + item->text(1));

    paramTitleEdit->clear();
    paramXMinEdit->clear();
    paramXMaxEdit->clear();
    paramYMinEdit->clear();
    paramYMaxEdit->clear();
    paramBinsEdit->clear();
    paramFormulaEdit->clear();
    paramTF1XMinEdit->clear();
    paramTF1XMaxEdit->clear();

    if (currentObject && !currentObject->IsZombie()) {
        QString className = currentObject->ClassName();
        QString infoText = "Класс: " + className;

        if (currentObject->InheritsFrom("TTree")) {
            TTree *tree = dynamic_cast<TTree*>(currentObject);
            if (tree) {
                infoText += "\nЗаписей: " + QString::number(tree->GetEntries());
                infoText += ", Ветвей: " + QString::number(tree->GetListOfBranches()->GetEntries());
            }
        } else if (currentObject->InheritsFrom("TH1")) {
            TH1 *h = dynamic_cast<TH1*>(currentObject);
            if (h) {
                infoText += "\n bins: " + QString::number(h->GetNbinsX());
            }
        } else if (currentObject->InheritsFrom("TBranch")) {
            TBranch *b = dynamic_cast<TBranch*>(currentObject);
            if (b) {
                infoText += "\nДерево: " + QString(b->GetTree() ? b->GetTree()->GetName() : "null");
            }
        }

        infoLabel->setText(infoText);
    } else {
        infoLabel->setText("Информация: Объект недоступен");
        currentObject = nullptr;
    }
}

void Objects::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        if (event->pos().x() > width() - 20 || event->pos().y() > height() - 20) {
            m_resizing = true;
            m_resizeStartPos = event->globalPosition().toPoint();
            m_originalGeometry = geometry();
        } else {
            m_dragging = true;
            m_dragPosition = event->globalPosition().toPoint() - pos();
        }
        event->accept();
        m_mainwindow->catchTarget(m_namefile, m_content, m_filePath, this);
    }
}

void Objects::mouseMoveEvent(QMouseEvent *event)
{
    if (m_resizing) {
        QPoint delta = event->globalPosition().toPoint() - m_resizeStartPos;
        QRect newGeo = m_originalGeometry;
        newGeo.setRight(newGeo.right() + delta.x());
        newGeo.setBottom(newGeo.bottom() + delta.y());

        if (newGeo.width() < 100) newGeo.setWidth(100);
        if (newGeo.height() < 60) newGeo.setHeight(60);

        QWidget *parent = parentWidget();
        if (parent) {
            if (newGeo.right() > parent->width()) newGeo.setRight(parent->width());
            if (newGeo.bottom() > parent->height()) newGeo.setBottom(parent->height());
        }

        setGeometry(newGeo);
        event->accept();

    } else if (m_dragging) {
        QPoint globalPos = event->globalPosition().toPoint();
        QPoint newPos = globalPos - m_dragPosition;

        QWidget *parent = parentWidget();
        if (parent) {
            if (newPos.x() < 0) newPos.setX(0);
            if (newPos.y() < 0) newPos.setY(0);
            if (newPos.x() + width() > parent->width())
                newPos.setX(parent->width() - width());
            if (newPos.y() + height() > parent->height())
                newPos.setY(parent->height() - height());
        }

        move(newPos);
        event->accept();

    } else {
        if (event->pos().x() > width() - 20 || event->pos().y() > height() - 20)
            setCursor(Qt::SizeFDiagCursor);
        else
            setCursor(Qt::ArrowCursor);
    }
}


void Objects::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_dragging = false;
        m_resizing = false;
        event->accept();
    }
}

void Objects::on_close_button_clicked()
{
    this->close();
    // или
    // delete this;  // удалить виджет
}
void Objects::OpenInTree(const QString& namefile, const QString& content, const QString& filePath)
{
    ui->name_label->setText("Древо: " + namefile);
    if (currentFile) {
        currentFile->Close();
        delete currentFile;
        currentFile = nullptr;
    }

    treeWidget = ui->widget_2->findChild<QTreeWidget*>();
    if (!treeWidget) {
        treeWidget = new QTreeWidget(ui->widget_2);
        if (ui->widget_2->layout()) {
            ui->widget_2->layout()->addWidget(treeWidget);
        }
    }
    treeWidget->clear();

    QFileInfo fileInfo(filePath);
    if (!fileInfo.exists()) {
        QTreeWidgetItem *errorItem = new QTreeWidgetItem(treeWidget);
        errorItem->setText(0, "❌ Файл не существует");
        return;
    }

    currentFile = TFile::Open(filePath.toUtf8().constData());
    if (!currentFile || currentFile->IsZombie()) {
        // new QTreeWidgetItem(treeWidget)->setText(0, "❌ Ошибка ROOT: не удалось открыть файл");
        return;
    }




    // Получаем verticalLayout_4 из widget_2
    QVBoxLayout *layout = qobject_cast<QVBoxLayout*>(ui->widget_2->layout());
    if (!layout) return;

    // Удаляем старую таблицу если есть
    QTreeWidget *oldTree = ui->widget_2->findChild<QTreeWidget*>();
    if (oldTree) {
        delete oldTree;
    }

    // Создаем новую таблицу
    treeWidget = new QTreeWidget(ui->widget_2);
    treeWidget->setObjectName("fileTreeWidget");
    treeWidget->setHeaderLabels({"Имя", "Тип"});
    treeWidget->setColumnWidth(0, 200);
    treeWidget->setColumnWidth(1, 150);
    treeWidget->setAlternatingRowColors(true);

    // Добавляем таблицу в layout (она будет третьим элементом после widget_6 и app_button)
    layout->insertWidget(1, treeWidget); // Вставляем между widget_6 и app_button

    // Настраиваем stretch факторы
    layout->setStretch(0, 0); // widget_6 - не растягивается
    layout->setStretch(1, 999); // treeWidget - растягивается на всё свободное место
    layout->setStretch(2, 0); // app_button - не растягивается
    QString filePathStr = filePath;
    currentFile = TFile::Open(filePathStr.toLocal8Bit().constData(), "READ");

    if (!currentFile || currentFile->IsZombie()) {
        QTreeWidgetItem *errorItem = new QTreeWidgetItem(treeWidget);
        errorItem->setText(0, "❌ Ошибка открытия файла");
        errorItem->setText(1, "Проверьте путь и права доступа");

        if (currentFile) {
            delete currentFile;
            currentFile = nullptr;
        }
        return;
    }

    TList *keys = currentFile->GetListOfKeys();
    if (!keys) {
        QTreeWidgetItem *errorItem = new QTreeWidgetItem(treeWidget);
        errorItem->setText(0, "❌ Нет ключей в файле");
        errorItem->setText(1, "");
        return;
    }

    if (keys->GetEntries() == 0) {
        QTreeWidgetItem *emptyItem = new QTreeWidgetItem(treeWidget);
        emptyItem->setText(0, "📭 Файл пуст");
        emptyItem->setText(1, "");
        return;
    }

    QTreeWidgetItem *rootItem = new QTreeWidgetItem(treeWidget);
    rootItem->setText(0, "📁 " + namefile);
    rootItem->setText(1, "TFile");
    rootItem->setExpanded(true);
    rootItem->setData(0, Qt::UserRole, QVariant::fromValue((quintptr)currentFile));

    addDirectoryItems(currentFile, rootItem);
    treeWidget->expandItem(rootItem);

    connect(treeWidget, &QTreeWidget::itemClicked,
            this, &Objects::onTreeItemClicked);
}

// Исправленная версия addDirectoryItems
void Objects::addDirectoryItems(TDirectory *dir, QTreeWidgetItem *parentItem) {
    if (!dir || !parentItem) return;

    TList *keys = dir->GetListOfKeys();
    if (!keys) return;

    TIter next(keys);
    TKey *key;

    while ((key = (TKey*)next())) {
        if (!key) continue;

        // Читаем объект из ключа
        TObject *obj = key->ReadObj();
        if (!obj) continue;

        QTreeWidgetItem *item = new QTreeWidgetItem(parentItem);

        // Определяем иконку в зависимости от типа
        QString icon = "📄"; // документ по умолчанию
        if (obj->InheritsFrom("TDirectory") || obj->InheritsFrom("TDirectoryFile")) {
            icon = "📁"; // папка
        } else if (obj->InheritsFrom("TH1") || obj->InheritsFrom("TH2") || obj->InheritsFrom("TH3")) {
            icon = "📊"; // гистограмма
        } else if (obj->InheritsFrom("TGraph")) {
            icon = "📈"; // график
        } else if (obj->InheritsFrom("TTree") || obj->InheritsFrom("TNtuple")) {
            icon = "🌲"; // дерево
        } else if (obj->InheritsFrom("TCanvas")) {
            icon = "🎨"; // канвас
        } else if (obj->InheritsFrom("TF1")) {
            icon = "📉"; // функция
        }

        item->setText(0, QString("%1 %2").arg(icon).arg(obj->GetName()));
        item->setText(1, obj->ClassName());

        // Сохраняем указатель на объект
        item->setData(0, Qt::UserRole, QVariant::fromValue((quintptr)obj));

        // Если это директория, рекурсивно обходим её
        if (obj->InheritsFrom("TDirectory") || obj->InheritsFrom("TDirectoryFile")) {
            TDirectory *subDir = dynamic_cast<TDirectory*>(obj);
            if (subDir && subDir != dir) { // предотвращаем бесконечную рекурсию
                addDirectoryItems(subDir, item);
            }
        }
        // Если это TTree или TNtuple, добавляем ветви как дочерние элементы
        else if (obj->InheritsFrom("TTree") || obj->InheritsFrom("TNtuple")) {
            TTree *tree = dynamic_cast<TTree*>(obj);
            if (tree) {
                TObjArray *branches = tree->GetListOfBranches();
                if (branches) {
                    TIter branchIter(branches);
                    TBranch *branch;
                    while ((branch = (TBranch*)branchIter())) {
                        QTreeWidgetItem *branchItem = new QTreeWidgetItem(item);
                        branchItem->setText(0, QString("🌿 %1").arg(branch->GetName()));
                        branchItem->setText(1, "TBranch");
                        branchItem->setData(0, Qt::UserRole, QVariant::fromValue((quintptr)branch));

                        // Добавляем листья (leaves) для каждой ветви
                        TObjArray *leafList = branch->GetListOfLeaves();
                        if (leafList) {
                            TIter leafIter(leafList);
                            TLeaf *leaf;
                            while ((leaf = (TLeaf*)leafIter())) {
                                QTreeWidgetItem *leafItem = new QTreeWidgetItem(branchItem);
                                QString typeName = leaf->GetTypeName();
                                leafItem->setText(0, QString("🍃 %1").arg(leaf->GetName()));
                                leafItem->setText(1, typeName);
                                leafItem->setData(0, Qt::UserRole, QVariant::fromValue((quintptr)leaf));
                            }
                        }
                    }
                }
            }
        }
    }
}

void Objects::onTreeItemClicked(QTreeWidgetItem *item, int column)
{
    if (!item) return;

    Q_UNUSED(column);
    populateEditPanel(item);
    OpenInCanvas(item, column);
    qDebug() << "onTreeItemClicked called - Item:" << item->text(0);

    QVariant data = item->data(0, Qt::UserRole);
    if (!data.isValid()) return;

    quintptr ptr = data.value<quintptr>();
    TObject *obj = reinterpret_cast<TObject*>(ptr);

    if (!obj || obj->IsZombie()) return;

    qDebug() << "Выбран объект:" << obj->GetName() << "Тип:" << obj->ClassName();

    QLayout *oldLayout = ui->widget_5->layout();
    if (oldLayout) {
        QLayoutItem *child;
        while ((child = oldLayout->takeAt(0)) != nullptr) {
            if (child->widget()) {
                child->widget()->setParent(nullptr);
                delete child->widget();
            }
            delete child;
        }
        delete oldLayout;
    }

    QVBoxLayout *layout = new QVBoxLayout(ui->widget_5);
    layout->setContentsMargins(0, 0, 0, 0);

    TCanvasWidget *canvasWidget = new TCanvasWidget(ui->widget_5);
    canvasWidget->setMinimumSize(200, 200);

    TCanvas *canvas = canvasWidget->getCanvas();
    if (canvas) {
        canvas->cd();
        canvas->Clear();

        if (obj->InheritsFrom("TH1")) {
            ((TH1*)obj)->Draw();
        } else if (obj->InheritsFrom("TH2")) {
            ((TH2*)obj)->Draw("COLZ");
        } else if (obj->InheritsFrom("TH3")) {
            ((TH3*)obj)->Draw();
        } else if (obj->InheritsFrom("TGraph")) {
            ((TGraph*)obj)->Draw("AL");
        } else if (obj->InheritsFrom("TTree")) {
            TPaveText *pt = new TPaveText(0.1, 0.1, 0.9, 0.9);
            TTree *tree = (TTree*)obj;
            pt->AddText(QString("Tree: %1").arg(tree->GetName()).toLocal8Bit());
            pt->AddText(QString("Entries: %1").arg(tree->GetEntries()).toLocal8Bit());
            pt->AddText(QString("Branches: %1").arg(tree->GetListOfBranches()->GetEntries()).toLocal8Bit());
            pt->Draw();
        } else if (obj->InheritsFrom("TBranch")) {
            TBranch *branch = (TBranch*)obj;
            TTree *tree = branch->GetTree();
            if (tree) {
                TLeaf *leaf = (TLeaf*)branch->GetListOfLeaves()->First();
                if (leaf) {
                    QString typeName = leaf->GetTypeName();
                    qDebug() << "Branch:" << branch->GetName() << "Type:" << typeName;
                    if (typeName == "Int_t" || typeName == "Float_t" || typeName == "Double_t") {
                        QString drawCmd = QString("%1 >>htemp(100)").arg(branch->GetName());
                        tree->Draw(drawCmd.toLocal8Bit().constData());
                        TH1 *htemp = (TH1*)gDirectory->Get("htemp");
                        qDebug() << "htemp pointer:" << htemp;
                        if (htemp) {
                            canvas->cd();
                            htemp->Draw();
                        } else {
                            TPaveText *pt = new TPaveText(0.1, 0.1, 0.9, 0.9);
                            pt->AddText(QString("No data in branch: %1").arg(branch->GetName()).toLocal8Bit());
                            pt->Draw();
                        }
                    } else {
                        TPaveText *pt = new TPaveText(0.1, 0.1, 0.9, 0.9);
                        pt->AddText(QString("Branch: %1").arg(branch->GetName()).toLocal8Bit());
                        pt->AddText(QString("Type: %1").arg(typeName).toLocal8Bit());
                        pt->Draw();
                    }
                }
            }
        } else if (obj->InheritsFrom("TLeaf")) {
            TPaveText *pt = new TPaveText(0.1, 0.1, 0.9, 0.9);
            TLeaf *leaf = (TLeaf*)obj;
            pt->AddText(QString("Leaf: %1").arg(leaf->GetName()).toLocal8Bit());
            pt->AddText(QString("Type: %1").arg(leaf->GetTypeName()).toLocal8Bit());
            pt->AddText(QString("Title: %1").arg(leaf->GetTitle()).toLocal8Bit());
            pt->Draw();
        } else if (obj->InheritsFrom("TCanvas")) {
            TCanvas *c = (TCanvas*)obj;
            c->DrawClonePad();
        } else {
            obj->Draw();
        }

        canvas->Update();
        canvas->Modified();
    }

    layout->addWidget(canvasWidget);
    ui->widget_5->setLayout(layout);
}



void Objects::OpenInCanvas(QTreeWidgetItem *item, int column) {

    if (!item) return;

    Q_UNUSED(column)

    qDebug() << "onTreeItemClicked called - Item:" << item->text(0);

    // Получаем объект из данных элемента
    QVariant data = item->data(0, Qt::UserRole);
    if (data.isValid()) {
        quintptr ptr = data.value<quintptr>();
        TObject *obj = reinterpret_cast<TObject*>(ptr);

        if (obj && !obj->IsZombie()) {
            qDebug() << "Выбран объект:" << obj->GetName()
                << "Тип:" << obj->ClassName();

            // Очищаем widget_5 перед отображением нового объекта
            QLayout *oldLayout = ui->tab->layout();
            if (oldLayout) {
                // Удаляем старый layout и все виджеты в нем
                QLayoutItem *item;
                while ((item = oldLayout->takeAt(0)) != nullptr) {
                    delete item->widget();
                    delete item;
                }
                delete oldLayout;
            }

            // Создаем новый layout для widget_5
            QVBoxLayout *layout = new QVBoxLayout(ui->tab);
            layout->setContentsMargins(0, 0, 0, 0);

            // Создаем Canvas для отображения ROOT объекта
            TCanvasWidget *canvasWidget = new TCanvasWidget(ui->tab);
            canvasWidget->setMinimumSize(200, 200);

            // Отображаем объект на канвасе
            if (canvasWidget->getCanvas()) {
                canvasWidget->getCanvas()->cd();
                canvasWidget->getCanvas()->Clear();

                // Рисуем объект в зависимости от его типа
                if (obj->InheritsFrom("TH1")) {
                    ((TH1*)obj)->Draw();
                } else if (obj->InheritsFrom("TH2")) {
                    ((TH2*)obj)->Draw("COLZ");
                } else if (obj->InheritsFrom("TGraph")) {
                    ((TGraph*)obj)->Draw("AL");
                } else if (obj->InheritsFrom("TTree")) {
                    // Для TTree показываем информацию
                    TPaveText *pt = new TPaveText(0.1, 0.1, 0.9, 0.9);
                    TTree *tree = (TTree*)obj;
                    pt->AddText(QString("Tree: %1").arg(tree->GetName()).toLocal8Bit());
                    pt->AddText(QString("Entries: %1").arg(tree->GetEntries()).toLocal8Bit());
                    pt->AddText(QString("Branches: %1").arg(tree->GetListOfBranches()->GetEntries()).toLocal8Bit());
                    pt->Draw();
                } else if (obj->InheritsFrom("TBranch")) {
                    TBranch *branch = (TBranch*)obj;
                    TTree *tree = branch->GetTree();
                    if (tree) {
                        TLeaf *leaf = (TLeaf*)branch->GetListOfLeaves()->First();
                        if (leaf) {
                            QString typeName = leaf->GetTypeName();
                            qDebug() << "Branch:" << branch->GetName() << "Type:" << typeName;
                            if (typeName == "Int_t" || typeName == "Float_t" || typeName == "Double_t") {
                                QString drawCmd = QString("%1 >>htemp(100)").arg(branch->GetName());
                                tree->Draw(drawCmd.toLocal8Bit().constData());
                                TH1 *htemp = (TH1*)gDirectory->Get("htemp");
                                qDebug() << "htemp pointer:" << htemp;
                                if (htemp) {
                                    canvasWidget->getCanvas()->cd();
                                    htemp->Draw();
                                } else {
                                    TPaveText *pt = new TPaveText(0.1, 0.1, 0.9, 0.9);
                                    pt->AddText(QString("No data in branch: %1").arg(branch->GetName()).toLocal8Bit());
                                    pt->Draw();
                                }
                            } else {
                                TPaveText *pt = new TPaveText(0.1, 0.1, 0.9, 0.9);
                                pt->AddText(QString("Branch: %1").arg(branch->GetName()).toLocal8Bit());
                                pt->AddText(QString("Type: %1").arg(typeName).toLocal8Bit());
                                pt->Draw();
                            }
                        }
                    }
                } else if (obj->InheritsFrom("TLeaf")) {
                    TPaveText *pt = new TPaveText(0.1, 0.1, 0.9, 0.9);
                    TLeaf *leaf = (TLeaf*)obj;
                    pt->AddText(QString("Leaf: %1").arg(leaf->GetName()).toLocal8Bit());
                    pt->AddText(QString("Type: %1").arg(leaf->GetTypeName()).toLocal8Bit());
                    pt->AddText(QString("Title: %1").arg(leaf->GetTitle()).toLocal8Bit());
                    pt->Draw();
                } else if (obj->InheritsFrom("TCanvas")) {
                    // Если ��то канвас, копируем его содержимое
                    TCanvas *c = (TCanvas*)obj;
                    c->DrawClonePad();
                } else {
                    // Для других объектов просто рисуем
                    obj->Draw();
                }

                canvasWidget->getCanvas()->Update();
                canvasWidget->getCanvas()->Modified();
            }

            layout->addWidget(canvasWidget);
            ui->tab->setLayout(layout);
        }
    }
}








void Objects::on_app_button_clicked()
{
    if (!m_mainwindow->showLeftPanel) {
        m_mainwindow->showLeftPanel = true;
        m_mainwindow->ui->leftPanel_widget->show();
        m_mainwindow->ui->imagelabel->raise();
    }
}

void Objects::onEditNameClicked()
{
    if (!currentObject && !currentItem) {
        QMessageBox::warning(this, "Ошибка", "Объект не выбран");
        return;
    }

    QString newName = nameEdit->text().trimmed();
    if (newName.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Введите имя");
        return;
    }

    if (currentObject) {
        updateObjectName(currentObject, newName);
    }

    if (currentItem) {
        QString oldText = currentItem->text(0);
        QString icon;
        if (oldText.contains("📁")) icon = "📁 ";
        else if (oldText.contains("📄")) icon = "📄 ";
        else if (oldText.contains("📊")) icon = "📊 ";
        else if (oldText.contains("📈")) icon = "📈 ";
        else if (oldText.contains("🌲")) icon = "🌲 ";
        else if (oldText.contains("🎨")) icon = "🎨 ";
        else if (oldText.contains("📉")) icon = "📉 ";
        else if (oldText.contains("🌿")) icon = "🌿 ";
        else if (oldText.contains("🍃")) icon = "🍃 ";
        else icon = "";

        currentItem->setText(0, icon + newName);
    }

    saveFile();
    qDebug() << "Имя изменено на:" << newName;
}

void Objects::updateObjectName(TObject *obj, const QString &newName)
{
    if (!obj || obj->IsZombie()) return;

    if (currentFile && currentFile->IsWritable()) {
        currentFile->cd();
    }

    if (obj->InheritsFrom("TNamed")) {
        ((TNamed*)obj)->SetName(newName.toLocal8Bit().constData());
        ((TNamed*)obj)->SetTitle(newName.toLocal8Bit().constData());
    }
}

void Objects::onDuplicateClicked()
{
    if (!currentObject) {
        QMessageBox::warning(this, "Ошибка", "Объект не выбран для дублирования");
        return;
    }

    if (!currentFile || currentFile->IsZombie() || !currentFile->IsWritable()) {
        QMessageBox::warning(this, "Ошибка", "Файл недоступен для записи");
        return;
    }

    duplicateObject(currentObject);
}

void Objects::duplicateObject(TObject *obj)
{
    if (!obj || !currentFile || currentFile->IsZombie()) return;

    currentFile->cd();

    QString baseName = obj->GetName();
    QString newName = baseName + "_copy";
    int counter = 1;
    while (currentFile->Get(newName.toLocal8Bit().constData())) {
        newName = baseName + "_copy" + QString::number(counter);
        counter++;
    }

    TObject *clone = obj->Clone(newName.toLocal8Bit().constData());
    if (clone) {
        clone->Write();
        qDebug() << "Дублирован объект:" << newName;

        if (currentItem) {
            QString icon = "📄";
            if (clone->InheritsFrom("TH1") || clone->InheritsFrom("TH2") || clone->InheritsFrom("TH3")) {
                icon = "📊";
            } else if (clone->InheritsFrom("TGraph")) {
                icon = "📈";
            } else if (clone->InheritsFrom("TTree")) {
                icon = "🌲";
            } else if (clone->InheritsFrom("TCanvas")) {
                icon = "🎨";
            }

            QTreeWidgetItem *cloneItem = new QTreeWidgetItem(currentItem);
            cloneItem->setText(0, icon + " " + newName);
            cloneItem->setText(1, clone->ClassName());
            cloneItem->setData(0, Qt::UserRole, QVariant::fromValue((quintptr)clone));
            currentItem->addChild(cloneItem);
            currentItem->setExpanded(true);
        }

        saveFile();
    }
}

void Objects::onDeleteClicked()
{
    if (!currentObject && !currentItem) {
        QMessageBox::warning(this, "Ошибка", "Объект не выбран для удаления");
        return;
    }

    QString objName = currentItem ? currentItem->text(0) : "Неизвестный объект";
    QMessageBox::StandardButton reply = QMessageBox::question(
        this,
        "Подтверждение удаления",
        "Вы уверены, что хотите удалить:\n" + objName + "\n\nЭто действие нельзя отменить.",
        QMessageBox::Yes | QMessageBox::No
        );

    if (reply == QMessageBox::Yes) {
        if (currentObject) {
            deleteObject(currentObject);
        }

        if (currentItem) {
            QTreeWidgetItem *parent = currentItem->parent();
            if (parent) {
                parent->removeChild(currentItem);
                delete currentItem;
            } else {
                treeWidget->removeItemWidget(currentItem, 0);
                delete currentItem;
            }
        }

        currentItem = nullptr;
        currentObject = nullptr;
        populateEditPanel(nullptr);

        saveFile();
        qDebug() << "Объект удален";
    }
}

void Objects::deleteObject(TObject *obj)
{
    if (!obj || !currentFile || currentFile->IsZombie()) return;

    if (!currentFile->IsWritable()) return;

    currentFile->cd();
    obj->Write("", TObject::kOverwrite);

    TList *keys = currentFile->GetListOfKeys();
    if (keys) {
        currentFile->Delete(TString::Format("%s;*", obj->GetName()));
    }
}

bool Objects::saveFile()
{
    if (!currentFile || currentFile->IsZombie()) return false;

    if (currentFile->IsWritable()) {
        currentFile->Write("", TObject::kOverwrite);
        qDebug() << "Файл сохранен:" << m_filePath;
        return true;
    }
    return false;
}

void Objects::refreshTree()
{
    OpenInTree(m_namefile, m_content, m_filePath);
}

void Objects::onApplyParamsClicked()
{
    if (!currentObject) {
        QMessageBox::warning(this, "Ошибка", "Объект не выбран");
        return;
    }

    if (currentObject->InheritsFrom("TH1")) {
        TH1 *h = dynamic_cast<TH1*>(currentObject);
        if (h) {
            QString title = paramTitleEdit->text().trimmed();
            if (!title.isEmpty()) {
                h->SetTitle(title.toLocal8Bit().constData());
            }

            bool ok;
            double xmin = paramXMinEdit->text().toDouble(&ok);
            if (ok) {
                double xmax = paramXMaxEdit->text().toDouble(&ok);
                if (ok && xmax > xmin) {
                    h->GetXaxis()->SetRangeUser(xmin, xmax);
                }
            }

            double ymin = paramYMinEdit->text().toDouble(&ok);
            if (ok) {
                double ymax = paramYMaxEdit->text().toDouble(&ok);
                if (ok && ymax > ymin) {
                    h->GetYaxis()->SetRangeUser(ymin, ymax);
                }
            }

            int bins = paramBinsEdit->text().toInt(&ok);
            if (ok && bins > 0) {
                h->SetBins(bins, h->GetXaxis()->GetXmin(), h->GetXaxis()->GetXmax());
            }

            saveFile();
            qDebug() << "Параметры применены";
        }
    } else if (currentObject->InheritsFrom("TGraph")) {
        TGraph *g = dynamic_cast<TGraph*>(currentObject);
        if (g) {
            QString title = paramTitleEdit->text().trimmed();
            if (!title.isEmpty()) {
                g->SetTitle(title.toLocal8Bit().constData());
            }

            bool ok;
            double xmin = paramXMinEdit->text().toDouble(&ok);
            if (ok) {
                double xmax = paramXMaxEdit->text().toDouble(&ok);
                if (ok && xmax > xmin) {
                    g->GetXaxis()->SetLimits(xmin, xmax);
                }
            }

            double ymin = paramYMinEdit->text().toDouble(&ok);
            if (ok) {
                double ymax = paramYMaxEdit->text().toDouble(&ok);
                if (ok && ymax > ymin) {
                    g->GetYaxis()->SetLimits(ymin, ymax);
                }
            }

            saveFile();
            qDebug() << "Параметры графика применены";
        }
    } else {
        QMessageBox::information(this, "Инфо", "Параметры доступны для TH1/TGraph");
    }
}

void Objects::on_update_button_clicked() {OpenInTree(m_namefile, m_content, m_filePath);}
