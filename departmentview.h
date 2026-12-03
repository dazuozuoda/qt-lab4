#ifndef DEPARTMENTVIEW_H
#define DEPARTMENTVIEW_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class DepartmentView; }
QT_END_NAMESPACE

class QSqlTableModel;

/**
 * 科室管理页（选做）：Department 表的增 / 删 / 改，全部走 QSqlTableModel。
 */
class DepartmentView : public QWidget
{
    Q_OBJECT

public:
    explicit DepartmentView(QWidget *parent = nullptr);
    ~DepartmentView();

private slots:
    void addRecord();
    void deleteRecord();
    void saveChanges();

private:
    void createToolBar();
    void initModel();

    Ui::DepartmentView *ui;
    QSqlTableModel *m_model = nullptr;
};

#endif // DEPARTMENTVIEW_H
