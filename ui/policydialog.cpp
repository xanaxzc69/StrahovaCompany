#include "policydialog.h"
#include "../db/databasemanager.h"
#include "../domain/policies.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QLineEdit>
#include <QComboBox>
#include <QDateEdit>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QCheckBox>
#include <QStackedWidget>
#include <QLabel>
#include <QPushButton>
#include <QSqlQuery>
#include <QDateTime>
#include <QFont>
#include <memory>

PolicyDialog::PolicyDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("Оформлення страхового полісу");
    setMinimumWidth(440);

    // --- Загальні поля ---
    m_number = new QLineEdit(this);
    // Автогенерація номера полісу на основі дати-часу
    m_number->setText("POL-" + QDateTime::currentDateTime().toString("yyyyMMdd-hhmmss"));

    m_clientCombo = new QComboBox(this);

    m_typeCombo = new QComboBox(this);
    m_typeCombo->addItems({"Автострахування", "Медичне страхування",
                           "Майнове страхування", "Страхування життя"});

    m_startDate = new QDateEdit(QDate::currentDate(), this);
    m_startDate->setCalendarPopup(true);
    m_startDate->setDisplayFormat("yyyy-MM-dd");
    m_endDate = new QDateEdit(QDate::currentDate().addYears(1), this);
    m_endDate->setCalendarPopup(true);
    m_endDate->setDisplayFormat("yyyy-MM-dd");

    m_insuredSum = new QDoubleSpinBox(this);
    m_insuredSum->setRange(1000, 100000000);
    m_insuredSum->setDecimals(2);
    m_insuredSum->setSuffix(" грн");
    m_insuredSum->setValue(100000);
    m_insuredSum->setGroupSeparatorShown(true);

    QFormLayout *commonForm = new QFormLayout;
    commonForm->addRow("Номер полісу:", m_number);
    commonForm->addRow("Клієнт *:", m_clientCombo);
    commonForm->addRow("Вид страхування:", m_typeCombo);
    commonForm->addRow("Дата початку:", m_startDate);
    commonForm->addRow("Дата завершення:", m_endDate);
    commonForm->addRow("Страхова сума:", m_insuredSum);

    // --- Панелі параметрів за видом страхування (QStackedWidget) ---
    m_stack = new QStackedWidget(this);

    // 0: Авто
    QWidget *autoPage = new QWidget;
    m_carBrand = new QLineEdit(autoPage);
    m_carBrand->setPlaceholderText("Напр., Toyota Camry");
    m_carYear = new QSpinBox(autoPage);
    m_carYear->setRange(1970, QDate::currentDate().year());
    m_carYear->setValue(2018);
    m_kasko = new QCheckBox("КАСКО (інакше — ОСЦПВ)", autoPage);
    m_kasko->setChecked(true);
    QFormLayout *autoLay = new QFormLayout(autoPage);
    autoLay->addRow("Марка авто:", m_carBrand);
    autoLay->addRow("Рік випуску:", m_carYear);
    autoLay->addRow("", m_kasko);

    // 1: Медичне
    QWidget *healthPage = new QWidget;
    m_healthAge = new QSpinBox(healthPage);
    m_healthAge->setRange(0, 120);
    m_healthAge->setValue(35);
    m_chronic = new QCheckBox("Наявні хронічні захворювання", healthPage);
    QFormLayout *healthLay = new QFormLayout(healthPage);
    healthLay->addRow("Вік застрахованого:", m_healthAge);
    healthLay->addRow("", m_chronic);

    // 2: Майнове
    QWidget *propPage = new QWidget;
    m_propType = new QComboBox(propPage);
    m_propType->addItems({"квартира", "будинок", "комерційне"});
    m_area = new QDoubleSpinBox(propPage);
    m_area->setRange(1, 100000);
    m_area->setSuffix(" м²");
    m_area->setValue(60);
    QFormLayout *propLay = new QFormLayout(propPage);
    propLay->addRow("Тип нерухомості:", m_propType);
    propLay->addRow("Площа:", m_area);

    // 3: Життя
    QWidget *lifePage = new QWidget;
    m_lifeAge = new QSpinBox(lifePage);
    m_lifeAge->setRange(0, 120);
    m_lifeAge->setValue(40);
    m_smoker = new QCheckBox("Курець", lifePage);
    QFormLayout *lifeLay = new QFormLayout(lifePage);
    lifeLay->addRow("Вік застрахованого:", m_lifeAge);
    lifeLay->addRow("", m_smoker);

    m_stack->addWidget(autoPage);
    m_stack->addWidget(healthPage);
    m_stack->addWidget(propPage);
    m_stack->addWidget(lifePage);

    QGroupBox *paramBox = new QGroupBox("Параметри страхування", this);
    QVBoxLayout *paramLay = new QVBoxLayout(paramBox);
    paramLay->addWidget(m_stack);

    // --- Премія ---
    m_premiumLabel = new QLabel("Премія: —", this);
    QFont pf = m_premiumLabel->font();
    pf.setBold(true);
    pf.setPointSize(12);
    m_premiumLabel->setFont(pf);
    m_premiumLabel->setStyleSheet("color: #27ae60;");
    QPushButton *calcBtn = new QPushButton("Розрахувати премію", this);

    m_status = new QLabel(this);
    m_status->setStyleSheet("color: #c0392b;");
    m_status->setWordWrap(true);

    QPushButton *saveBtn = new QPushButton("Оформити поліс", this);
    QPushButton *cancelBtn = new QPushButton("Скасувати", this);
    QHBoxLayout *btns = new QHBoxLayout;
    btns->addWidget(calcBtn);
    btns->addStretch();
    btns->addWidget(saveBtn);
    btns->addWidget(cancelBtn);

    QVBoxLayout *root = new QVBoxLayout(this);
    root->addLayout(commonForm);
    root->addWidget(paramBox);
    root->addWidget(m_premiumLabel);
    root->addWidget(m_status);
    root->addLayout(btns);

    // --- Звʼязки сигналів і слотів (із використанням лямбда-виразів) ---
    connect(m_typeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &PolicyDialog::onTypeChanged);
    connect(calcBtn, &QPushButton::clicked, this, &PolicyDialog::recalcPremium);
    connect(saveBtn, &QPushButton::clicked, this, &PolicyDialog::onSave);
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);

    // Живий перерахунок премії при зміні сум/параметрів (лямбда-вирази)
    connect(m_insuredSum, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, [this](double){ recalcPremium(); });
    connect(m_kasko, &QCheckBox::toggled, this, [this](bool){ recalcPremium(); });
    connect(m_carYear, QOverload<int>::of(&QSpinBox::valueChanged),
            this, [this](int){ recalcPremium(); });
    connect(m_chronic, &QCheckBox::toggled, this, [this](bool){ recalcPremium(); });
    connect(m_healthAge, QOverload<int>::of(&QSpinBox::valueChanged),
            this, [this](int){ recalcPremium(); });
    connect(m_smoker, &QCheckBox::toggled, this, [this](bool){ recalcPremium(); });
    connect(m_lifeAge, QOverload<int>::of(&QSpinBox::valueChanged),
            this, [this](int){ recalcPremium(); });
    connect(m_area, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, [this](double){ recalcPremium(); });
    connect(m_propType, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, [this](int){ recalcPremium(); });

    populateClients();
    recalcPremium();
}

void PolicyDialog::populateClients()
{
    m_clientCombo->clear();
    QSqlQuery q(DatabaseManager::instance().database());
    if (q.exec("SELECT id, full_name FROM clients ORDER BY full_name")) {
        while (q.next())
            m_clientCombo->addItem(q.value(1).toString(), q.value(0).toInt());
    }
}

void PolicyDialog::onTypeChanged(int index)
{
    m_stack->setCurrentIndex(index);
    recalcPremium();
}

// Створює відповідний підклас полісу та повертає розраховану премію.
double PolicyDialog::computePremium(QString &outType, QString &outPText,
                                    int &outPInt, bool &outPBool, double &outPReal) const
{
    const QString num = m_number->text();
    const int clientId = m_clientCombo->currentData().toInt();
    const QDate s = m_startDate->date();
    const QDate e = m_endDate->date();
    const double sum = m_insuredSum->value();

    std::unique_ptr<InsurancePolicy> policy;   // поліморфний вказівник на базовий клас

    switch (m_typeCombo->currentIndex()) {
    case 0: { // Авто
        bool kasko = m_kasko->isChecked();
        policy.reset(new AutoPolicy(0, num, clientId, s, e, sum,
                                    m_carBrand->text(), m_carYear->value(), kasko));
        outPText = m_carBrand->text();
        outPInt = m_carYear->value();
        outPBool = kasko;
        outPReal = 0.0;
        break;
    }
    case 1: { // Медичне
        policy.reset(new HealthPolicy(0, num, clientId, s, e, sum,
                                      m_healthAge->value(), m_chronic->isChecked()));
        outPText = "";
        outPInt = m_healthAge->value();
        outPBool = m_chronic->isChecked();
        outPReal = 0.0;
        break;
    }
    case 2: { // Майнове
        policy.reset(new PropertyPolicy(0, num, clientId, s, e, sum,
                                        m_propType->currentText(), m_area->value()));
        outPText = m_propType->currentText();
        outPInt = 0;
        outPBool = false;
        outPReal = m_area->value();
        break;
    }
    default: { // Життя
        policy.reset(new LifePolicy(0, num, clientId, s, e, sum,
                                    m_lifeAge->value(), m_smoker->isChecked()));
        outPText = "";
        outPInt = m_lifeAge->value();
        outPBool = m_smoker->isChecked();
        outPReal = 0.0;
        break;
    }
    }

    outType = policy->insuranceType();    // поліморфний виклик
    return policy->calculatePremium();    // поліморфний виклик
}

void PolicyDialog::recalcPremium()
{
    QString type, pText; int pInt; bool pBool; double pReal;
    double premium = computePremium(type, pText, pInt, pBool, pReal);
    m_premiumLabel->setText(
        QString("Премія: %L1 грн   (%2)").arg(premium, 0, 'f', 2).arg(type));
}

void PolicyDialog::onSave()
{
    if (m_clientCombo->count() == 0) {
        m_status->setText("Спочатку додайте хоча б одного клієнта.");
        return;
    }
    if (m_endDate->date() <= m_startDate->date()) {
        m_status->setText("Дата завершення має бути пізнішою за дату початку.");
        return;
    }
    if (m_insuredSum->value() <= 0) {
        m_status->setText("Страхова сума має бути більшою за нуль.");
        return;
    }

    QString type, pText; int pInt; bool pBool; double pReal;
    double premium = computePremium(type, pText, pInt, pBool, pReal);

    DatabaseManager &db = DatabaseManager::instance();
    bool ok = db.addPolicy(m_number->text(), m_clientCombo->currentData().toInt(), type,
                           m_startDate->date().toString("yyyy-MM-dd"),
                           m_endDate->date().toString("yyyy-MM-dd"),
                           m_insuredSum->value(), premium, pText, pInt, pBool, pReal);
    if (ok)
        accept();
    else
        m_status->setText("Помилка збереження полісу: " + db.lastError());
}
