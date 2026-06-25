#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H

#include <QDialog>

class QLineEdit;
class QPushButton;
class QCheckBox;
class QLabel;

// Форма №1: вікно авторизації користувача.
class LoginWindow : public QDialog
{
    Q_OBJECT
public:
    explicit LoginWindow(QWidget *parent = nullptr);

    QString authenticatedRole() const { return m_role; }
    QString authenticatedUser() const { return m_user; }

private slots:
    void onLoginClicked();
    void onRegisterClicked();
    void onTogglePassword(bool show);

private:
    QLineEdit *m_userEdit;
    QLineEdit *m_passEdit;
    QCheckBox *m_showPass;
    QPushButton *m_loginBtn;
    QPushButton *m_registerBtn;
    QLabel *m_statusLabel;

    QString m_role;
    QString m_user;
};

#endif // LOGINWINDOW_H
