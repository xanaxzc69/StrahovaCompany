#ifndef CLAIMDIALOG_H
#define CLAIMDIALOG_H

#include <QDialog>

class QComboBox;
class QDateEdit;
class QTextEdit;
class QDoubleSpinBox;
class QLabel;

// Форма реєстрації страхового випадку.
class ClaimDialog : public QDialog
{
    Q_OBJECT
public:
    explicit ClaimDialog(QWidget *parent = nullptr);

private slots:
    void onSave();

private:
    void populatePolicies();

    QComboBox *m_policyCombo;
    QDateEdit *m_date;
    QTextEdit *m_description;
    QDoubleSpinBox *m_amount;
    QComboBox *m_status;
    QLabel *m_statusLabel;
};

#endif // CLAIMDIALOG_H
