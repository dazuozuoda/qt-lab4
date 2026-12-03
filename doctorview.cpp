#include "doctorview.h"
#include "ui_doctorview.h"

#include <QHeaderView>
#include <QMessageBox>
#include <QPushButton>
#include <QSqlError>
#include <QSqlTableModel>
#include <QToolBar>
#include <QUuid>

#include "idatabase.h"

DoctorView::DoctorView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::DoctorView)
{
    ui->setupUi(this);
    createToolBar();
    initModel();
}

DoctorView::~DoctorView()
{
    delete ui;
}

void DoctorView::createToolBar()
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

    connect(btAdd, &QPushButton::clicked, this, &DoctorView::addRecord);
    connect(btDelete, &QPushButton::clicked, this, &DoctorView::deleteRecord);
    connect(btSave, &QPushButton::clicked, this, &DoctorView::saveChanges);
}

void DoctorView::initModel()
{
    m_model = new QSqlTableModel(this, IDatabase::instance().db());
    m_model->setTable("Doctor");
    m_model->setEditStrategy(QSqlTableModel::OnManualSubmit);
    m_model->setHeaderData(0, Qt::Horizontal, "ID");
    m_model->setHeaderData(1, Qt::Horizontal, "工号");
    m_model->setHeaderData(2, Qt::Horizontal, "姓名");
    m_model->setHeaderData(3, Qt::Horizontal, "科室ID");

    ui->tabView->setModel(m_model);
    ui->tabView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tabView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tabView->setAlternatingRowColors(true);
    ui->tabView->verticalHeader()->setVisible(false);
    ui->tabView->horizontalHeader()->setStretchLastSection(true);

    m_model->select();
    ui->tabView->resizeColumnsToContents();
}

void DoctorView::addRecord()
{
    const int row = m_model->rowCount();
    m_model->insertRow(row);
    m_model->setData(m_model->index(row, m_model->fieldIndex("ID")),
                     QUuid::createUuid().toString(QUuid::WithoutBraces));
    ui->tabView->selectRow(row);
    ui->tabView->edit(m_model->index(row, m_model->fieldIndex("EMPLOYEENO")));
}

void DoctorView::deleteRecord()
{
    const QModelIndex index = ui->tabView->currentIndex();
    if (!index.isValid()) {
        QMessageBox::information(this, "删除", "请先选中一行。");
        return;
    }
    if (QMessageBox::question(this, "删除", "确定删除该医生吗？") != QMessageBox::Yes)
        return;

    m_model->removeRow(index.row());
    saveChanges();
}

void DoctorView::saveChanges()
{
    if (!m_model->submitAll()) {
        QMessageBox::warning(this, "保存", "保存失败：" + m_model->lastError().text());
        m_model->revertAll();
        return;
    }
    m_model->select();
    ui->tabView->resizeColumnsToContents();
}
