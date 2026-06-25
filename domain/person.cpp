#include "person.h"

Person::Person()
    : m_id(0)
{
}

Person::Person(int id, const QString &fullName, const QString &phone, const QString &email)
    : m_id(id), m_fullName(fullName), m_phone(phone), m_email(email)
{
}

Person::~Person()
{
    // Деструктор базового класу. Викликається після деструкторів нащадків.
}

QString Person::description() const
{
    return QString("%1 — %2 | тел.: %3 | e-mail: %4")
        .arg(m_fullName, role(), m_phone, m_email);
}

int Person::id() const { return m_id; }
void Person::setId(int id) { m_id = id; }

QString Person::fullName() const { return m_fullName; }
void Person::setFullName(const QString &name) { m_fullName = name; }

QString Person::phone() const { return m_phone; }
void Person::setPhone(const QString &phone) { m_phone = phone; }

QString Person::email() const { return m_email; }
void Person::setEmail(const QString &email) { m_email = email; }

// Реалізація дружньої функції №1
QDebug operator<<(QDebug dbg, const Person &p)
{
    dbg.nospace() << "Person[id=" << p.m_id
                  << ", " << p.m_fullName
                  << ", роль=" << p.role() << "]";
    return dbg.space();
}
