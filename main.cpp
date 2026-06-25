#include <QApplication>
#include <QMessageBox>
#include <QSettings>
#include <QStandardPaths>
#include <QDir>
#include <QFont>

#include "db/databasemanager.h"
#include "ui/loginwindow.h"
#include "ui/mainwindow.h"

// Застосування збережених налаштувань інтерфейсу (тема, шрифт) із QSettings.
static void applySavedSettings(QApplication &app)
{
    QSettings settings("InsuranceCo", "StrahovaCompany");

    // Шрифт
    QString fontFamily = settings.value("ui/fontFamily", "Segoe UI").toString();
    int fontSize = settings.value("ui/fontSize", 10).toInt();
    QFont f(fontFamily, fontSize);
    app.setFont(f);

    // Тема
    QString theme = settings.value("ui/theme", "light").toString();
    if (theme == "dark") {
        app.setStyleSheet(
            "QWidget { background-color: #2b2b2b; color: #f0f0f0; }"
            "QLineEdit, QTextEdit, QSpinBox, QDoubleSpinBox, QComboBox, QDateEdit "
            "{ background-color: #3c3f41; color: #f0f0f0; border: 1px solid #555; }"
            "QTableWidget { background-color: #3c3f41; color: #f0f0f0; gridline-color: #555; }"
            "QHeaderView::section { background-color: #4e5254; color: #f0f0f0; }"
            "QPushButton { background-color: #4e5254; color: #f0f0f0; "
            "border: 1px solid #666; padding: 5px; border-radius: 4px; }"
            "QPushButton:hover { background-color: #5d6164; }"
            "QTabBar::tab { background: #3c3f41; color: #ddd; padding: 6px; }"
            "QTabBar::tab:selected { background: #4e5254; }");
    } else {
        app.setStyleSheet("");
    }
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("Страхова компанія");
    app.setOrganizationName("InsuranceCo");

    applySavedSettings(app);

    // Розташування файлу БД у каталозі даних застосунку
    QString dataDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dataDir);
    QString dbPath = dataDir + "/insurance.db";

    DatabaseManager &db = DatabaseManager::instance();
    if (!db.openDatabase(dbPath)) {
        QMessageBox::critical(nullptr, "Помилка бази даних",
                              "Не вдалося відкрити базу даних:\n" + db.lastError());
        return 1;
    }
    if (!db.initSchema()) {
        QMessageBox::critical(nullptr, "Помилка бази даних",
                              "Не вдалося створити схему БД:\n" + db.lastError());
        return 1;
    }

    // Вікно входу
    LoginWindow login;
    if (login.exec() != QDialog::Accepted)
        return 0;                       // користувач скасував вхід

    // Головне вікно з урахуванням ролі
    MainWindow w(login.authenticatedRole(), login.authenticatedUser());
    w.show();

    return app.exec();
}
