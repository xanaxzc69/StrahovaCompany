#ifndef PERSON_H
#define PERSON_H

#include <QString>
#include <QDebug>

// =============================================================================
//  Абстрактний базовий клас "Особа" (Person).
//  Демонструє: інкапсуляцію (закриті/захищені поля + гетери/сетери),
//  абстракцію (чисто віртуальний метод role()), поліморфізм.
// =============================================================================
class Person
{
public:
    Person();
    Person(int id, const QString &fullName, const QString &phone, const QString &email);
    // Віртуальний деструктор — обовʼязковий для коректного видалення похідних обʼєктів
    virtual ~Person();

    // Чисто віртуальний метод -> робить клас Person абстрактним.
    // Кожен нащадок зобовʼязаний визначити свою роль (поліморфізм).
    virtual QString role() const = 0;

    // Віртуальний метод із реалізацією за замовчуванням (може перевизначатися).
    virtual QString description() const;

    // --- Інкапсуляція: доступ до полів лише через інтерфейс ---
    int id() const;
    void setId(int id);
    QString fullName() const;
    void setFullName(const QString &name);
    QString phone() const;
    void setPhone(const QString &phone);
    QString email() const;
    void setEmail(const QString &email);

    // Дружня функція №1: має прямий доступ до захищених полів класу Person.
    friend QDebug operator<<(QDebug dbg, const Person &p);

protected:
    int m_id;
    QString m_fullName;
    QString m_phone;
    QString m_email;
};

#endif // PERSON_H
