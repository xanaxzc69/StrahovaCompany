#include "policies.h"
#include <QDate>
#include <algorithm>

// ============================ AutoPolicy =====================================
AutoPolicy::AutoPolicy()
    : InsurancePolicy(), m_carYear(QDate::currentDate().year()), m_kasko(true) {}

AutoPolicy::AutoPolicy(int id, const QString &policyNumber, int clientId,
                       const QDate &start, const QDate &end, double insuredSum,
                       const QString &carBrand, int carYear, bool kasko)
    : InsurancePolicy(id, policyNumber, clientId, start, end, insuredSum),
      m_carBrand(carBrand), m_carYear(carYear), m_kasko(kasko) {}

AutoPolicy::~AutoPolicy() {}

double AutoPolicy::calculatePremium() const
{
    // Базовий тариф: КАСКО — 5% страхової суми, ОСЦПВ — 2%.
    double baseRate = m_kasko ? 0.05 : 0.02;

    // Надбавка за вік авто: +2% тарифу за кожен рік понад 5 років (макс. +50%).
    int carAge = QDate::currentDate().year() - m_carYear;
    double ageFactor = 1.0;
    if (carAge > 5)
        ageFactor += std::min(0.5, (carAge - 5) * 0.02);

    return m_insuredSum * baseRate * ageFactor;
}

QString AutoPolicy::insuranceType() const
{
    return m_kasko ? QStringLiteral("Автострахування (КАСКО)")
                   : QStringLiteral("Автострахування (ОСЦПВ)");
}

QString AutoPolicy::carBrand() const { return m_carBrand; }
void AutoPolicy::setCarBrand(const QString &b) { m_carBrand = b; }
int AutoPolicy::carYear() const { return m_carYear; }
void AutoPolicy::setCarYear(int y) { m_carYear = y; }
bool AutoPolicy::isKasko() const { return m_kasko; }
void AutoPolicy::setKasko(bool k) { m_kasko = k; }

// ============================ HealthPolicy ===================================
HealthPolicy::HealthPolicy()
    : InsurancePolicy(), m_clientAge(30), m_hasChronic(false) {}

HealthPolicy::HealthPolicy(int id, const QString &policyNumber, int clientId,
                           const QDate &start, const QDate &end, double insuredSum,
                           int clientAge, bool hasChronicDiseases)
    : InsurancePolicy(id, policyNumber, clientId, start, end, insuredSum),
      m_clientAge(clientAge), m_hasChronic(hasChronicDiseases) {}

HealthPolicy::~HealthPolicy() {}

double HealthPolicy::calculatePremium() const
{
    // Базовий тариф 4% страхової суми.
    double premium = m_insuredSum * 0.04;
    // Надбавка за вік: +1% за кожен рік понад 40.
    if (m_clientAge > 40)
        premium *= (1.0 + (m_clientAge - 40) * 0.01);
    // Хронічні захворювання збільшують премію на 30%.
    if (m_hasChronic)
        premium *= 1.30;
    return premium;
}

QString HealthPolicy::insuranceType() const
{
    return QStringLiteral("Медичне страхування");
}

int HealthPolicy::clientAge() const { return m_clientAge; }
void HealthPolicy::setClientAge(int a) { m_clientAge = a; }
bool HealthPolicy::hasChronic() const { return m_hasChronic; }
void HealthPolicy::setHasChronic(bool c) { m_hasChronic = c; }

// ============================ PropertyPolicy =================================
PropertyPolicy::PropertyPolicy()
    : InsurancePolicy(), m_area(0.0) {}

PropertyPolicy::PropertyPolicy(int id, const QString &policyNumber, int clientId,
                               const QDate &start, const QDate &end, double insuredSum,
                               const QString &propertyType, double area)
    : InsurancePolicy(id, policyNumber, clientId, start, end, insuredSum),
      m_propertyType(propertyType), m_area(area) {}

PropertyPolicy::~PropertyPolicy() {}

double PropertyPolicy::calculatePremium() const
{
    // Базовий тариф 1.5% страхової суми.
    double premium = m_insuredSum * 0.015;
    // Комерційна нерухомість — підвищений ризик (+40%).
    if (m_propertyType.compare(QStringLiteral("комерційне"), Qt::CaseInsensitive) == 0)
        premium *= 1.40;
    // Невелика надбавка за велику площу (понад 100 м²).
    if (m_area > 100.0)
        premium *= 1.10;
    return premium;
}

QString PropertyPolicy::insuranceType() const
{
    return QStringLiteral("Майнове страхування");
}

QString PropertyPolicy::propertyType() const { return m_propertyType; }
void PropertyPolicy::setPropertyType(const QString &t) { m_propertyType = t; }
double PropertyPolicy::area() const { return m_area; }
void PropertyPolicy::setArea(double a) { m_area = a; }

// ============================ LifePolicy =====================================
LifePolicy::LifePolicy()
    : InsurancePolicy(), m_clientAge(30), m_smoker(false) {}

LifePolicy::LifePolicy(int id, const QString &policyNumber, int clientId,
                       const QDate &start, const QDate &end, double insuredSum,
                       int clientAge, bool smoker)
    : InsurancePolicy(id, policyNumber, clientId, start, end, insuredSum),
      m_clientAge(clientAge), m_smoker(smoker) {}

LifePolicy::~LifePolicy() {}

double LifePolicy::calculatePremium() const
{
    // Базовий тариф 3% страхової суми.
    double premium = m_insuredSum * 0.03;
    // Вікова надбавка: +1.5% за кожен рік понад 35.
    if (m_clientAge > 35)
        premium *= (1.0 + (m_clientAge - 35) * 0.015);
    // Куріння підвищує премію на 25%.
    if (m_smoker)
        premium *= 1.25;
    return premium;
}

QString LifePolicy::insuranceType() const
{
    return QStringLiteral("Страхування життя");
}

int LifePolicy::clientAge() const { return m_clientAge; }
void LifePolicy::setClientAge(int a) { m_clientAge = a; }
bool LifePolicy::smoker() const { return m_smoker; }
void LifePolicy::setSmoker(bool s) { m_smoker = s; }
