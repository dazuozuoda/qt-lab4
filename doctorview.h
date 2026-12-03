#ifndef DOCTORVIEW_H
#define DOCTORVIEW_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class DoctorView; }
QT_END_NAMESPACE

class QSqlTableModel;

/**
 * 医生管理页（选做）：Doctor 表的增 / 删 / 改。
 */
class DoctorView : public QWidget
{
    Q_OBJECT

public:
    explicit DoctorView(QWidget *parent = nullptr);
    ~DoctorView();

private slots:
    void addRecord();
    void deleteRecord();
    void saveChanges();

private:
    void createToolBar();
    void initModel();

    Ui::DoctorView *ui;
    QSqlTableModel *m_model = nullptr;
};

#endif // DOCTORVIEW_H
