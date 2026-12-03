#include "patientview.h"
#include "ui_patientview.h"

#include <QHeaderView>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSqlError>
#include <QSqlRecord>
#include <QSqlTableModel>
#include <QToolBar>

#include "idatabase.h"
#include "patienteditview.h"
#include "qwcomboboxdelegate.h"

PatientView::PatientView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::PatientView)
{
    ui->setupUi(this);
    createToolBar();
    initModel();
}

PatientView::~PatientView()
{
    delete ui;
}

// ---------------- 工具栏：所有控件都用代码创建 ----------------
void PatientView::createToolBar()
{
    QToolBar *toolBar = new QToolBar(this);
    toolBar->setObjectName("toolBar");
    toolBar->setMovable(false);

    m_edtSearch = new QLineEdit(toolBar);
    m_edtSearch->setObjectName("edtSearch");
    m_edtSearch->setPlaceholderText("姓名 / 身份证 / 手机号");
    m_edtSearch->setMinimumWidth(150);
    m_edtSearch->setClearButtonEnabled(true);
    toolBar->addWidget(m_edtSearch);

    QPushButton *btSearch = new QPushButton("查找", toolBar);
    btSearch->setObjectName("btSearch");
    toolBar->addWidget(btSearch);
    toolBar->addSeparator();

    QPushButton *btAdd = new QPushButton("添加", toolBar);
    btAdd->setObjectName("btAdd");
    toolBar->addWidget(btAdd);

    QPushButton *btDelete = new QPushButton("删除", toolBar);
    btDelete->setObjectName("btDelete");
    toolBar->addWidget(btDelete);

    QPushButton *btEdit = new QPushButton("修改", toolBar);
    btEdit->setObjectName("btEdit");
    toolBar->addWidget(btEdit);

    QPushButton *btRefresh = new QPushButton("显示全部", toolBar);
    btRefresh->setObjectName("btRefresh");
    toolBar->addWidget(btRefresh);

    // 弹簧把按钮推到左边、留白在右边
    QWidget *spacer = new QWidget(toolBar);
    spacer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    toolBar->addWidget(spacer);

    ui->verticalLayout->insertWidget(0, toolBar);

    // 代码创建的控件没有"自动连接"，必须自己 connect
    connect(btSearch, &QPushButton::clicked, this, &PatientView::doSearch);
    connect(btAdd, &QPushButton::clicked, this, &PatientView::addPatient);
    connect(btDelete, &QPushButton::clicked, this, &PatientView::deletePatient);
    connect(btEdit, &QPushButton::clicked, this, &PatientView::editPatient);
    connect(btRefresh, &QPushButton::clicked, this, &PatientView::refreshList);
    connect(m_edtSearch, &QLineEdit::returnPressed, this, &PatientView::doSearch);
}

// ---------------- 模型：一张表 -> 一个 QSqlTableModel ----------------
void PatientView::initModel()
{
    m_model = new QSqlTableModel(this, IDatabase::instance().db());
    m_model->setTable("Patient");
    m_model->setEditStrategy(QSqlTableModel::OnFieldChange);   // 单元格改完立刻写库
    m_model->setSort(m_model->fieldIndex("CREATEDTIMESTAMP"), Qt::DescendingOrder);

    setHeaderTitles();

    ui->tabView->setModel(m_model);
    ui->tabView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tabView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tabView->setAlternatingRowColors(true);
    ui->tabView->setEditTriggers(QAbstractItemView::DoubleClicked
                                 | QAbstractItemView::EditKeyPressed);
    ui->tabView->verticalHeader()->setVisible(false);
    ui->tabView->horizontalHeader()->setStretchLastSection(true);

    // 自定义代理：双击"性别"格子，变成下拉框
    m_sexDelegate = new QWComboBoxDelegate(this);
    m_sexDelegate->setItems(QStringList() << "男" << "女");
    ui->tabView->setItemDelegateForColumn(m_model->fieldIndex("SEX"), m_sexDelegate);

    m_model->select();
    ui->tabView->resizeColumnsToContents();
}

void PatientView::setHeaderTitles()
{
    m_model->setHeaderData(m_model->fieldIndex("ID"), Qt::Horizontal, "ID");
    m_model->setHeaderData(m_model->fieldIndex("NAME"), Qt::Horizontal, "姓名");
    m_model->setHeaderData(m_model->fieldIndex("ID_CARD"), Qt::Horizontal, "身份证");
    m_model->setHeaderData(m_model->fieldIndex("SEX"), Qt::Horizontal, "性别");
    m_model->setHeaderData(m_model->fieldIndex("DOB"), Qt::Horizontal, "出生日期");
    m_model->setHeaderData(m_model->fieldIndex("AGE"), Qt::Horizontal, "年龄");
    m_model->setHeaderData(m_model->fieldIndex("HEIGHT"), Qt::Horizontal, "身高(cm)");
    m_model->setHeaderData(m_model->fieldIndex("WEIGHT"), Qt::Horizontal, "体重(kg)");
    m_model->setHeaderData(m_model->fieldIndex("MOBILEPHONE"), Qt::Horizontal, "手机号");
    m_model->setHeaderData(m_model->fieldIndex("CREATEDTIMESTAMP"), Qt::Horizontal, "创建时间");
}

int PatientView::currentModelRow() const
{
    const QModelIndex index = ui->tabView->currentIndex();
    return index.isValid() ? index.row() : -1;
}

// ---------------- 查找：给模型设置过滤条件 ----------------
void PatientView::doSearch()
{
    QString keyword = m_edtSearch->text().trimmed();
    if (keyword.isEmpty()) {
        m_model->setFilter(QString());          // 空关键字 = 显示全部
    } else {
        keyword.replace("'", "''");             // 单引号转义，防止拼 SQL 出错
        const QString filter =
            QString("NAME LIKE '%%1%' OR ID_CARD LIKE '%%1%' OR MOBILEPHONE LIKE '%%1%'")
                .arg(keyword);
        m_model->setFilter(filter);
    }

    m_model->select();
    ui->tabView->resizeColumnsToContents();

    if (m_model->rowCount() == 0 && !keyword.isEmpty())
        QMessageBox::information(this, "查找", QString("没有找到与“%1”匹配的患者。").arg(keyword));
}

// ---------------- 添加 ----------------
void PatientView::addPatient()
{
    PatientEditView dialog(this);
    dialog.setPatient(m_model->record(), true);     // true：新增模式
    if (dialog.exec() != QDialog::Accepted)
        return;

    if (!m_model->insertRecord(-1, dialog.patient())) {
        QMessageBox::warning(this, "添加", "添加失败：" + m_model->lastError().text());
        return;
    }
    if (!m_model->submitAll()) {
        QMessageBox::warning(this, "添加", "写库失败：" + m_model->lastError().text());
        m_model->revertAll();
        return;
    }
    m_model->select();
    ui->tabView->resizeColumnsToContents();
}

// ---------------- 删除 ----------------
void PatientView::deletePatient()
{
    const int row = currentModelRow();
    if (row < 0) {
        QMessageBox::information(this, "删除", "请先在表格里选中要删除的一行。");
        return;
    }

    const QSqlRecord record = m_model->record(row);
    const QString name = record.value("NAME").toString();
    const QString idCard = record.value("ID_CARD").toString();

    const QMessageBox::StandardButton answer = QMessageBox::question(
        this, "删除",
        QString("确定要删除患者“%1”（身份证：%2）吗？\n该操作不可撤销。").arg(name, idCard),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (answer != QMessageBox::Yes)
        return;

    if (!m_model->removeRow(row)) {
        QMessageBox::warning(this, "删除", "删除失败：" + m_model->lastError().text());
        return;
    }
    if (!m_model->submitAll()) {
        QMessageBox::warning(this, "删除", "写库失败：" + m_model->lastError().text());
        return;
    }
    m_model->select();
}

// ---------------- 修改 ----------------
void PatientView::editPatient()
{
    const int row = currentModelRow();
    if (row < 0) {
        QMessageBox::information(this, "修改", "请先在表格里选中要修改的一行。");
        return;
    }

    PatientEditView dialog(this);
    dialog.setPatient(m_model->record(row), false);   // false：修改模式
    if (dialog.exec() != QDialog::Accepted)
        return;

    if (!m_model->setRecord(row, dialog.patient())) {
        QMessageBox::warning(this, "修改", "修改失败：" + m_model->lastError().text());
        return;
    }
    if (!m_model->submitAll()) {
        QMessageBox::warning(this, "修改", "写库失败：" + m_model->lastError().text());
        return;
    }
    m_model->select();
    ui->tabView->resizeColumnsToContents();
}

// ---------------- 显示全部（清空查找条件） ----------------
void PatientView::refreshList()
{
    m_edtSearch->clear();
    m_model->setFilter(QString());
    m_model->select();
    ui->tabView->resizeColumnsToContents();
}
