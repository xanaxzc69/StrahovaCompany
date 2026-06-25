#ifndef POLICIES_H
#define POLICIES_H

#include "insurancepolicy.h"

// =============================================================================
//  Конкретні види страхових полісів. Кожен по-своєму реалізує
//  calculatePremium() та insuranceType() (поліморфізм).
// =============================================================================

// ----- Автострахування (КАСКО / ОСЦПВ) -----
class AutoPolicy : public InsurancePolicy
{
public:
    AutoPolicy();
    AutoPolicy(int id, const QString &policyNumber, int clientId,
               const QDate &start, const QDate &end, double insuredSum,
               const QString &carBrand, int carYear, bool kasko);
    ~AutoPolicy() override;

    double calculatePremium() const override;
    QString insuranceType() const override;

    QString carBrand() const;   void setCarBrand(const QString &b);
    int carYear() const;        void setCarYear(int y);
    bool isKasko() const;       void setKasko(bool k);

private:
    QString m_carBrand;
    int m_carYear;
    bool m_kasko;               // true = КАСКО, false = ОСЦПВ
};

// ----- Медичне страхування -----
class HealthPolicy : public InsurancePolicy
{
public:
    HealthPolicy();
    HealthPolicy(int id, const QString &policyNumber, int clientId,
                 const QDate &start, const QDate &end, double insuredSum,
                 int clientAge, bool hasChronicDiseases);
    ~HealthPolicy() override;

    double calculatePremium() const override;
    QString insuranceType() const override;

    int clientAge() const;          void setClientAge(int a);
    bool hasChronic() const;        void setHasChronic(bool c);

private:
    int m_clientAge;
    bool m_hasChronic;
};

// ----- Майнове страхування -----
class PropertyPolicy : public InsurancePolicy
{
public:
    PropertyPolicy();
    PropertyPolicy(int id, const QString &policyNumber, int clientId,
                   const QDate &start, const QDate &end, double insuredSum,
                   const QString &propertyType, double area);
    ~PropertyPolicy() override;

    double calculatePremium() const override;
    QString insuranceType() const override;

    QString propertyType() const;   void setPropertyType(const QString &t);
    double area() const;            void setArea(double a);

private:
    QString m_propertyType;         // квартира / будинок / комерційне
    double m_area;                  // площа, м²
};

// ----- Страхування життя -----
class LifePolicy : public InsurancePolicy
{
public:
    LifePolicy();
    LifePolicy(int id, const QString &policyNumber, int clientId,
               const QDate &start, const QDate &end, double insuredSum,
               int clientAge, bool smoker);
    ~LifePolicy() override;

    double calculatePremium() const override;
    QString insuranceType() const override;

    int clientAge() const;      void setClientAge(int a);
    bool smoker() const;        void setSmoker(bool s);

private:
    int m_clientAge;
    bool m_smoker;
};

#endif // POLICIES_H
