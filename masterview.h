#ifndef MASTERVIEW_H
#define MASTERVIEW_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class MasterView; }
QT_END_NAMESPACE

class QEvent;
class WelcomeView;

/**
 * 主窗口（外层窗口）：
 *   - 上面一条自绘标题栏（后退 / 标题 / 学号姓名 / 注销）
 *   - 下面一个 QStackedWidget，各个页面（登录、欢迎、患者…）都往里面塞
 * 页面之间的跳转都靠 pushWidgetToStackView() / popWidgetFromStackView()。
 */
class MasterView : public QWidget
{
    Q_OBJECT

public:
    explicit MasterView(QWidget *parent = nullptr);
    ~MasterView();

    void pushWidgetToStackView(QWidget *page);   // 压入一页并显示
    void popWidgetFromStackView();               // 弹出当前页（返回到上一页）
    int  stackDepth() const;

    void setTitle(const QString &title);

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;   // 标题栏拖动窗口

private slots:
    void goLoginView();
    void goWelcomeView();
    void goPatientView();
    void goDoctorView();
    void goDepartmentView();

    void onLoginSuccess(const QString &fullName, const QString &userId);

    void on_btBack_clicked();
    void on_btQuit_clicked();

private:
    void clearStackView();

    Ui::MasterView *ui;
    QString m_fullName;        // 登录成功的用户名（显示在欢迎页）
    QString m_userId;
    WelcomeView *m_welcomeView = nullptr;
};

#endif // MASTERVIEW_H
