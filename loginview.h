#ifndef LOGINVIEW_H
#define LOGINVIEW_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class LoginView; }
QT_END_NAMESPACE

/**
 * 登录页：校验用户名 / 密码，成功后发出 loginSuccess 信号。
 * 登录失败的提示、写 History 记录都在这里做。
 */
class LoginView : public QWidget
{
    Q_OBJECT

public:
    explicit LoginView(QWidget *parent = nullptr);
    ~LoginView();

signals:
    void loginSuccess(const QString &fullName, const QString &userId);

private slots:
    void on_btSignIn_clicked();
    void on_btSignUp_clicked();

private:
    Ui::LoginView *ui;
};

#endif // LOGINVIEW_H
