#include "mainwindow.h"
#include "clientdialog.h"
#include "policydialog.h"
#include "claimdialog.h"
#include "aboutdialog.h"
#include "settingsdialog.h"
#include "../db/databasemanager.h"

#include <QTabWidget>
#include <QTableWidget>
#include <QHeaderView>
#include <QLineEdit>
#include <QListWidget>
#include <QProgressBar>
#include <QLabel>
#include <QPushButton>
#include <QToolBar>
#include <QToolButton>
#include <QMenuBar>
#include <QMenu>
#include <QStatusBar>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QFrame>
#include <QMessageBox>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QSqlQuery>
#include <QDateTime>
#include <QApplication>
#include <QDialog>
#include <QTextEdit>
#include <QColor>
#include <QFont>
#include <QPoint>
#include <QStringList>

MainWindow::MainWindow(const QString &role, const QString &user, QWidget *parent)
    : QMainWindow(parent), m_role(role), m_user(user)
{
    setWindowTitle(QString("Страхова компанія — %1 [%2]").arg(user, role));
    resize(980, 640);

    setupTabs();
    setupMenus();
    setupToolbar();

    // Статус-бар із підказками та інформацією про користувача
    m_userLabel = new QLabel(QString("Користувач: %1  |  Роль: %2").arg(user, role), this);
    statusBar()->addPermanentWidget(m_userLabel);
    statusBar()->showMessage("Готово");

    // Оновлення таблиць при будь-яких змінах у БД (сигнал-слот)
    connect(&DatabaseManager::instance(), &DatabaseManager::databaseChanged,
            this, &MainWindow::refreshAll);

    applyRolePermissions();
    refreshAll();
    logActivity(QString("Вхід виконано користувачем «%1» (%2)").arg(user, role));
}

// ---------------------------------------------------------------------------
//  Побудова вкладок із таблицями та пошуком
// ---------------------------------------------------------------------------
void MainWindow::setupTabs()
{
    m_tabs = new QTabWidget(this);
    setCentralWidget(m_tabs);

    // ---------- Вкладка "Клієнти" ----------
    {
        QWidget *page = new QWidget;
        QVBoxLayout *lay = new QVBoxLayout(page);

        QHBoxLayout *top = new QHBoxLayout;
        top->addWidget(new QLabel("Пошук:"));
        m_clientsSearch = new QLineEdit(page);
        m_clientsSearch->setPlaceholderText("Живий пошук за будь-яким полем…");
        m_clientsSearch->setClearButtonEnabled(true);
        top->addWidget(m_clientsSearch);
        lay->addLayout(top);

        m_clientsTable = new QTableWidget(page);
        m_clientsTable->setColumnCount(7);
        m_clientsTable->setHorizontalHeaderLabels(
            {"ID", "ПІБ", "Телефон", "E-mail", "Паспорт/ІПН", "Адреса", "Дата народж."});
        m_clientsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
        m_clientsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
        m_clientsTable->horizontalHeader()->setStretchLastSection(true);
        m_clientsTable->setContextMenuPolicy(Qt::CustomContextMenu);
        lay->addWidget(m_clientsTable);

        QHBoxLayout *btns = new QHBoxLayout;
        QPushButton *addBtn = new QPushButton("Додати");
        addBtn->setProperty("perm", "modify");
        QPushButton *editBtn = new QPushButton("Редагувати");
        editBtn->setProperty("perm", "modify");
        QPushButton *delBtn = new QPushButton("Видалити");
        delBtn->setProperty("perm", "delete");
        btns->addWidget(addBtn);
        btns->addWidget(editBtn);
        btns->addWidget(delBtn);
        btns->addStretch();
        lay->addLayout(btns);

        connect(addBtn, &QPushButton::clicked, this, &MainWindow::onAddClient);
        connect(editBtn, &QPushButton::clicked, this, &MainWindow::onEditClient);
        connect(delBtn, &QPushButton::clicked, this, &MainWindow::onDeleteClient);
        connect(m_clientsSearch, &QLineEdit::textChanged, this,
                [this](const QString &t){ filterTable(m_clientsTable, t); });
        connect(m_clientsTable, &QTableWidget::customContextMenuRequested,
                this, &MainWindow::showClientsContextMenu);
        connect(m_clientsTable, &QTableWidget::cellDoubleClicked,
                this, [this](int, int){ onEditClient(); });

        m_tabs->addTab(page, "Клієнти");
    }

    // ---------- Вкладка "Поліси" ----------
    {
        QWidget *page = new QWidget;
        QVBoxLayout *lay = new QVBoxLayout(page);

        QHBoxLayout *top = new QHBoxLayout;
        top->addWidget(new QLabel("Пошук:"));
        m_policiesSearch = new QLineEdit(page);
        m_policiesSearch->setPlaceholderText("Живий пошук за номером, клієнтом, видом…");
        m_policiesSearch->setClearButtonEnabled(true);
        top->addWidget(m_policiesSearch);
        lay->addLayout(top);

        m_policiesTable = new QTableWidget(page);
        m_policiesTable->setColumnCount(8);
        m_policiesTable->setHorizontalHeaderLabels(
            {"ID", "Номер", "Клієнт", "Вид страхування", "Початок", "Кінець",
             "Страхова сума", "Премія"});
        m_policiesTable->setSelectionBehavior(QAbstractItemView::SelectRows);
        m_policiesTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
        m_policiesTable->horizontalHeader()->setStretchLastSection(true);
        lay->addWidget(m_policiesTable);

        QHBoxLayout *btns = new QHBoxLayout;
        QPushButton *addBtn = new QPushButton("Оформити поліс");
        addBtn->setProperty("perm", "modify");
        QPushButton *delBtn = new QPushButton("Видалити");
        delBtn->setProperty("perm", "delete");
        btns->addWidget(addBtn);
        btns->addWidget(delBtn);
        btns->addStretch();
        lay->addLayout(btns);

        connect(addBtn, &QPushButton::clicked, this, &MainWindow::onAddPolicy);
        connect(delBtn, &QPushButton::clicked, this, &MainWindow::onDeletePolicy);
        connect(m_policiesSearch, &QLineEdit::textChanged, this,
                [this](const QString &t){ filterTable(m_policiesTable, t); });

        m_tabs->addTab(page, "Поліси");
    }

    // ---------- Вкладка "Страхові випадки" ----------
    {
        QWidget *page = new QWidget;
        QVBoxLayout *lay = new QVBoxLayout(page);

        QHBoxLayout *top = new QHBoxLayout;
        top->addWidget(new QLabel("Пошук:"));
        m_claimsSearch = new QLineEdit(page);
        m_claimsSearch->setPlaceholderText("Живий пошук за описом, статусом…");
        m_claimsSearch->setClearButtonEnabled(true);
        top->addWidget(m_claimsSearch);
        lay->addLayout(top);

        m_claimsTable = new QTableWidget(page);
        m_claimsTable->setColumnCount(6);
        m_claimsTable->setHorizontalHeaderLabels(
            {"ID", "Поліс", "Дата", "Опис", "Сума збитку", "Статус"});
        m_claimsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
        m_claimsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
        m_claimsTable->horizontalHeader()->setStretchLastSection(true);
        lay->addWidget(m_claimsTable);

        QHBoxLayout *btns = new QHBoxLayout;
        QPushButton *addBtn = new QPushButton("Зареєструвати випадок");
        addBtn->setProperty("perm", "modify");
        QPushButton *delBtn = new QPushButton("Видалити");
        delBtn->setProperty("perm", "delete");
        btns->addWidget(addBtn);
        btns->addWidget(delBtn);
        btns->addStretch();
        lay->addLayout(btns);

        connect(addBtn, &QPushButton::clicked, this, &MainWindow::onAddClaim);
        connect(delBtn, &QPushButton::clicked, this, &MainWindow::onDeleteClaim);
        connect(m_claimsSearch, &QLineEdit::textChanged, this,
                [this](const QString &t){ filterTable(m_claimsTable, t); });

        m_tabs->addTab(page, "Страхові випадки");
    }

    // ---------- Вкладка "Статистика" ----------
    {
        QWidget *page = new QWidget;
        QVBoxLayout *lay = new QVBoxLayout(page);

        QGroupBox *box = new QGroupBox("Зведена статистика", page);
        QFormLayout *form = new QFormLayout(box);
        m_clientsBar = new QProgressBar(box);
        m_clientsBar->setRange(0, 50);
        m_clientsBar->setFormat("Клієнтів: %v");
        m_policiesBar = new QProgressBar(box);
        m_policiesBar->setRange(0, 50);
        m_policiesBar->setFormat("Полісів: %v");
        m_claimsBar = new QProgressBar(box);
        m_claimsBar->setRange(0, 50);
        m_claimsBar->setFormat("Випадків: %v");
        form->addRow("Клієнти:", m_clientsBar);
        form->addRow("Поліси:", m_policiesBar);
        form->addRow("Випадки:", m_claimsBar);

        m_statTotalPremium = new QLabel("Сумарна премія за полісами: 0.00 грн", box);
        QFont sf = m_statTotalPremium->font();
        sf.setBold(true);
        m_statTotalPremium->setFont(sf);
        form->addRow(m_statTotalPremium);

        lay->addWidget(box);

        QFrame *line = new QFrame(page);
        line->setFrameShape(QFrame::HLine);
        line->setFrameShadow(QFrame::Sunken);
        lay->addWidget(line);

        lay->addWidget(new QLabel("Журнал дій:", page));
        m_logList = new QListWidget(page);
        lay->addWidget(m_logList);

        m_tabs->addTab(page, "Статистика");
    }
}

// ---------------------------------------------------------------------------
//  Меню
// ---------------------------------------------------------------------------
void MainWindow::setupMenus()
{
    QMenu *fileMenu = menuBar()->addMenu("&Файл");
    m_actImport = fileMenu->addAction("Імпорт клієнтів із CSV…");
    QAction *actExport = fileMenu->addAction("Експорт клієнтів у CSV…");
    QAction *actReport = fileMenu->addAction("Сформувати звіт…");
    fileMenu->addSeparator();
    QAction *actExit = fileMenu->addAction("Вихід");

    QMenu *dataMenu = menuBar()->addMenu("&Дані");
    m_actAddClient = dataMenu->addAction("Додати клієнта");
    m_actAddPolicy = dataMenu->addAction("Оформити поліс");
    m_actAddClaim = dataMenu->addAction("Зареєструвати страховий випадок");
    dataMenu->addSeparator();
    QAction *actRefresh = dataMenu->addAction("Оновити дані");

    QMenu *viewMenu = menuBar()->addMenu("&Вигляд");
    QAction *actSettings = viewMenu->addAction("Налаштування…");

    QMenu *helpMenu = menuBar()->addMenu("&Довідка");
    QAction *actAbout = helpMenu->addAction("Про застосунок");

    connect(m_actImport, &QAction::triggered, this, &MainWindow::onImportClientsCsv);
    connect(actExport, &QAction::triggered, this, &MainWindow::onExportClientsCsv);
    connect(actReport, &QAction::triggered, this, &MainWindow::onGenerateReport);
    connect(actExit, &QAction::triggered, this, &QWidget::close);
    connect(m_actAddClient, &QAction::triggered, this, &MainWindow::onAddClient);
    connect(m_actAddPolicy, &QAction::triggered, this, &MainWindow::onAddPolicy);
    connect(m_actAddClaim, &QAction::triggered, this, &MainWindow::onAddClaim);
    connect(actRefresh, &QAction::triggered, this, &MainWindow::refreshAll);
    connect(actSettings, &QAction::triggered, this, &MainWindow::onSettings);
    connect(actAbout, &QAction::triggered, this, &MainWindow::onAbout);
}

// ---------------------------------------------------------------------------
//  Панель інструментів (QToolBar + QToolButton + QMenu)
// ---------------------------------------------------------------------------
void MainWindow::setupToolbar()
{
    QToolBar *tb = addToolBar("Основна панель");
    tb->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);

    // Кнопка з випадаючим меню "Додати"
    QToolButton *addButton = new QToolButton(this);
    addButton->setText("Додати ▾");
    addButton->setPopupMode(QToolButton::InstantPopup);
    QMenu *addMenu = new QMenu(addButton);
    addMenu->addAction(m_actAddClient);
    addMenu->addAction(m_actAddPolicy);
    addMenu->addAction(m_actAddClaim);
    addButton->setMenu(addMenu);
    tb->addWidget(addButton);

    tb->addSeparator();
    QAction *tbRefresh = tb->addAction("Оновити");
    QAction *tbReport = tb->addAction("Звіт");
    QAction *tbSettings = tb->addAction("Налаштування");

    connect(tbRefresh, &QAction::triggered, this, &MainWindow::refreshAll);
    connect(tbReport, &QAction::triggered, this, &MainWindow::onGenerateReport);
    connect(tbSettings, &QAction::triggered, this, &MainWindow::onSettings);
}

// ---------------------------------------------------------------------------
//  Розмежування прав за ролями
// ---------------------------------------------------------------------------
void MainWindow::applyRolePermissions()
{
    const bool canModify = (m_role == "Адміністратор" || m_role == "Страховий агент");
    const bool canDelete = (m_role == "Адміністратор");

    m_actAddClient->setEnabled(canModify);
    m_actAddPolicy->setEnabled(canModify);
    m_actAddClaim->setEnabled(canModify);
    m_actImport->setEnabled(canModify);

    // Кнопки на вкладках за властивістю "perm"
    const QList<QPushButton*> buttons = findChildren<QPushButton*>();
    for (QPushButton *b : buttons) {
        const QString perm = b->property("perm").toString();
        if (perm == "modify") b->setEnabled(canModify);
        else if (perm == "delete") b->setEnabled(canDelete);
    }

    if (!canModify)
        statusBar()->showMessage("Режим перегляду: у вас немає прав на редагування даних");
}

// ---------------------------------------------------------------------------
//  Допоміжні
// ---------------------------------------------------------------------------
int MainWindow::selectedId(QTableWidget *table) const
{
    int row = table->currentRow();
    if (row < 0 || !table->item(row, 0))
        return -1;
    return table->item(row, 0)->text().toInt();
}

void MainWindow::logActivity(const QString &message)
{
    const QString line = QDateTime::currentDateTime().toString("HH:mm:ss") + "  " + message;
    if (m_logList)
        m_logList->insertItem(0, line);
}

// ---------------------------------------------------------------------------
//  Оновлення даних
// ---------------------------------------------------------------------------
void MainWindow::refreshAll()
{
    refreshClients();
    refreshPolicies();
    refreshClaims();
    refreshStats();
}

void MainWindow::refreshClients()
{
    m_clientsTable->setRowCount(0);
    QSqlQuery q(DatabaseManager::instance().database());
    if (!q.exec("SELECT id, full_name, phone, email, passport, address, birth_date "
                "FROM clients ORDER BY full_name"))
        return;
    while (q.next()) {
        int row = m_clientsTable->rowCount();
        m_clientsTable->insertRow(row);
        for (int c = 0; c < 7; ++c)
            m_clientsTable->setItem(row, c,
                new QTableWidgetItem(q.value(c).toString()));
    }
    filterTable(m_clientsTable, m_clientsSearch->text());
}

void MainWindow::refreshPolicies()
{
    m_policiesTable->setRowCount(0);
    QSqlQuery q(DatabaseManager::instance().database());
    // Обʼєднання з таблицею клієнтів для відображення ПІБ
    if (!q.exec("SELECT p.id, p.policy_number, "
                "COALESCE(c.full_name,'—'), p.type, p.start_date, p.end_date, "
                "p.insured_sum, p.premium "
                "FROM policies p LEFT JOIN clients c ON p.client_id = c.id "
                "ORDER BY p.id DESC"))
        return;
    while (q.next()) {
        int row = m_policiesTable->rowCount();
        m_policiesTable->insertRow(row);
        m_policiesTable->setItem(row, 0, new QTableWidgetItem(q.value(0).toString()));
        m_policiesTable->setItem(row, 1, new QTableWidgetItem(q.value(1).toString()));
        m_policiesTable->setItem(row, 2, new QTableWidgetItem(q.value(2).toString()));
        m_policiesTable->setItem(row, 3, new QTableWidgetItem(q.value(3).toString()));
        m_policiesTable->setItem(row, 4, new QTableWidgetItem(q.value(4).toString()));
        m_policiesTable->setItem(row, 5, new QTableWidgetItem(q.value(5).toString()));
        m_policiesTable->setItem(row, 6, new QTableWidgetItem(
            QString::number(q.value(6).toDouble(), 'f', 2)));
        m_policiesTable->setItem(row, 7, new QTableWidgetItem(
            QString::number(q.value(7).toDouble(), 'f', 2)));
    }
    filterTable(m_policiesTable, m_policiesSearch->text());
}

void MainWindow::refreshClaims()
{
    m_claimsTable->setRowCount(0);
    QSqlQuery q(DatabaseManager::instance().database());
    if (!q.exec("SELECT cl.id, p.policy_number, cl.claim_date, cl.description, "
                "cl.amount, cl.status "
                "FROM claims cl LEFT JOIN policies p ON cl.policy_id = p.id "
                "ORDER BY cl.id DESC"))
        return;
    while (q.next()) {
        int row = m_claimsTable->rowCount();
        m_claimsTable->insertRow(row);
        m_claimsTable->setItem(row, 0, new QTableWidgetItem(q.value(0).toString()));
        m_claimsTable->setItem(row, 1, new QTableWidgetItem(q.value(1).toString()));
        m_claimsTable->setItem(row, 2, new QTableWidgetItem(q.value(2).toString()));
        m_claimsTable->setItem(row, 3, new QTableWidgetItem(q.value(3).toString()));
        m_claimsTable->setItem(row, 4, new QTableWidgetItem(
            QString::number(q.value(4).toDouble(), 'f', 2)));
        QTableWidgetItem *statusItem = new QTableWidgetItem(q.value(5).toString());
        // Кольорове кодування статусу
        const QString st = q.value(5).toString();
        if (st == "Виплачено") statusItem->setForeground(QColor("#27ae60"));
        else if (st == "Відмовлено") statusItem->setForeground(QColor("#c0392b"));
        else if (st == "На розгляді") statusItem->setForeground(QColor("#e67e22"));
        m_claimsTable->setItem(row, 5, statusItem);
    }
    filterTable(m_claimsTable, m_claimsSearch->text());
}

void MainWindow::refreshStats()
{
    DatabaseManager &db = DatabaseManager::instance();
    m_clientsBar->setValue(db.countRows("clients"));
    m_policiesBar->setValue(db.countRows("policies"));
    m_claimsBar->setValue(db.countRows("claims"));

    QSqlQuery q(db.database());
    double total = 0.0;
    if (q.exec("SELECT COALESCE(SUM(premium),0) FROM policies") && q.next())
        total = q.value(0).toDouble();
    m_statTotalPremium->setText(
        QString("Сумарна премія за полісами: %L1 грн").arg(total, 0, 'f', 2));
}

// ---------------------------------------------------------------------------
//  Живий пошук (фільтрація рядків таблиці)
// ---------------------------------------------------------------------------
void MainWindow::filterTable(QTableWidget *table, const QString &text)
{
    const QString needle = text.trimmed().toLower();
    for (int r = 0; r < table->rowCount(); ++r) {
        bool match = needle.isEmpty();
        for (int c = 0; c < table->columnCount() && !match; ++c) {
            QTableWidgetItem *it = table->item(r, c);
            if (it && it->text().toLower().contains(needle))
                match = true;
        }
        table->setRowHidden(r, !match);
    }
}

// ---------------------------------------------------------------------------
//  CRUD: клієнти
// ---------------------------------------------------------------------------
void MainWindow::onAddClient()
{
    ClientDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        logActivity("Додано нового клієнта");
        statusBar()->showMessage("Клієнта додано", 3000);
    }
}

void MainWindow::onEditClient()
{
    int id = selectedId(m_clientsTable);
    if (id < 0) {
        QMessageBox::information(this, "Редагування", "Оберіть клієнта у таблиці.");
        return;
    }
    if (m_role == "Користувач") {
        QMessageBox::warning(this, "Доступ заборонено",
                             "У вас немає прав на редагування.");
        return;
    }
    int row = m_clientsTable->currentRow();
    ClientDialog dlg(this);
    dlg.setClientData(id,
        m_clientsTable->item(row, 1)->text(),
        m_clientsTable->item(row, 2)->text(),
        m_clientsTable->item(row, 3)->text(),
        m_clientsTable->item(row, 4)->text(),
        m_clientsTable->item(row, 5)->text(),
        m_clientsTable->item(row, 6)->text());
    if (dlg.exec() == QDialog::Accepted) {
        logActivity(QString("Відредаговано клієнта (ID %1)").arg(id));
        statusBar()->showMessage("Дані клієнта оновлено", 3000);
    }
}

void MainWindow::onDeleteClient()
{
    int id = selectedId(m_clientsTable);
    if (id < 0) {
        QMessageBox::information(this, "Видалення", "Оберіть клієнта у таблиці.");
        return;
    }
    if (QMessageBox::question(this, "Підтвердження",
            "Видалити обраного клієнта разом з його полісами?")
            != QMessageBox::Yes)
        return;
    if (DatabaseManager::instance().deleteClient(id)) {
        logActivity(QString("Видалено клієнта (ID %1)").arg(id));
        statusBar()->showMessage("Клієнта видалено", 3000);
    } else {
        QMessageBox::critical(this, "Помилка",
            "Не вдалося видалити: " + DatabaseManager::instance().lastError());
    }
}

void MainWindow::showClientsContextMenu(const QPoint &pos)
{
    QMenu menu(this);
    QAction *editAct = menu.addAction("Редагувати");
    QAction *delAct = menu.addAction("Видалити");
    editAct->setEnabled(m_role != "Користувач");
    delAct->setEnabled(m_role == "Адміністратор");
    QAction *chosen = menu.exec(m_clientsTable->viewport()->mapToGlobal(pos));
    if (chosen == editAct) onEditClient();
    else if (chosen == delAct) onDeleteClient();
}

// ---------------------------------------------------------------------------
//  CRUD: поліси
// ---------------------------------------------------------------------------
void MainWindow::onAddPolicy()
{
    if (DatabaseManager::instance().countRows("clients") == 0) {
        QMessageBox::information(this, "Оформлення полісу",
                                 "Спершу додайте хоча б одного клієнта.");
        return;
    }
    PolicyDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        logActivity("Оформлено новий страховий поліс");
        statusBar()->showMessage("Поліс оформлено", 3000);
    }
}

void MainWindow::onDeletePolicy()
{
    int id = selectedId(m_policiesTable);
    if (id < 0) {
        QMessageBox::information(this, "Видалення", "Оберіть поліс у таблиці.");
        return;
    }
    if (QMessageBox::question(this, "Підтвердження", "Видалити обраний поліс?")
            != QMessageBox::Yes)
        return;
    if (DatabaseManager::instance().deletePolicy(id)) {
        logActivity(QString("Видалено поліс (ID %1)").arg(id));
        statusBar()->showMessage("Поліс видалено", 3000);
    }
}

// ---------------------------------------------------------------------------
//  CRUD: страхові випадки
// ---------------------------------------------------------------------------
void MainWindow::onAddClaim()
{
    if (DatabaseManager::instance().countRows("policies") == 0) {
        QMessageBox::information(this, "Страховий випадок",
                                 "Спершу оформіть хоча б один поліс.");
        return;
    }
    ClaimDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        logActivity("Зареєстровано страховий випадок");
        statusBar()->showMessage("Випадок зареєстровано", 3000);
    }
}

void MainWindow::onDeleteClaim()
{
    int id = selectedId(m_claimsTable);
    if (id < 0) {
        QMessageBox::information(this, "Видалення", "Оберіть запис у таблиці.");
        return;
    }
    if (QMessageBox::question(this, "Підтвердження", "Видалити обраний запис?")
            != QMessageBox::Yes)
        return;
    if (DatabaseManager::instance().deleteClaim(id)) {
        logActivity(QString("Видалено страховий випадок (ID %1)").arg(id));
        statusBar()->showMessage("Запис видалено", 3000);
    }
}

// ---------------------------------------------------------------------------
//  Експорт / імпорт CSV
// ---------------------------------------------------------------------------
void MainWindow::onExportClientsCsv()
{
    QString path = QFileDialog::getSaveFileName(this, "Експорт клієнтів",
                                                "clients.csv", "CSV-файли (*.csv)");
    if (path.isEmpty())
        return;

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Помилка", "Не вдалося відкрити файл для запису.");
        return;
    }
    QTextStream out(&file);
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    out.setEncoding(QStringConverter::Utf8);
#else
    out.setCodec("UTF-8");
#endif
    out << "ПІБ;Телефон;E-mail;Паспорт;Адреса;ДатаНародження\n";

    QSqlQuery q(DatabaseManager::instance().database());
    q.exec("SELECT full_name, phone, email, passport, address, birth_date FROM clients");
    int n = 0;
    while (q.next()) {
        QStringList fields;
        for (int c = 0; c < 6; ++c)
            fields << q.value(c).toString().replace(';', ',');
        out << fields.join(';') << "\n";
        ++n;
    }
    file.close();
    logActivity(QString("Експортовано %1 клієнтів у CSV").arg(n));
    QMessageBox::information(this, "Експорт",
                             QString("Експортовано записів: %1").arg(n));
}

void MainWindow::onImportClientsCsv()
{
    QString path = QFileDialog::getOpenFileName(this, "Імпорт клієнтів",
                                                QString(), "CSV-файли (*.csv *.txt)");
    if (path.isEmpty())
        return;

    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Помилка", "Не вдалося відкрити файл.");
        return;
    }
    QTextStream in(&file);
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    in.setEncoding(QStringConverter::Utf8);
#else
    in.setCodec("UTF-8");
#endif

    int imported = 0, lineNo = 0;
    DatabaseManager &db = DatabaseManager::instance();
    while (!in.atEnd()) {
        const QString line = in.readLine();
        ++lineNo;
        if (lineNo == 1 && line.contains("ПІБ"))   // пропускаємо заголовок
            continue;
        if (line.trimmed().isEmpty())
            continue;
        const QStringList f = line.split(';');
        if (f.isEmpty() || f.at(0).trimmed().isEmpty())
            continue;
        db.addClient(f.value(0).trimmed(), f.value(1).trimmed(), f.value(2).trimmed(),
                     f.value(3).trimmed(), f.value(4).trimmed(), f.value(5).trimmed());
        ++imported;
    }
    file.close();
    logActivity(QString("Імпортовано %1 клієнтів із CSV").arg(imported));
    QMessageBox::information(this, "Імпорт",
                             QString("Імпортовано записів: %1").arg(imported));
}

// ---------------------------------------------------------------------------
//  Формування звіту
// ---------------------------------------------------------------------------
void MainWindow::onGenerateReport()
{
    DatabaseManager &db = DatabaseManager::instance();
    QSqlQuery q(db.database());

    QString report;
    report += "==========================================\n";
    report += "        ЗВІТ СТРАХОВОЇ КОМПАНІЇ\n";
    report += "  Сформовано: " +
              QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm") + "\n";
    report += "==========================================\n\n";

    report += QString("Кількість клієнтів: %1\n").arg(db.countRows("clients"));
    report += QString("Кількість полісів:  %1\n").arg(db.countRows("policies"));
    report += QString("Страхових випадків: %1\n\n").arg(db.countRows("claims"));

    report += "Розподіл полісів за видами страхування:\n";
    if (q.exec("SELECT type, COUNT(*), COALESCE(SUM(premium),0) "
               "FROM policies GROUP BY type")) {
        while (q.next()) {
            report += QString("  • %1 — %2 шт., премій на %L3 грн\n")
                          .arg(q.value(0).toString())
                          .arg(q.value(1).toInt())
                          .arg(q.value(2).toDouble(), 0, 'f', 2);
        }
    }
    report += "\n";

    double totalPremium = 0, totalClaims = 0;
    if (q.exec("SELECT COALESCE(SUM(premium),0) FROM policies") && q.next())
        totalPremium = q.value(0).toDouble();
    if (q.exec("SELECT COALESCE(SUM(amount),0) FROM claims WHERE status='Виплачено'")
            && q.next())
        totalClaims = q.value(0).toDouble();

    report += QString("Сумарна нарахована премія:   %L1 грн\n").arg(totalPremium, 0, 'f', 2);
    report += QString("Сумарно виплачено за випадками: %L1 грн\n").arg(totalClaims, 0, 'f', 2);
    report += QString("Фінансовий результат:        %L1 грн\n")
                  .arg(totalPremium - totalClaims, 0, 'f', 2);

    // Діалог перегляду звіту з можливістю збереження
    QDialog dlg(this);
    dlg.setWindowTitle("Звіт");
    dlg.resize(520, 460);
    QVBoxLayout *lay = new QVBoxLayout(&dlg);
    QTextEdit *view = new QTextEdit(&dlg);
    view->setReadOnly(true);
    QFont mono("Courier New", 10);
    view->setFont(mono);
    view->setPlainText(report);
    lay->addWidget(view);
    QHBoxLayout *btns = new QHBoxLayout;
    QPushButton *saveBtn = new QPushButton("Зберегти у файл…", &dlg);
    QPushButton *closeBtn = new QPushButton("Закрити", &dlg);
    btns->addStretch();
    btns->addWidget(saveBtn);
    btns->addWidget(closeBtn);
    lay->addLayout(btns);

    connect(closeBtn, &QPushButton::clicked, &dlg, &QDialog::accept);
    connect(saveBtn, &QPushButton::clicked, &dlg, [this, &report]() {
        QString path = QFileDialog::getSaveFileName(this, "Зберегти звіт",
                                                    "report.txt", "Текст (*.txt)");
        if (path.isEmpty()) return;
        QFile f(path);
        if (f.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream s(&f);
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
            s.setEncoding(QStringConverter::Utf8);
#else
            s.setCodec("UTF-8");
#endif
            s << report;
            f.close();
            QMessageBox::information(this, "Звіт", "Звіт збережено.");
        }
    });

    logActivity("Сформовано зведений звіт");
    dlg.exec();
}

// ---------------------------------------------------------------------------
//  Налаштування та "Про застосунок"
// ---------------------------------------------------------------------------
void MainWindow::onSettings()
{
    SettingsDialog dlg(this);
    dlg.exec();
}

void MainWindow::onAbout()
{
    AboutDialog dlg(this);
    dlg.exec();
}
