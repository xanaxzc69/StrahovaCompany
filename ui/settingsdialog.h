#ifndef SETTINGSDIALOG_H
#define SETTINGSDIALOG_H

#include <QDialog>
#include <QColor>

class QRadioButton;
class QComboBox;
class QSpinBox;
class QCheckBox;
class QPushButton;
class QLabel;

// Форма налаштувань інтерфейсу. Значення зберігаються у QSettings і
// застосовуються при наступному запуску застосунку.
class SettingsDialog : public QDialog
{
    Q_OBJECT
public:
    explicit SettingsDialog(QWidget *parent = nullptr);

private slots:
    void onChooseColor();
    void onApply();
    void onResetDefaults();

private:
    void loadSettings();

    QRadioButton *m_lightRadio;
    QRadioButton *m_darkRadio;
    QComboBox *m_fontCombo;
    QSpinBox *m_fontSize;
    QCheckBox *m_confirmDelete;
    QPushButton *m_colorBtn;
    QLabel *m_colorPreview;
    QColor m_accentColor;
};

#endif // SETTINGSDIALOG_H
