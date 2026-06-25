#include "claimdialog.h"
#include "../db/databasemanager.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QComboBox>
#include <QDateEdit>
#include <QTextEdit>
#include <QDoubleSpinBox>
#include <QLabel>
#include <QPushButton>
#include <QSqlQuery>

ClaimDialog::ClaimDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("Реєстрація страхового випадку");
    setMinimumWidth(420);

    QGroupBox *box = new QGroupBox("Дані страхового випадку", this);

    m_policyCombo = new QComboBox(box);

    m_date = new QDateEdit(QDate::currentDate(), box);
    m_date->setCalendarPopup(true);
    m_date->setDisplayFormat("yyyy-MM-dd");
    m_date->setMaximumDate(QDate::currentDate());

    m_description = new QTextEdit(box);
    m_description->setPlaceholderText("Опишіть обставини страхового випадку…");
    m_description->setMaximumHeight(100);

    m_amount = new QDoubleSpinBox(box);
    m_amount->setRange(0, 100000000);
    m_amount->setDecimals(2);
    m_amount->setSuffix(" грн");
    m_amount->setGroupSeparatorShown(true);

    m_status = new QComboBox(box);
    m_status->addItems({"Зареєстровано", "На розгляді", "Виплачено", "Відмовлено"});

    QFormLayout *form = new QFormLayout(box);
    form->addRow("Поліс *:", m_policyCombo);
    form->addRow("Дата випадку:", m_date);
    form->addRow("Опис:", m_description);
    form->addRow("Сума збитку:", m_amount);
    form->addRow("Статус:", m_status);

    m_statusLabel = new QLabel(this);
    m_statusLabel->setStyleSheet("color: #c0392b;");
    m_statusLabel->setWordWrap(true);

    QPushButton *saveBtn = new QPushButton("Зберегти", this);
    QPushButton *cancelBtn = new QPushButton("Скасувати", this);
    QHBoxLayout *btns = new QHBoxLayout;
    btns->addStretch();
    btns->addWidget(saveBtn);
    btns->addWidget(cancelBtn);

    QVBoxLayout *root = new QVBoxLayout(this);
    root->addWidget(box);
    root->addWidget(m_statusLabel);
    root->addLayout(btns);

    connect(saveBtn, &QPushButton::clicked, this, &ClaimDialog::onSave);
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);

    populatePolicies();
}

void ClaimDialog::populatePolicies()
{
    m_policyCombo->clear();
    QSqlQuery q(DatabaseManager::instance().database());
    if (q.exec("SELECT id, policy_number, type FROM policies ORDER BY id DESC")) {
        while (q.next()) {
            const QString label = q.value(1).toString() + " — " + q.value(2).toString();
            m_policyCombo->addItem(label, q.value(0).toInt());
        }
    }
}

void ClaimDialog::onSave()
{
    if (m_policyCombo->count() == 0) {
        m_statusLabel->setText("Немає жодного полісу. Спочатку оформіть поліс.");
        return;
    }
    if (m_description->toPlainText().trimmed().isEmpty()) {
        m_statusLabel->setText("Поле «Опис» є обовʼязковим.");
        return;
    }

    DatabaseManager &db = DatabaseManager::instance();
    bool ok = db.addClaim(m_policyCombo->currentData().toInt(),
                          m_date->date().toString("yyyy-MM-dd"),
                          m_description->toPlainText().trimmed(),
                          m_amount->value(), m_status->currentText());
    if (ok)
        accept();
    else
        m_statusLabel->setText("Помилка збереження: " + db.lastError());
}
