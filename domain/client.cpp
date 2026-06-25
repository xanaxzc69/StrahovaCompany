#include "client.h"

Client::Client()
    : Person()
{
}

Client::Client(int id, const QString &fullName, const QString &phone,
               const QString &email, const QString &passport,
               const QString &address, const QDate &birthDate)
    : Person(id, fullName, phone, email),
      m_passport(passport), m_address(address), m_birthDate(birthDate)
{
}

Client::~Client()
{
}

QString Client::role() const
{
    return QStringLiteral("Клієнт");
}

QString Client::description() const
{
    return Person::description() +
           QString(" | паспорт: %1 | вік: %2").arg(m_passport).arg(age());
}

QString Client::passport() const { return m_passport; }
void Client::setPassport(const QString &passport) { m_passport = passport; }

QString Client::address() const { return m_address; }
void Client::setAddress(const QString &address) { m_address = address; }

QDate Client::birthDate() const { return m_birthDate; }
void Client::setBirthDate(const QDate &date) { m_birthDate = date; }

int Client::age() const
{
    if (!m_birthDate.isValid())
        return 0;
    const QDate today = QDate::currentDate();
    int years = today.year() - m_birthDate.year();
    if (today.month() < m_birthDate.month() ||
        (today.month() == m_birthDate.month() && today.day() < m_birthDate.day()))
        --years;
    return years;
}
