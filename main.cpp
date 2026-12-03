#include "masterview.h"

#include <QApplication>
#include <QMessageBox>
#include <QStyleHints>

#include "idatabase.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // 强制浅色主题，避免 Windows 深色模式让界面变黑（老师截图是白底）
    QGuiApplication::styleHints()->setColorScheme(Qt::ColorScheme::Light);

    // ★ 打开数据库：打不开就明确提示，别等到点登录才报 "Driver not loaded"
    if (!IDatabase::instance().open()) {
        QMessageBox::critical(nullptr, "数据库连接失败",
                              IDatabase::instance().lastError());
        return 1;
    }

    MasterView w;
    w.show();
    return a.exec();
}
