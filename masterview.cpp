#include "masterview.h"
#include "ui_masterview.h"

#include <QEvent>
#include <QMouseEvent>
#include <QWindow>

#include "departmentview.h"
#include "doctorview.h"
#include "loginview.h"
#include "patientview.h"
#include "welcomeview.h"

MasterView::MasterView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MasterView)
{
    ui->setupUi(this);

    // 无边框窗口（和指导书效果图一致：没有系统标题栏，自己画一条）
    setWindowFlags(Qt::FramelessWindowHint | Qt::Window);
    setFixedSize(600, 400);

    ui->titleBar->setStyleSheet("background-color: #e9eef5;");
    ui->labelTitle->setStyleSheet("font-weight: bold; font-size: 12pt;");
    ui->btBack->setVisible(false);

    // 标题栏没有系统标题栏，按住它也能拖动窗口
    ui->titleBar->installEventFilter(this);

    goLoginView();          // 程序一启动就显示登录页
}

MasterView::~MasterView()
{
    delete ui;
}

// 标题栏拖动：Qt 6 的 startSystemMove() 交给系统处理，不用自己算坐标
bool MasterView::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == ui->titleBar && event->type() == QEvent::MouseButtonPress) {
        QMouseEvent *mouseEvent = static_cast<QMouseEvent *>(event);
        if (mouseEvent->button() == Qt::LeftButton && windowHandle()) {
            windowHandle()->startSystemMove();
            return true;
        }
    }
    return QWidget::eventFilter(watched, event);
}

void MasterView::pushWidgetToStackView(QWidget *page)
{
    ui->stackedWidget->addWidget(page);
    ui->stackedWidget->setCurrentWidget(page);
    ui->btBack->setVisible(ui->stackedWidget->count() > 1);
}

void MasterView::popWidgetFromStackView()
{
    if (ui->stackedWidget->count() <= 1)
        return;                                  // 只剩登录页，不能再退

    QWidget *page = ui->stackedWidget->currentWidget();
    ui->stackedWidget->removeWidget(page);
    if (page == m_welcomeView)                  // 欢迎页被弹掉了，指针要清空
        m_welcomeView = nullptr;                // 否则下次登录时 goWelcomeView() 以为它还在
    page->deleteLater();
    ui->btBack->setVisible(ui->stackedWidget->count() > 1);

    if (ui->stackedWidget->count() == 1)
        setTitle("登录");
}

int MasterView::stackDepth() const
{
    return ui->stackedWidget->count();
}

void MasterView::setTitle(const QString &title)
{
    ui->labelTitle->setText(title);
}

void MasterView::clearStackView()
{
    while (ui->stackedWidget->count() > 0) {
        QWidget *page = ui->stackedWidget->widget(0);
        ui->stackedWidget->removeWidget(page);
        delete page;
    }
    m_welcomeView = nullptr;
}

void MasterView::goLoginView()
{
    clearStackView();

    LoginView *loginView = new LoginView(this);
    connect(loginView, &LoginView::loginSuccess, this, &MasterView::onLoginSuccess);
    pushWidgetToStackView(loginView);

    setTitle("登录");
    ui->btBack->setVisible(false);
}

void MasterView::onLoginSuccess(const QString &fullName, const QString &userId)
{
    m_fullName = fullName;
    m_userId = userId;
    goWelcomeView();
}

void MasterView::goWelcomeView()
{
    if (m_welcomeView != nullptr)                // 已经建过就别重复建
        return;

    m_welcomeView = new WelcomeView(this);
    m_welcomeView->setUserInfo(m_fullName);
    connect(m_welcomeView, &WelcomeView::goPatient, this, &MasterView::goPatientView);
    connect(m_welcomeView, &WelcomeView::goDoctor, this, &MasterView::goDoctorView);
    connect(m_welcomeView, &WelcomeView::goDepartment, this, &MasterView::goDepartmentView);

    pushWidgetToStackView(m_welcomeView);
    setTitle("欢迎");
}

void MasterView::goPatientView()
{
    PatientView *view = new PatientView(this);
    pushWidgetToStackView(view);
    setTitle("患者管理");
}

void MasterView::goDoctorView()
{
    DoctorView *view = new DoctorView(this);
    pushWidgetToStackView(view);
    setTitle("医生管理");
}

void MasterView::goDepartmentView()
{
    DepartmentView *view = new DepartmentView(this);
    pushWidgetToStackView(view);
    setTitle("科室管理");
}

void MasterView::on_btBack_clicked()
{
    popWidgetFromStackView();
}

void MasterView::on_btQuit_clicked()
{
    // 在登录页点"注销"= 退出程序；在其它页面点"注销"= 回到登录页
    if (stackDepth() <= 1)
        close();
    else
        goLoginView();
}
