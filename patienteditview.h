#ifndef PATIENTEDITVIEW_H
#define PATIENTEDITVIEW_H

#include <QDialog>
#include <QSqlRecord>

QT_BEGIN_NAMESPACE
namespace Ui { class PatientEditView; }
QT_END_NAMESPACE

/**
 * 患者信息编辑对话框（"添加"和"修改"共用）：
 *   - 添加：打开时 ID 为空，保存时自动生成 UUID 和创建时间
 *   - 修改：打开时把已有记录填进控件，ID 只读
 */
class PatientEditView : public QDialog
{
    Q_OBJECT

public:
    explicit PatientEditView(QWidget *parent = nullptr);
    ~PatientEditView();

    // record 是模型的空记录（带全部字段名）；addMode=true 表示新增
    void setPatient(const QSqlRecord &record, bool addMode);
    QSqlRecord patient() const { return m_record; }

private slots:
    void on_btSave_clicked();
    void on_btCancel_clicked();

private:
    void fillWidgets();

    Ui::PatientEditView *ui;
    QSqlRecord m_record;
    bool m_addMode = true;
};

#endif // PATIENTEDITVIEW_H
