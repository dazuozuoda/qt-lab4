#include "patienteditview.h"
#include "ui_patienteditview.h"

#include <QDate>
#include <QDateTime>
#include <QMessageBox>
#include <QUuid>

PatientEditView::PatientEditView(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::PatientEditView)
{
    ui->setupUi(this);
    setFixedSize(sizeHint().width(), sizeHint().height());
}

PatientEditView::~PatientEditView()
{
    delete ui;
}

void PatientEditView::setPatient(const QSqlRecord &record, bool addMode)
{
    m_record = record;          // 保存一份字段结构，保存时再往里写值
    m_addMode = addMode;

    ui->edtID->setReadOnly(true);          // ID 由程序生成，不允许手改
    if (addMode) {
        ui->edtID->setText("（保存后自动生成）");
        ui->edtName->clear();
        ui->edtIDCard->clear();
        ui->edtMobile->clear();
        ui->cmbSex->setCurrentIndex(0);
        ui->dateDOB->setDate(QDate(2000, 1, 1));
        ui->spHeight->setValue(170);
        ui->spWeight->setValue(60);
        setWindowTitle("添加患者信息");
        ui->edtName->setFocus();
    } else {
        setWindowTitle("修改患者信息");
        fillWidgets();
    }
}

void PatientEditView::fillWidgets()
{
    ui->edtID->setText(m_record.value("ID").toString());
    ui->edtName->setText(m_record.value("NAME").toString());
    ui->edtIDCard->setText(m_record.value("ID_CARD").toString());
    ui->edtMobile->setText(m_record.value("MOBILEPHONE").toString());

    const QString sex = m_record.value("SEX").toString();
    const int sexIndex = ui->cmbSex->findText(sex);
    ui->cmbSex->setCurrentIndex(sexIndex >= 0 ? sexIndex : 0);

    const QDate dob = QDate::fromString(m_record.value("DOB").toString(), "yyyy-MM-dd");
    ui->dateDOB->setDate(dob.isValid() ? dob : QDate(2000, 1, 1));

    ui->spHeight->setValue(m_record.value("HEIGHT").toDouble());
    ui->spWeight->setValue(m_record.value("WEIGHT").toDouble());
}

void PatientEditView::on_btSave_clicked()
{
    // 1. 必要字段校验：姓名和身份证不能空
    const QString name = ui->edtName->text().trimmed();
    const QString idCard = ui->edtIDCard->text().trimmed();
    if (name.isEmpty()) {
        QMessageBox::warning(this, "保存", "姓名不能为空。");
        ui->edtName->setFocus();
        return;
    }
    if (idCard.isEmpty()) {
        QMessageBox::warning(this, "保存", "身份证号不能为空。");
        ui->edtIDCard->setFocus();
        return;
    }

    const QString mobile = ui->edtMobile->text().trimmed();
    if (!mobile.isEmpty() && mobile.length() != 11) {
        QMessageBox::warning(this, "保存", "手机号应为 11 位数字（可以不填）。");
        ui->edtMobile->setFocus();
        return;
    }

    // 2. 新增时生成主键和创建时间
    if (m_addMode) {
        m_record.setValue("ID", QUuid::createUuid().toString(QUuid::WithoutBraces));
        m_record.setValue("CREATEDTIMESTAMP",
                          QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));
    }

    // 3. 把界面上的值写回记录
    const QDate dob = ui->dateDOB->date();
    const QDate today = QDate::currentDate();
    int age = today.year() - dob.year();
    if (today < dob.addYears(age))
        --age;                                        // 生日还没到，年龄减一

    m_record.setValue("NAME", name);
    m_record.setValue("ID_CARD", idCard);
    m_record.setValue("SEX", ui->cmbSex->currentText());
    m_record.setValue("DOB", dob.toString("yyyy-MM-dd"));
    m_record.setValue("HEIGHT", ui->spHeight->value());
    m_record.setValue("WEIGHT", ui->spWeight->value());
    m_record.setValue("MOBILEPHONE", mobile);
    m_record.setValue("AGE", age);

    accept();
}

void PatientEditView::on_btCancel_clicked()
{
    reject();
}
