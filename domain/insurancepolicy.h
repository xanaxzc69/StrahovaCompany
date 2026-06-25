#ifndef INSURANCEPOLICY_H
#define INSURANCEPOLICY_H

#include <QString>
#include <QDate>

// =============================================================================
//  Абстрактний базовий клас "Страховий поліс" (InsurancePolicy).
//
//  Це друга ключова ієрархія програми. Кожен вид страхування по-різному
//  розраховує страхову премію — це класичний приклад поліморфізму через
//  чисто віртуальний метод calculatePremium().
//
//      InsurancePolicy (абстрактний)
//          ├── AutoPolicy     (автострахування)
//          ├── HealthPolicy   (медичне страхування)
//          ├── PropertyPolicy (майнове страхування)
//          └── LifePolicy     (страхування життя)
// =============================================================================
class InsurancePolicy
{
public:
    InsurancePolicy();
    InsurancePolicy(int id, const QString &policyNumber, int clientId,
                    const QDate &startDate, const QDate &endDate, double insuredSum);
    virtual ~InsurancePolicy();

    // --- Поліморфне ядро: кожен нащадок реалізує по-своєму ---
    virtual double calculatePremium() const = 0;   // розрахунок премії
    virtual QString insuranceType() const = 0;      // назва виду страхування
    virtual QString details() const;                // короткий опис договору

    // --- Інкапсуляція ---
    int id() const;                 void setId(int id);
    QString policyNumber() const;   void setPolicyNumber(const QString &number);
    int clientId() const;           void setClientId(int id);
    QDate startDate() const;        void setStartDate(const QDate &d);
    QDate endDate() const;          void setEndDate(const QDate &d);
    double insuredSum() const;      void setInsuredSum(double sum);

    // Чи є договір чинним на вказану дату
    bool isActive(const QDate &on) const;

    // Дружня функція №2: форматує поліс, маючи доступ до закритих полів.
    friend QString formatPolicy(const InsurancePolicy &p);

protected:
    int m_id;
    QString m_policyNumber;
    int m_clientId;
    QDate m_startDate;
    QDate m_endDate;
    double m_insuredSum;
};

// Оголошення дружньої функції №2 (визначення — у .cpp)
QString formatPolicy(const InsurancePolicy &p);

#endif // INSURANCEPOLICY_H
