#ifndef PATIENTVIEW_H
#define PATIENTVIEW_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class PatientView; }
QT_END_NAMESPACE

class QLineEdit;
class QSqlTableModel;
class QWComboBoxDelegate;

/**
 * 患者管理页：
 *   - 顶部工具栏（代码创建）：搜索框 + 查找 / 添加 / 删除 / 修改 / 刷新
 *   - 中间 QTableView，数据来自 QSqlTableModel（直接映射 Patient 表）
 *   - "性别"列挂自定义代理 QWComboBoxDelegate
 */
class PatientView : public QWidget
{
    Q_OBJECT

public:
    explicit PatientView(QWidget *parent = nullptr);
    ~PatientView();

private slots:
    void doSearch();
    void addPatient();
    void deletePatient();
    void editPatient();
    void refreshList();

private:
    void createToolBar();          // 代码化添加控件
    void initModel();
    void setHeaderTitles();
    int  currentModelRow() const;  // 当前选中行，-1 = 没选

    Ui::PatientView *ui;
    QSqlTableModel *m_model = nullptr;
    QWComboBoxDelegate *m_sexDelegate = nullptr;
    QLineEdit *m_edtSearch = nullptr;
};

#endif // PATIENTVIEW_H
