#include "loginview.h"
#include "ui_loginview.h"

#include <QMessageBox>

#include "idatabase.h"

LoginView::LoginView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::LoginView)
{
    ui->setupUi(this);
    ui->edtUserName->setFocus();
}

LoginView::~LoginView()
{
    delete ui;
}

void LoginView::on_btSignIn_clicked()
{
    const QString userName = ui->edtUserName->text().trimmed();
    const QString password = ui->edtPassword->text();

    // 1. 先做非空校验（空用户名去查库没有意义）
    if (userName.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "登录", "用户名和密码都不能为空。");
        return;
    }

    // 2. 查库校验
    QString fullName;
    QString userId;
    if (!IDatabase::instance().login(userName, password, fullName, userId)) {
        QMessageBox::warning(this, "登录失败", IDatabase::instance().lastError());
        ui->edtPassword->clear();
        ui->edtPassword->setFocus();
        return;
    }

    // 3. 写一条登录记录（History 表）
    IDatabase::instance().logHistory(userId, QStringLiteral("登录系统"));

    // 4. 通知主窗口：登录成功，切换到欢迎页
    emit loginSuccess(fullName, userId);
}

void LoginView::on_btSignUp_clicked()
{
    QMessageBox::information(this, "注册",
                             "本实验不开放自助注册。\n"
                             "请在 Navicat 的 User 表里新增一条记录，\n"
                             "或在登录页直接用 admin / 123456 登录。");
}
