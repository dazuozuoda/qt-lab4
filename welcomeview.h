#ifndef WELCOMEVIEW_H
#define WELCOMEVIEW_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class WelcomeView; }
QT_END_NAMESPACE

/**
 * 欢迎页：三个大按钮，分别进入患者 / 医生 / 科室管理。
 * 自己不切换页面，只发信号，由 MasterView 统一负责跳转。
 */
class WelcomeView : public QWidget
{
    Q_OBJECT

public:
    explicit WelcomeView(QWidget *parent = nullptr);
    ~WelcomeView();

    void setUserInfo(const QString &fullName);

signals:
    void goPatient();
    void goDoctor();
    void goDepartment();

private slots:
    void on_btPatient_clicked();
    void on_btDoctor_clicked();
    void on_btDepartment_clicked();

private:
    Ui::WelcomeView *ui;
};

#endif // WELCOMEVIEW_H
