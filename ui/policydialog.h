#ifndef POLICYDIALOG_H
#define POLICYDIALOG_H

#include <QDialog>

class QLineEdit;
class QComboBox;
class QDateEdit;
class QDoubleSpinBox;
class QSpinBox;
class QCheckBox;
class QStackedWidget;
class QLabel;

// Форма оформлення страхового полісу.
// Демонструє поліморфізм: для кожного виду страхування створюється
// відповідний підклас InsurancePolicy, що по-своєму рахує премію.
class PolicyDialog : public QDialog
{
    Q_OBJECT
public:
    explicit PolicyDialog(QWidget *parent = nullptr);

private slots:
    void onTypeChanged(int index);
    void recalcPremium();          // живий перерахунок премії
    void onSave();

private:
    void populateClients();
    double computePremium(QString &outType, QString &outPText,
                          int &outPInt, bool &outPBool, double &outPReal) const;

    QLineEdit *m_number;
    QComboBox *m_clientCombo;
    QComboBox *m_typeCombo;
    QDateEdit *m_startDate;
    QDateEdit *m_endDate;
    QDoubleSpinBox *m_insuredSum;

    QStackedWidget *m_stack;

    // Авто
    QLineEdit *m_carBrand;
    QSpinBox *m_carYear;
    QCheckBox *m_kasko;
    // Медичне
    QSpinBox *m_healthAge;
    QCheckBox *m_chronic;
    // Майнове
    QComboBox *m_propType;
    QDoubleSpinBox *m_area;
    // Життя
    QSpinBox *m_lifeAge;
    QCheckBox *m_smoker;

    QLabel *m_premiumLabel;
    QLabel *m_status;
};

#endif // POLICYDIALOG_H
