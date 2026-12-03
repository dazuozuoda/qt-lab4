#ifndef IDATABASE_H
#define IDATABASE_H

#include <QSqlDatabase>
#include <QString>
#include <QStringList>
#include <QVariantList>

/**
 * 数据库访问的单例类（Singleton）。
 *
 * 整个程序只用一个 QSqlDatabase 连接，所有界面都通过 IDatabase::instance()
 * 拿到同一个对象，避免到处 new QSqlDatabase、到处 open 的混乱。
 */
class IDatabase
{
public:
    static IDatabase &instance();          // 全局唯一入口

    bool open();                           // 打开数据库（找 lab4.db）
    void close();
    bool isOpen() const;
    QSqlDatabase db() const;               // 拿到连接，交给 QSqlTableModel 用

    QString databasePath() const { return m_path; }
    QString lastError() const { return m_lastError; }

    // 登录：成功时带出 fullName / userId
    bool login(const QString &userName, const QString &password,
               QString &fullName, QString &userId);

    // 写一条操作记录到 History 表
    bool logHistory(const QString &userId, const QString &event);

    // 通用 SQL 执行（增、删、改都走这里，方便统一报错）
    bool exec(const QString &sql, const QVariantList &params = QVariantList());

private:
    IDatabase() = default;
    ~IDatabase() = default;
    IDatabase(const IDatabase &) = delete;             // 禁止拷贝，保证唯一
    IDatabase &operator=(const IDatabase &) = delete;

    QStringList candidatePaths() const;

    QString m_path;
    QString m_lastError;
};

#endif // IDATABASE_H
