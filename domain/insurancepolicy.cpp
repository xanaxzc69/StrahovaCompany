#include "insurancepolicy.h"

InsurancePolicy::InsurancePolicy()
    : m_id(0), m_clientId(0), m_insuredSum(0.0)
{
}

InsurancePolicy::InsurancePolicy(int id, const QString &policyNumber, int clientId,
                                 const QDate &startDate, const QDate &endDate,
                                 double insuredSum)
    : m_id(id), m_policyNumber(policyNumber), m_clientId(clientId),
      m_startDate(startDate), m_endDate(endDate), m_insuredSum(insuredSum)
{
}

InsurancePolicy::~InsurancePolicy()
{
}

QString InsurancePolicy::details() const
{
    return QString("№%1 | %2 | страхова сума: %3 грн | премія: %4 грн")
        .arg(m_policyNumber, insuranceType())
        .arg(m_insuredSum, 0, 'f', 2)
        .arg(calculatePremium(), 0, 'f', 2);
}

int InsurancePolicy::id() const { return m_id; }
void InsurancePolicy::setId(int id) { m_id = id; }

QString InsurancePolicy::policyNumber() const { return m_policyNumber; }
void InsurancePolicy::setPolicyNumber(const QString &number) { m_policyNumber = number; }

int InsurancePolicy::clientId() const { return m_clientId; }
void InsurancePolicy::setClientId(int id) { m_clientId = id; }

QDate InsurancePolicy::startDate() const { return m_startDate; }
void InsurancePolicy::setStartDate(const QDate &d) { m_startDate = d; }

QDate InsurancePolicy::endDate() const { return m_endDate; }
void InsurancePolicy::setEndDate(const QDate &d) { m_endDate = d; }

double InsurancePolicy::insuredSum() const { return m_insuredSum; }
void InsurancePolicy::setInsuredSum(double sum) { m_insuredSum = sum; }

bool InsurancePolicy::isActive(const QDate &on) const
{
    return m_startDate.isValid() && m_endDate.isValid() &&
           on >= m_startDate && on <= m_endDate;
}

// Реалізація дружньої функції №2
QString formatPolicy(const InsurancePolicy &p)
{
    return QString("[%1] %2 — %3 грн (премія %4 грн)")
        .arg(p.m_policyNumber, p.insuranceType())
        .arg(p.m_insuredSum, 0, 'f', 2)
        .arg(p.calculatePremium(), 0, 'f', 2);
}
