#ifndef CLIENTDIALOG_H
#define CLIENTDIALOG_H

#include <QDialog>

class QLineEdit;
class QDateEdit;
class QLabel;

// Форма додавання / редагування клієнта.
class ClientDialog : public QDialog
{
    Q_OBJECT
public:
    explicit ClientDialog(QWidget *parent = nullptr);

    // Заповнення полів для режиму редагування
    void setClientData(int id, const QString &fullName, const QString &phone,
                       const QString &email, const QString &passport,
                       const QString &address, const QString &birthDate);

private slots:
    void onSave();

private:
    int m_editId;                 // -1 => режим додавання

    QLineEdit *m_fullName;
    QLineEdit *m_phone;
    QLineEdit *m_email;
    QLineEdit *m_passport;
    QLineEdit *m_address;
    QDateEdit *m_birthDate;
    QLabel *m_status;
};

#endif // CLIENTDIALOG_H
