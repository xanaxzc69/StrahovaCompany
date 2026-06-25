#ifndef REGISTERDIALOG_H
#define REGISTERDIALOG_H

#include <QDialog>

class QLineEdit;
class QComboBox;
class QLabel;

// Форма №2: реєстрація нового користувача (з вибором ролі).
class RegisterDialog : public QDialog
{
    Q_OBJECT
public:
    explicit RegisterDialog(QWidget *parent = nullptr);
    QString registeredUsername() const { return m_registeredUser; }

private slots:
    void onRegister();

private:
    QLineEdit *m_userEdit;
    QLineEdit *m_passEdit;
    QLineEdit *m_passConfirmEdit;
    QLineEdit *m_fullNameEdit;
    QComboBox *m_roleCombo;
    QLabel *m_statusLabel;
    QString m_registeredUser;
};

#endif // REGISTERDIALOG_H
