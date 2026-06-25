#include "staff.h"

// ---------------------------- Employee ---------------------------------------
Employee::Employee()
    : Person(), m_salary(0.0)
{
}

Employee::Employee(int id, const QString &fullName, const QString &phone,
                   const QString &email, const QString &position, double salary)
    : Person(id, fullName, phone, email), m_position(position), m_salary(salary)
{
}

Employee::~Employee() {}

QString Employee::role() const
{
    return QStringLiteral("Співробітник");
}

QString Employee::position() const { return m_position; }
void Employee::setPosition(const QString &position) { m_position = position; }

double Employee::salary() const { return m_salary; }
void Employee::setSalary(double salary) { m_salary = salary; }

// ---------------------------- Agent ------------------------------------------
Agent::Agent()
    : Employee(), m_commissionRate(0.05)
{
    m_position = QStringLiteral("Страховий агент");
}

Agent::Agent(int id, const QString &fullName, const QString &phone,
             const QString &email, double salary, double commissionRate)
    : Employee(id, fullName, phone, email, QStringLiteral("Страховий агент"), salary),
      m_commissionRate(commissionRate)
{
}

Agent::~Agent() {}

QString Agent::role() const
{
    return QStringLiteral("Страховий агент");
}

double Agent::commissionRate() const { return m_commissionRate; }
void Agent::setCommissionRate(double rate) { m_commissionRate = rate; }

double Agent::commissionFor(double contractsSum) const
{
    return contractsSum * m_commissionRate;
}

// ------------------------- Administrator -------------------------------------
Administrator::Administrator()
    : Employee()
{
    m_position = QStringLiteral("Адміністратор");
}

Administrator::Administrator(int id, const QString &fullName, const QString &phone,
                             const QString &email, double salary)
    : Employee(id, fullName, phone, email, QStringLiteral("Адміністратор"), salary)
{
}

Administrator::~Administrator() {}

QString Administrator::role() const
{
    return QStringLiteral("Адміністратор");
}

bool Administrator::hasFullAccess() const
{
    return true;
}
