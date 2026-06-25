#include "aboutdialog.h"

#include <QVBoxLayout>
#include <QLabel>
#include <QTextEdit>
#include <QPushButton>
#include <QPixmap>
#include <QFont>

AboutDialog::AboutDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("Про застосунок");
    setMinimumSize(420, 360);

    QLabel *logo = new QLabel(this);
    QPixmap pix(":/icons/logo.png");
    if (!pix.isNull())
        logo->setPixmap(pix.scaled(80, 80, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    else
        logo->setText("🛡");
    logo->setAlignment(Qt::AlignCenter);

    QLabel *title = new QLabel("Інформаційна система «Страхова компанія»", this);
    QFont tf = title->font();
    tf.setBold(true);
    tf.setPointSize(12);
    title->setFont(tf);
    title->setAlignment(Qt::AlignCenter);
    title->setWordWrap(true);

    QTextEdit *info = new QTextEdit(this);
    info->setReadOnly(true);
    info->setHtml(
        "<p align='center'><b>Версія 1.0</b></p>"
        "<p>Застосунок призначений для автоматизації діяльності страхової "
        "компанії: ведення обліку клієнтів, оформлення страхових полісів "
        "(авто, медичне, майнове, страхування життя), реєстрації страхових "
        "випадків та формування звітності.</p>"
        "<p><b>Можливості:</b></p>"
        "<ul>"
        "<li>реєстрація та авторизація користувачів, розмежування прав;</li>"
        "<li>CRUD-операції над клієнтами, полісами та страховими випадками;</li>"
        "<li>живий пошук і фільтрація даних;</li>"
        "<li>автоматичний розрахунок страхової премії;</li>"
        "<li>експорт та імпорт даних у форматі CSV;</li>"
        "<li>формування звітів та налаштування інтерфейсу.</li>"
        "</ul>"
        "<p><b>Технології:</b> C++, Qt, SQLite.</p>"
        "<p align='center'>Обчислювальна практика, 2026 р.</p>");

    QPushButton *closeBtn = new QPushButton("Закрити", this);
    closeBtn->setMaximumWidth(120);

    QVBoxLayout *root = new QVBoxLayout(this);
    root->addWidget(logo);
    root->addWidget(title);
    root->addWidget(info);
    root->addWidget(closeBtn, 0, Qt::AlignCenter);

    connect(closeBtn, &QPushButton::clicked, this, &QDialog::accept);
}
