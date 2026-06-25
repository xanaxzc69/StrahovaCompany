#ifndef STAFF_H
#define STAFF_H

#include "person.h"

// =============================================================================
//  Багаторівнева ієрархія співробітників страхової компанії.
//
//      Person (абстрактний)
//         └── Employee (співробітник)
//               ├── Agent         (страховий агент)
//               └── Administrator (адміністратор системи)
//
//  Демонструє багаторівневе наслідування та поліморфізм.
// =============================================================================

// Проміжний клас "Співробітник"
class Employee : public Person
{
public:
    Employee();
    Employee(int id, const QString &fullName, const QString &phone,
             const QString &email, const QString &position, double salary);
    ~Employee() override;

    QString role() const override;          // "Співробітник" (за замовчуванням)

    QString position() const;
    void setPosition(const QString &position);
    double salary() const;
    void setSalary(double salary);

protected:
    QString m_position;
    double m_salary;
};

// Страховий агент — оформлює поліси, має комісію
class Agent : public Employee
{
public:
    Agent();
    Agent(int id, const QString &fullName, const QString &phone,
          const QString &email, double salary, double commissionRate);
    ~Agent() override;

    QString role() const override;          // "Страховий агент"

    double commissionRate() const;
    void setCommissionRate(double rate);

    // Обчислення комісійної винагороди від суми укладених договорів
    double commissionFor(double contractsSum) const;

private:
    double m_commissionRate;                // частка комісії, напр. 0.05 = 5%
};

// Адміністратор — має повний доступ до системи
class Administrator : public Employee
{
public:
    Administrator();
    Administrator(int id, const QString &fullName, const QString &phone,
                  const QString &email, double salary);
    ~Administrator() override;

    QString role() const override;          // "Адміністратор"
    bool hasFullAccess() const;             // завжди true
};

#endif // STAFF_H
