#include "clientdialog.h"
#include "../db/databasemanager.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QLineEdit>
#include <QDateEdit>
#include <QLabel>
#include <QPushButton>
#include <QRegularExpression>

ClientDialog::ClientDialog(QWidget *parent)
    : QDialog(parent), m_editId(-1)
{
    setWindowTitle("Клієнт");
    setMinimumWidth(380);

    QGroupBox *box = new QGroupBox("Дані клієнта", this);

    m_fullName = new QLineEdit(box);
    m_fullName->setToolTip("Прізвище, імʼя та по батькові");

    m_phone = new QLineEdit(box);
    m_phone->setPlaceholderText("+380XXXXXXXXX");
    m_phone->setToolTip("Номер телефону у форматі +380XXXXXXXXX");

    m_email = new QLineEdit(box);
    m_email->setPlaceholderText("example@mail.com");

    m_passport = new QLineEdit(box);
    m_passport->setToolTip("Серія та номер паспорта або ІПН");

    m_address = new QLineEdit(box);

    m_birthDate = new QDateEdit(box);
    m_birthDate->setCalendarPopup(true);
    m_birthDate->setDisplayFormat("yyyy-MM-dd");
    m_birthDate->setDate(QDate(2000, 1, 1));
    m_birthDate->setMaximumDate(QDate::currentDate());

    QFormLayout *form = new QFormLayout(box);
    form->addRow("ПІБ *:", m_fullName);
    form->addRow("Телефон:", m_phone);
    form->addRow("E-mail:", m_email);
    form->addRow("Паспорт/ІПН:", m_passport);
    form->addRow("Адреса:", m_address);
    form->addRow("Дата народження:", m_birthDate);

    m_status = new QLabel(this);
    m_status->setStyleSheet("color: #c0392b;");
    m_status->setWordWrap(true);

    QPushButton *saveBtn = new QPushButton("Зберегти", this);
    QPushButton *cancelBtn = new QPushButton("Скасувати", this);
    QHBoxLayout *btns = new QHBoxLayout;
    btns->addStretch();
    btns->addWidget(saveBtn);
    btns->addWidget(cancelBtn);

    QVBoxLayout *root = new QVBoxLayout(this);
    root->addWidget(box);
    root->addWidget(m_status);
    root->addLayout(btns);

    connect(saveBtn, &QPushButton::clicked, this, &ClientDialog::onSave);
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
}

void ClientDialog::setClientData(int id, const QString &fullName, const QString &phone,
                                 const QString &email, const QString &passport,
                                 const QString &address, const QString &birthDate)
{
    m_editId = id;
    setWindowTitle("Редагування клієнта");
    m_fullName->setText(fullName);
    m_phone->setText(phone);
    m_email->setText(email);
    m_passport->setText(passport);
    m_address->setText(address);
    QDate d = QDate::fromString(birthDate, "yyyy-MM-dd");
    if (d.isValid())
        m_birthDate->setDate(d);
}

void ClientDialog::onSave()
{
    const QString name = m_fullName->text().trimmed();
    if (name.isEmpty()) {
        m_status->setText("Поле «ПІБ» є обовʼязковим.");
        return;
    }
    // Перевірка e-mail (якщо введено)
    const QString email = m_email->text().trimmed();
    if (!email.isEmpty()) {
        QRegularExpression re("^[\\w.+-]+@[\\w-]+\\.[\\w.-]+$");
        if (!re.match(email).hasMatch()) {
            m_status->setText("Невірний формат e-mail.");
            return;
        }
    }

    DatabaseManager &db = DatabaseManager::instance();
    const QString birth = m_birthDate->date().toString("yyyy-MM-dd");
    bool ok;
    if (m_editId < 0)
        ok = db.addClient(name, m_phone->text().trimmed(), email,
                          m_passport->text().trimmed(), m_address->text().trimmed(), birth);
    else
        ok = db.updateClient(m_editId, name, m_phone->text().trimmed(), email,
                             m_passport->text().trimmed(), m_address->text().trimmed(), birth);

    if (ok)
        accept();
    else
        m_status->setText("Помилка збереження: " + db.lastError());
}
