#include "settingsdialog.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QRadioButton>
#include <QComboBox>
#include <QSpinBox>
#include <QCheckBox>
#include <QPushButton>
#include <QLabel>
#include <QColorDialog>
#include <QFontDatabase>
#include <QSettings>
#include <QMessageBox>

SettingsDialog::SettingsDialog(QWidget *parent)
    : QDialog(parent), m_accentColor(QColor("#2980b9"))
{
    setWindowTitle("Налаштування");
    setMinimumWidth(380);

    // --- Група "Тема" з перемикачами (QRadioButton) ---
    QGroupBox *themeBox = new QGroupBox("Тема оформлення", this);
    m_lightRadio = new QRadioButton("Світла", themeBox);
    m_darkRadio = new QRadioButton("Темна", themeBox);
    QVBoxLayout *themeLay = new QVBoxLayout(themeBox);
    themeLay->addWidget(m_lightRadio);
    themeLay->addWidget(m_darkRadio);

    // --- Група "Шрифт" ---
    QGroupBox *fontBox = new QGroupBox("Шрифт інтерфейсу", this);
    m_fontCombo = new QComboBox(fontBox);
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    m_fontCombo->addItems(QFontDatabase::families());
#else
    QFontDatabase fdb;
    m_fontCombo->addItems(fdb.families());
#endif
    m_fontSize = new QSpinBox(fontBox);
    m_fontSize->setRange(8, 24);
    m_fontSize->setSuffix(" пт");
    QFormLayout *fontLay = new QFormLayout(fontBox);
    fontLay->addRow("Гарнітура:", m_fontCombo);
    fontLay->addRow("Розмір:", m_fontSize);

    // --- Група "Інше" ---
    QGroupBox *otherBox = new QGroupBox("Додатково", this);
    m_confirmDelete = new QCheckBox("Підтверджувати видалення записів", otherBox);
    m_colorBtn = new QPushButton("Обрати акцентний колір…", otherBox);
    m_colorPreview = new QLabel(otherBox);
    m_colorPreview->setFixedSize(40, 20);
    m_colorPreview->setAutoFillBackground(true);
    QHBoxLayout *colorRow = new QHBoxLayout;
    colorRow->addWidget(m_colorBtn);
    colorRow->addWidget(m_colorPreview);
    colorRow->addStretch();
    QVBoxLayout *otherLay = new QVBoxLayout(otherBox);
    otherLay->addWidget(m_confirmDelete);
    otherLay->addLayout(colorRow);

    // --- Кнопки ---
    QPushButton *applyBtn = new QPushButton("Зберегти", this);
    QPushButton *resetBtn = new QPushButton("За замовчуванням", this);
    QPushButton *cancelBtn = new QPushButton("Скасувати", this);
    QHBoxLayout *btns = new QHBoxLayout;
    btns->addWidget(resetBtn);
    btns->addStretch();
    btns->addWidget(applyBtn);
    btns->addWidget(cancelBtn);

    QVBoxLayout *root = new QVBoxLayout(this);
    root->addWidget(themeBox);
    root->addWidget(fontBox);
    root->addWidget(otherBox);
    QLabel *hint = new QLabel("Зміни застосуються після перезапуску застосунку.", this);
    hint->setStyleSheet("color: #7f8c8d;");
    root->addWidget(hint);
    root->addLayout(btns);

    connect(m_colorBtn, &QPushButton::clicked, this, &SettingsDialog::onChooseColor);
    connect(applyBtn, &QPushButton::clicked, this, &SettingsDialog::onApply);
    connect(resetBtn, &QPushButton::clicked, this, &SettingsDialog::onResetDefaults);
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);

    loadSettings();
}

void SettingsDialog::loadSettings()
{
    QSettings s("InsuranceCo", "StrahovaCompany");
    QString theme = s.value("ui/theme", "light").toString();
    m_darkRadio->setChecked(theme == "dark");
    m_lightRadio->setChecked(theme != "dark");

    QString family = s.value("ui/fontFamily", "Segoe UI").toString();
    int idx = m_fontCombo->findText(family);
    if (idx >= 0) m_fontCombo->setCurrentIndex(idx);
    m_fontSize->setValue(s.value("ui/fontSize", 10).toInt());

    m_confirmDelete->setChecked(s.value("ui/confirmDelete", true).toBool());
    m_accentColor = QColor(s.value("ui/accentColor", "#2980b9").toString());
    m_colorPreview->setStyleSheet(
        QString("background-color: %1; border: 1px solid #888;").arg(m_accentColor.name()));
}

void SettingsDialog::onChooseColor()
{
    QColor c = QColorDialog::getColor(m_accentColor, this, "Акцентний колір");
    if (c.isValid()) {
        m_accentColor = c;
        m_colorPreview->setStyleSheet(
            QString("background-color: %1; border: 1px solid #888;").arg(c.name()));
    }
}

void SettingsDialog::onApply()
{
    QSettings s("InsuranceCo", "StrahovaCompany");
    s.setValue("ui/theme", m_darkRadio->isChecked() ? "dark" : "light");
    s.setValue("ui/fontFamily", m_fontCombo->currentText());
    s.setValue("ui/fontSize", m_fontSize->value());
    s.setValue("ui/confirmDelete", m_confirmDelete->isChecked());
    s.setValue("ui/accentColor", m_accentColor.name());
    s.sync();
    QMessageBox::information(this, "Налаштування",
                             "Налаштування збережено. Перезапустіть застосунок "
                             "для повного застосування теми.");
    accept();
}

void SettingsDialog::onResetDefaults()
{
    m_lightRadio->setChecked(true);
    int idx = m_fontCombo->findText("Segoe UI");
    if (idx >= 0) m_fontCombo->setCurrentIndex(idx);
    m_fontSize->setValue(10);
    m_confirmDelete->setChecked(true);
    m_accentColor = QColor("#2980b9");
    m_colorPreview->setStyleSheet(
        QString("background-color: %1; border: 1px solid #888;").arg(m_accentColor.name()));
}
