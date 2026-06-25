#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>

class QTabWidget;
class QTableWidget;
class QLineEdit;
class QListWidget;
class QProgressBar;
class QLabel;
class QAction;
class QPoint;

// Головне вікно застосунку.
class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(const QString &role, const QString &user, QWidget *parent = nullptr);

private slots:
    // CRUD
    void onAddClient();
    void onEditClient();
    void onDeleteClient();
    void onAddPolicy();
    void onDeletePolicy();
    void onAddClaim();
    void onDeleteClaim();

    // Дані
    void refreshAll();
    void refreshClients();
    void refreshPolicies();
    void refreshClaims();
    void refreshStats();

    // Живий пошук
    void filterTable(QTableWidget *table, const QString &text);

    // Імпорт / експорт / звіт
    void onExportClientsCsv();
    void onImportClientsCsv();
    void onGenerateReport();

    // Інше
    void onSettings();
    void onAbout();
    void showClientsContextMenu(const QPoint &pos);

private:
    void setupMenus();
    void setupToolbar();
    void setupTabs();
    void applyRolePermissions();
    void logActivity(const QString &message);
    int selectedId(QTableWidget *table) const;   // id з 1-го стовпця обраного рядка

    QString m_role;
    QString m_user;

    QTabWidget *m_tabs;

    QTableWidget *m_clientsTable;
    QTableWidget *m_policiesTable;
    QTableWidget *m_claimsTable;
    QLineEdit *m_clientsSearch;
    QLineEdit *m_policiesSearch;
    QLineEdit *m_claimsSearch;

    QListWidget *m_logList;
    QProgressBar *m_clientsBar;
    QProgressBar *m_policiesBar;
    QProgressBar *m_claimsBar;
    QLabel *m_statTotalPremium;

    // Дії, що можуть вимикатися залежно від ролі
    QAction *m_actAddClient;
    QAction *m_actAddPolicy;
    QAction *m_actAddClaim;
    QAction *m_actImport;

    QLabel *m_userLabel;
};

#endif // MAINWINDOW_H
