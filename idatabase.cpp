#include "idatabase.h"

#include <QCoreApplication>
#include <QDateTime>
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QSqlError>
#include <QSqlQuery>
#include <QUuid>

IDatabase &IDatabase::instance()
{
    // 函数内的静态局部变量：第一次调用时构造，之后一直复用（C++11 起线程安全）
    static IDatabase db;
    return db;
}

// 依次在几个"可能放数据库"的位置找 lab4.db，找到哪个用哪个
QStringList IDatabase::candidatePaths() const
{
    const QString fileName = "lab4.db";
    QStringList paths;
    paths << QDir::currentPath() + "/" + fileName;                        // ① 当前工作目录（推荐：项目根目录）
    paths << QCoreApplication::applicationDirPath() + "/" + fileName;     // ② exe 同目录
    paths << QCoreApplication::applicationDirPath() + "/../" + fileName;  // ③ 上一级（构建目录的上级）
    paths << QCoreApplication::applicationDirPath() + "/../../" + fileName;
    return paths;
}

bool IDatabase::open()
{
    if (QSqlDatabase::contains("lab4"))
        QSqlDatabase::removeDatabase("lab4");

    m_lastError.clear();

    // 1. 先找出数据库文件到底在哪
    m_path.clear();
    const QStringList paths = candidatePaths();
    for (const QString &p : paths) {
        if (QFile::exists(p)) {
            m_path = QDir(p).absolutePath();
            break;
        }
    }

    if (m_path.isEmpty()) {
        m_path = paths.first();
        m_lastError = QStringLiteral("找不到数据库文件 lab4.db。\n已查找以下位置：\n%1\n"
                                     "请用 Navicat 按指导书第 1 步建好数据库，"
                                     "把 lab4.db 放到工程根目录，并确认 Qt Creator 的"
                                     "“运行 → 工作目录”指向工程根目录。")
                         .arg(paths.join("\n"));
        return false;
    }

    // 2. 打开 SQLite 数据库
    QSqlDatabase database = QSqlDatabase::addDatabase("QSQLITE", "lab4");
    database.setDatabaseName(m_path);
    if (!database.open()) {
        m_lastError = QStringLiteral("打开数据库失败：%1\n文件：%2")
                          .arg(database.lastError().text(), m_path);
        return false;
    }

    // 3. 再确认表是不是真的建好了（空库也能被 SQLite 打开，所以必须查表）
    QSqlQuery check(database);
    if (!check.exec("SELECT name FROM sqlite_master WHERE type='table' AND name='Patient'")
        || !check.next()) {
        m_lastError = QStringLiteral("数据库里没有 Patient 表：%1\n"
                                     "请先在 Navicat 里执行建表语句（指导书第 1 步）。")
                          .arg(m_path);
        database.close();
        return false;
    }

    qDebug() << "database opened:" << m_path;
    return true;
}

void IDatabase::close()
{
    if (QSqlDatabase::contains("lab4")) {
        {
            QSqlDatabase database = QSqlDatabase::database("lab4");
            if (database.isOpen())
                database.close();
        }
        QSqlDatabase::removeDatabase("lab4");
    }
}

bool IDatabase::isOpen() const
{
    return QSqlDatabase::contains("lab4") && QSqlDatabase::database("lab4").isOpen();
}

QSqlDatabase IDatabase::db() const
{
    return QSqlDatabase::database("lab4");
}

bool IDatabase::login(const QString &userName, const QString &password,
                      QString &fullName, QString &userId)
{
    QSqlQuery query(db());
    // 用占位符绑定参数，避免 SQL 注入（也别自己拼字符串）
    query.prepare("SELECT ID, FULLNAME FROM User WHERE USERNAME = :name AND PASSWORD = :pwd");
    query.bindValue(":name", userName);
    query.bindValue(":pwd", password);

    if (!query.exec()) {
        m_lastError = query.lastError().text();
        return false;
    }
    if (!query.next()) {
        m_lastError = QStringLiteral("用户名或密码错误");
        return false;
    }

    userId = query.value(0).toString();
    fullName = query.value(1).toString();
    return true;
}

bool IDatabase::logHistory(const QString &userId, const QString &event)
{
    QSqlQuery query(db());
    query.prepare("INSERT INTO History(ID, USER_ID, EVENT, TIMESTAMP) "
                  "VALUES(:id, :uid, :event, :time)");
    query.bindValue(":id", QUuid::createUuid().toString(QUuid::WithoutBraces));
    query.bindValue(":uid", userId);
    query.bindValue(":event", event);
    query.bindValue(":time", QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));
    if (!query.exec()) {
        m_lastError = query.lastError().text();
        return false;
    }
    return true;
}

bool IDatabase::exec(const QString &sql, const QVariantList &params)
{
    QSqlQuery query(db());
    if (!query.prepare(sql)) {
        m_lastError = query.lastError().text();
        return false;
    }
    for (int i = 0; i < params.size(); ++i)
        query.bindValue(i, params.at(i));

    if (!query.exec()) {
        m_lastError = query.lastError().text();
        return false;
    }
    return true;
}
