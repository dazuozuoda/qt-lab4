#include "departmentview.h"
#include "ui_departmentview.h"

#include <QHeaderView>
#include <QMessageBox>
#include <QPushButton>
#include <QSqlError>
#include <QSqlTableModel>
#include <QToolBar>
#include <QUuid>

#include "idatabase.h"

DepartmentView::DepartmentView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::DepartmentView)
{
    ui->setupUi(this);
    createToolBar();
    initModel();
}

DepartmentView::~DepartmentView()
{
    delete ui;
}

void DepartmentView::createToolBar()
{
    QToolBar *toolBar = new QToolBar(this);
    toolBar->setMovable(false);

    QPushButton *btAdd = new QPushButton("添加", toolBar);
    QPushButton *btDelete = new QPushButton("删除", toolBar);
    QPushButton *btSave = new QPushButton("保存", toolBar);
    toolBar->addWidget(btAdd);
    toolBar->addWidget(btDelete);
    toolBar->addWidget(btSave);

    ui->verticalLayout->insertWidget(0, toolBar);

    connect(btAdd, &QPushButton::clicked, this, &DepartmentView::addRecord);
    connect(btDelete, &QPushButton::clicked, this, &DepartmentView::deleteRecord);
    connect(btSave, &QPushButton::clicked, this, &DepartmentView::saveChanges);
}

void DepartmentView::initModel()
{
    m_model = new QSqlTableModel(this, IDatabase::instance().db());
    m_model->setTable("Department");
    m_model->setEditStrategy(QSqlTableModel::OnManualSubmit);   // 点"保存"才写库
    m_model->setHeaderData(0, Qt::Horizontal, "ID");
    m_model->setHeaderData(1, Qt::Horizontal, "科室名称");
    m_model->setHeaderData(2, Qt::Horizontal, "所属医院");

    ui->tabView->setModel(m_model);
    ui->tabView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tabView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tabView->setAlternatingRowColors(true);
    ui->tabView->verticalHeader()->setVisible(false);
    ui->tabView->horizontalHeader()->setStretchLastSection(true);

    m_model->select();
    ui->tabView->resizeColumnsToContents();
}

void DepartmentView::addRecord()
{
    const int row = m_model->rowCount();
    m_model->insertRow(row);
    // 主键自己填一个 UUID，否则保存时主键为空会失败
    m_model->setData(m_model->index(row, m_model->fieldIndex("ID")),
                     QUuid::createUuid().toString(QUuid::WithoutBraces));
    ui->tabView->selectRow(row);
    ui->tabView->edit(m_model->index(row, m_model->fieldIndex("NAME")));
}

void DepartmentView::deleteRecord()
{
    const QModelIndex index = ui->tabView->currentIndex();
    if (!index.isValid()) {
        QMessageBox::information(this, "删除", "请先选中一行。");
        return;
    }
    if (QMessageBox::question(this, "删除", "确定删除该科室吗？") != QMessageBox::Yes)
        return;

    m_model->removeRow(index.row());
    saveChanges();
}

void DepartmentView::saveChanges()
{
    if (!m_model->submitAll()) {
        QMessageBox::warning(this, "保存", "保存失败：" + m_model->lastError().text());
        m_model->revertAll();
        return;
    }
    m_model->select();
    ui->tabView->resizeColumnsToContents();
}
