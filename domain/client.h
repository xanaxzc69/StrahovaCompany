#ifndef CLIENT_H
#define CLIENT_H

#include "person.h"
#include <QDate>

// =============================================================================
//  Клас "Клієнт" (Client) — нащадок Person.
//  Демонструє наслідування та перевизначення віртуальних методів.
// =============================================================================
class Client : public Person
{
public:
    Client();
    Client(int id, const QString &fullName, const QString &phone,
           const QString &email, const QString &passport,
           const QString &address, const QDate &birthDate);
    ~Client() override;

    // Перевизначення чисто віртуального методу базового класу
    QString role() const override;
    QString description() const override;

    QString passport() const;
    void setPassport(const QString &passport);
    QString address() const;
    void setAddress(const QString &address);
    QDate birthDate() const;
    void setBirthDate(const QDate &date);

    // Обчислення віку клієнта (використовується у розрахунку премій)
    int age() const;

private:
    QString m_passport;
    QString m_address;
    QDate m_birthDate;
};

#endif // CLIENT_H
