#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QObject>
#include <QString>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QVector>

// =============================================================================
//  DatabaseManager — єдина точка доступу до БД SQLite (патерн "Одинак").
//  Відповідає за створення схеми, автентифікацію, реєстрацію та CRUD-операції.
//  Успадковує QObject заради сигналів (механізм сигналів і слотів Qt).
// =============================================================================
class DatabaseManager : public QObject
{
    Q_OBJECT
public:
    // Доступ до єдиного екземпляра
    static DatabaseManager &instance();

    bool openDatabase(const QString &path);
    bool initSchema();                 // створює таблиці + адміністратора за замовч.
    QSqlDatabase &database() { return m_db; }
    QString lastError() const { return m_lastError; }

    // --- Користувачі / автентифікація / ролі ---
    bool authenticate(const QString &username, const QString &password, QString &outRole);
    bool registerUser(const QString &username, const QString &password,
                      const QString &role, const QString &fullName);
    bool userExists(const QString &username);

    // --- CRUD: клієнти ---
    bool addClient(const QString &fullName, const QString &phone, const QString &email,
                   const QString &passport, const QString &address, const QString &birthDate);
    bool updateClient(int id, const QString &fullName, const QString &phone,
                      const QString &email, const QString &passport,
                      const QString &address, const QString &birthDate);
    bool deleteClient(int id);

    // --- CRUD: страхові поліси ---
    bool addPolicy(const QString &number, int clientId, const QString &type,
                   const QString &start, const QString &end, double insuredSum,
                   double premium, const QString &pText, int pInt, bool pBool, double pReal);
    bool updatePolicyStatusPremium(int id, double premium);
    bool deletePolicy(int id);

    // --- CRUD: страхові випадки (claims) ---
    bool addClaim(int policyId, const QString &date, const QString &description,
                  double amount, const QString &status);
    bool updateClaimStatus(int id, const QString &status);
    bool deleteClaim(int id);

    // Зручний хелпер: SHA-256 хеш пароля
    static QString hashPassword(const QString &password);

    // Кількість записів у таблиці (для звітності/прогресбару)
    int countRows(const QString &table);

signals:
    void databaseChanged();            // повідомляє форми про оновлення даних

private:
    explicit DatabaseManager(QObject *parent = nullptr);
    ~DatabaseManager() override;
    DatabaseManager(const DatabaseManager &) = delete;
    DatabaseManager &operator=(const DatabaseManager &) = delete;

    QSqlDatabase m_db;
    QString m_lastError;
    bool exec(QSqlQuery &q);            // обгортка з обробкою помилок
};

#endif // DATABASEMANAGER_H
