#include "welcomeview.h"
#include "ui_welcomeview.h"

WelcomeView::WelcomeView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::WelcomeView)
{
    ui->setupUi(this);
}

WelcomeView::~WelcomeView()
{
    delete ui;
}

void WelcomeView::setUserInfo(const QString &fullName)
{
    ui->labelHello->setText(QStringLiteral("欢迎你，%1！请选择要管理的模块").arg(fullName));
}

void WelcomeView::on_btPatient_clicked()
{
    emit goPatient();
}

void WelcomeView::on_btDoctor_clicked()
{
    emit goDoctor();
}

void WelcomeView::on_btDepartment_clicked()
{
    emit goDepartment();
}
