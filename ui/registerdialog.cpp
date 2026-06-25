#include "registerdialog.h"
#include "../db/databasemanager.h"

#include <QVBoxLayout>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include <QRegularExpression>
#include <QRegularExpressionValidator>

RegisterDialog::RegisterDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("Реєстрація користувача");
    setMinimumWidth(360);

    m_userEdit = new QLineEdit(this);
    m_userEdit->setToolTip("Лише латинські літери та цифри, 3–20 символів");
    // Валідація логіна за допомогою регулярного виразу
    QRegularExpression re("[A-Za-z0-9_]{3,20}");
    m_userEdit->setValidator(new QRegularExpressionValidator(re, this));

    m_passEdit = new QLineEdit(this);
    m_passEdit->setEchoMode(QLineEdit::Password);
    m_passConfirmEdit = new QLineEdit(this);
    m_passConfirmEdit->setEchoMode(QLineEdit::Password);

    m_fullNameEdit = new QLineEdit(this);

    m_roleCombo = new QComboBox(this);
    m_roleCombo->addItems({"Користувач", "Страховий агент", "Адміністратор"});

    QFormLayout *form = new QFormLayout;
    form->addRow("Логін:", m_userEdit);
    form->addRow("Пароль:", m_passEdit);
    form->addRow("Підтвердження:", m_passConfirmEdit);
    form->addRow("ПІБ:", m_fullNameEdit);
    form->addRow("Роль:", m_roleCombo);

    m_statusLabel = new QLabel(this);
    m_statusLabel->setStyleSheet("color: #c0392b;");
    m_statusLabel->setWordWrap(true);

    QPushButton *okBtn = new QPushButton("Зареєструвати", this);
    QPushButton *cancelBtn = new QPushButton("Скасувати", this);
    QHBoxLayout *btns = new QHBoxLayout;
    btns->addWidget(okBtn);
    btns->addWidget(cancelBtn);

    QVBoxLayout *root = new QVBoxLayout(this);
    root->addLayout(form);
    root->addWidget(m_statusLabel);
    root->addLayout(btns);

    connect(okBtn, &QPushButton::clicked, this, &RegisterDialog::onRegister);
    connect(cancelBtn, &QPushButton::clicked, this, &RegisterDialog::reject);
}

void RegisterDialog::onRegister()
{
    const QString user = m_userEdit->text().trimmed();
    const QString pass = m_passEdit->text();
    const QString confirm = m_passConfirmEdit->text();
    const QString fullName = m_fullNameEdit->text().trimmed();

    // Валідація введених даних
    if (user.length() < 3) {
        m_statusLabel->setText("Логін має містити щонайменше 3 символи.");
        return;
    }
    if (pass.length() < 5) {
        m_statusLabel->setText("Пароль має містити щонайменше 5 символів.");
        return;
    }
    if (pass != confirm) {
        m_statusLabel->setText("Паролі не збігаються.");
        return;
    }
    if (DatabaseManager::instance().userExists(user)) {
        m_statusLabel->setText("Користувач із таким логіном вже існує.");
        return;
    }

    if (DatabaseManager::instance().registerUser(user, pass,
                                                 m_roleCombo->currentText(), fullName)) {
        m_registeredUser = user;
        accept();
    } else {
        m_statusLabel->setText("Помилка реєстрації: " +
                               DatabaseManager::instance().lastError());
    }
}
