#include "loginwindow.h"
#include "registerdialog.h"
#include "../db/databasemanager.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QCheckBox>
#include <QLabel>
#include <QGroupBox>
#include <QMessageBox>
#include <QPixmap>
#include <QFont>

LoginWindow::LoginWindow(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("Вхід — Страхова компанія");
    setMinimumWidth(380);

    // Логотип (зображення). Якщо ресурс відсутній — показуємо текст.
    QLabel *logo = new QLabel(this);
    QPixmap pix(":/icons/logo.png");
    if (!pix.isNull())
        logo->setPixmap(pix.scaled(96, 96, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    else
        logo->setText("🛡");
    logo->setAlignment(Qt::AlignCenter);

    QLabel *title = new QLabel("Інформаційна система\n«Страхова компанія»", this);
    QFont tf = title->font();
    tf.setPointSize(13);
    tf.setBold(true);
    title->setFont(tf);
    title->setAlignment(Qt::AlignCenter);

    QGroupBox *box = new QGroupBox("Авторизація", this);
    m_userEdit = new QLineEdit(box);
    m_userEdit->setPlaceholderText("Імʼя користувача");
    m_userEdit->setToolTip("Введіть ваш логін (за замовчуванням: admin)");

    m_passEdit = new QLineEdit(box);
    m_passEdit->setEchoMode(QLineEdit::Password);
    m_passEdit->setPlaceholderText("Пароль");
    m_passEdit->setToolTip("Введіть ваш пароль (за замовчуванням: admin123)");

    m_showPass = new QCheckBox("Показати пароль", box);

    QFormLayout *form = new QFormLayout(box);
    form->addRow("Логін:", m_userEdit);
    form->addRow("Пароль:", m_passEdit);
    form->addRow("", m_showPass);

    m_loginBtn = new QPushButton("Увійти", this);
    m_loginBtn->setDefault(true);
    m_registerBtn = new QPushButton("Реєстрація", this);

    QHBoxLayout *btnRow = new QHBoxLayout;
    btnRow->addWidget(m_loginBtn);
    btnRow->addWidget(m_registerBtn);

    m_statusLabel = new QLabel(this);
    m_statusLabel->setStyleSheet("color: #c0392b;");
    m_statusLabel->setAlignment(Qt::AlignCenter);

    QVBoxLayout *root = new QVBoxLayout(this);
    root->addWidget(logo);
    root->addWidget(title);
    root->addWidget(box);
    root->addLayout(btnRow);
    root->addWidget(m_statusLabel);

    // Сигнали і слоти
    connect(m_loginBtn, &QPushButton::clicked, this, &LoginWindow::onLoginClicked);
    connect(m_registerBtn, &QPushButton::clicked, this, &LoginWindow::onRegisterClicked);
    connect(m_showPass, &QCheckBox::toggled, this, &LoginWindow::onTogglePassword);
    // Вхід по натисканню Enter у полі пароля
    connect(m_passEdit, &QLineEdit::returnPressed, this, &LoginWindow::onLoginClicked);
}

void LoginWindow::onTogglePassword(bool show)
{
    m_passEdit->setEchoMode(show ? QLineEdit::Normal : QLineEdit::Password);
}

void LoginWindow::onLoginClicked()
{
    const QString user = m_userEdit->text().trimmed();
    const QString pass = m_passEdit->text();

    if (user.isEmpty() || pass.isEmpty()) {
        m_statusLabel->setText("Заповніть логін і пароль.");
        return;
    }

    QString role;
    if (DatabaseManager::instance().authenticate(user, pass, role)) {
        m_role = role;
        m_user = user;
        accept();
    } else {
        m_statusLabel->setText("Невірний логін або пароль.");
        m_passEdit->clear();
        m_passEdit->setFocus();
    }
}

void LoginWindow::onRegisterClicked()
{
    RegisterDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        QMessageBox::information(this, "Реєстрація",
                                 "Користувача успішно зареєстровано. Тепер увійдіть.");
        m_userEdit->setText(dlg.registeredUsername());
        m_passEdit->setFocus();
    }
}
