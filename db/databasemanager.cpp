#include "databasemanager.h"
#include <QSqlError>
#include <QCryptographicHash>
#include <QVariant>
#include <QFileInfo>
#include <QDebug>

DatabaseManager &DatabaseManager::instance()
{
    static DatabaseManager s_instance;   // Майєрсів одинак (потокобезпечний з C++11)
    return s_instance;
}

DatabaseManager::DatabaseManager(QObject *parent)
    : QObject(parent)
{
}

DatabaseManager::~DatabaseManager()
{
    if (m_db.isOpen())
        m_db.close();
}

bool DatabaseManager::openDatabase(const QString &path)
{
    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName(path);
    if (!m_db.open()) {
        m_lastError = m_db.lastError().text();
        return false;
    }
    // Вмикаємо підтримку зовнішніх ключів
    QSqlQuery pragma(m_db);
    pragma.exec("PRAGMA foreign_keys = ON;");
    return true;
}

bool DatabaseManager::exec(QSqlQuery &q)
{
    if (!q.exec()) {
        m_lastError = q.lastError().text();
        qWarning() << "SQL error:" << m_lastError << "\nQuery:" << q.lastQuery();
        return false;
    }
    return true;
}

bool DatabaseManager::initSchema()
{
    QSqlQuery q(m_db);

    if (!q.exec("CREATE TABLE IF NOT EXISTS users ("
                "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                "username TEXT UNIQUE NOT NULL, "
                "password_hash TEXT NOT NULL, "
                "role TEXT NOT NULL, "
                "full_name TEXT)")) {
        m_lastError = q.lastError().text();
        return false;
    }

    if (!q.exec("CREATE TABLE IF NOT EXISTS clients ("
                "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                "full_name TEXT NOT NULL, "
                "phone TEXT, email TEXT, passport TEXT, "
                "address TEXT, birth_date TEXT)")) {
        m_lastError = q.lastError().text();
        return false;
    }

    if (!q.exec("CREATE TABLE IF NOT EXISTS policies ("
                "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                "policy_number TEXT NOT NULL, "
                "client_id INTEGER, "
                "type TEXT NOT NULL, "
                "start_date TEXT, end_date TEXT, "
                "insured_sum REAL, premium REAL, "
                "p_text TEXT, p_int INTEGER, p_bool INTEGER, p_real REAL, "
                "FOREIGN KEY(client_id) REFERENCES clients(id) ON DELETE CASCADE)")) {
        m_lastError = q.lastError().text();
        return false;
    }

    if (!q.exec("CREATE TABLE IF NOT EXISTS claims ("
                "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                "policy_id INTEGER, "
                "claim_date TEXT, description TEXT, "
                "amount REAL, status TEXT, "
                "FOREIGN KEY(policy_id) REFERENCES policies(id) ON DELETE CASCADE)")) {
        m_lastError = q.lastError().text();
        return false;
    }

    // Адміністратор за замовчуванням: admin / admin123
    if (!userExists("admin"))
        registerUser("admin", "admin123", "Адміністратор", "Системний адміністратор");

    return true;
}

QString DatabaseManager::hashPassword(const QString &password)
{
    return QString(QCryptographicHash::hash(password.toUtf8(),
                                            QCryptographicHash::Sha256).toHex());
}

bool DatabaseManager::userExists(const QString &username)
{
    QSqlQuery q(m_db);
    q.prepare("SELECT COUNT(*) FROM users WHERE username = ?");
    q.addBindValue(username);
    if (q.exec() && q.next())
        return q.value(0).toInt() > 0;
    return false;
}

bool DatabaseManager::authenticate(const QString &username, const QString &password,
                                   QString &outRole)
{
    QSqlQuery q(m_db);
    q.prepare("SELECT role FROM users WHERE username = ? AND password_hash = ?");
    q.addBindValue(username);
    q.addBindValue(hashPassword(password));
    if (q.exec() && q.next()) {
        outRole = q.value(0).toString();
        return true;
    }
    return false;
}

bool DatabaseManager::registerUser(const QString &username, const QString &password,
                                   const QString &role, const QString &fullName)
{
    QSqlQuery q(m_db);
    q.prepare("INSERT INTO users(username, password_hash, role, full_name) "
              "VALUES(?, ?, ?, ?)");
    q.addBindValue(username);
    q.addBindValue(hashPassword(password));
    q.addBindValue(role);
    q.addBindValue(fullName);
    bool ok = exec(q);
    if (ok) emit databaseChanged();
    return ok;
}

// ----------------------------- Клієнти ---------------------------------------
bool DatabaseManager::addClient(const QString &fullName, const QString &phone,
                                const QString &email, const QString &passport,
                                const QString &address, const QString &birthDate)
{
    QSqlQuery q(m_db);
    q.prepare("INSERT INTO clients(full_name, phone, email, passport, address, birth_date) "
              "VALUES(?, ?, ?, ?, ?, ?)");
    q.addBindValue(fullName);
    q.addBindValue(phone);
    q.addBindValue(email);
    q.addBindValue(passport);
    q.addBindValue(address);
    q.addBindValue(birthDate);
    bool ok = exec(q);
    if (ok) emit databaseChanged();
    return ok;
}

bool DatabaseManager::updateClient(int id, const QString &fullName, const QString &phone,
                                   const QString &email, const QString &passport,
                                   const QString &address, const QString &birthDate)
{
    QSqlQuery q(m_db);
    q.prepare("UPDATE clients SET full_name=?, phone=?, email=?, passport=?, "
              "address=?, birth_date=? WHERE id=?");
    q.addBindValue(fullName);
    q.addBindValue(phone);
    q.addBindValue(email);
    q.addBindValue(passport);
    q.addBindValue(address);
    q.addBindValue(birthDate);
    q.addBindValue(id);
    bool ok = exec(q);
    if (ok) emit databaseChanged();
    return ok;
}

bool DatabaseManager::deleteClient(int id)
{
    QSqlQuery q(m_db);
    q.prepare("DELETE FROM clients WHERE id=?");
    q.addBindValue(id);
    bool ok = exec(q);
    if (ok) emit databaseChanged();
    return ok;
}

// ----------------------------- Поліси ----------------------------------------
bool DatabaseManager::addPolicy(const QString &number, int clientId, const QString &type,
                                const QString &start, const QString &end, double insuredSum,
                                double premium, const QString &pText, int pInt,
                                bool pBool, double pReal)
{
    QSqlQuery q(m_db);
    q.prepare("INSERT INTO policies(policy_number, client_id, type, start_date, end_date, "
              "insured_sum, premium, p_text, p_int, p_bool, p_real) "
              "VALUES(?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)");
    q.addBindValue(number);
    q.addBindValue(clientId);
    q.addBindValue(type);
    q.addBindValue(start);
    q.addBindValue(end);
    q.addBindValue(insuredSum);
    q.addBindValue(premium);
    q.addBindValue(pText);
    q.addBindValue(pInt);
    q.addBindValue(pBool ? 1 : 0);
    q.addBindValue(pReal);
    bool ok = exec(q);
    if (ok) emit databaseChanged();
    return ok;
}

bool DatabaseManager::updatePolicyStatusPremium(int id, double premium)
{
    QSqlQuery q(m_db);
    q.prepare("UPDATE policies SET premium=? WHERE id=?");
    q.addBindValue(premium);
    q.addBindValue(id);
    bool ok = exec(q);
    if (ok) emit databaseChanged();
    return ok;
}

bool DatabaseManager::deletePolicy(int id)
{
    QSqlQuery q(m_db);
    q.prepare("DELETE FROM policies WHERE id=?");
    q.addBindValue(id);
    bool ok = exec(q);
    if (ok) emit databaseChanged();
    return ok;
}

// ----------------------------- Страхові випадки ------------------------------
bool DatabaseManager::addClaim(int policyId, const QString &date,
                               const QString &description, double amount,
                               const QString &status)
{
    QSqlQuery q(m_db);
    q.prepare("INSERT INTO claims(policy_id, claim_date, description, amount, status) "
              "VALUES(?, ?, ?, ?, ?)");
    q.addBindValue(policyId);
    q.addBindValue(date);
    q.addBindValue(description);
    q.addBindValue(amount);
    q.addBindValue(status);
    bool ok = exec(q);
    if (ok) emit databaseChanged();
    return ok;
}

bool DatabaseManager::updateClaimStatus(int id, const QString &status)
{
    QSqlQuery q(m_db);
    q.prepare("UPDATE claims SET status=? WHERE id=?");
    q.addBindValue(status);
    q.addBindValue(id);
    bool ok = exec(q);
    if (ok) emit databaseChanged();
    return ok;
}

bool DatabaseManager::deleteClaim(int id)
{
    QSqlQuery q(m_db);
    q.prepare("DELETE FROM claims WHERE id=?");
    q.addBindValue(id);
    bool ok = exec(q);
    if (ok) emit databaseChanged();
    return ok;
}

int DatabaseManager::countRows(const QString &table)
{
    // Назва таблиці контролюється кодом (не вводом користувача), тож безпечно.
    QSqlQuery q(m_db);
    if (q.exec("SELECT COUNT(*) FROM " + table) && q.next())
        return q.value(0).toInt();
    return 0;
}
