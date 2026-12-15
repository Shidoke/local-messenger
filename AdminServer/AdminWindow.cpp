#include "AdminWindow.h"
#include "db.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QMessageBox>
#include <QHeaderView>
#include <QDebug>
#include <QSqlQuery>

AdminWindow::AdminWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle("Admin Server - Панель управления");
    resize(900, 600); // можно растягивать но тут уже как удобнее

    QWidget* central = new QWidget(this);
    setCentralWidget(central);

    // QSS
    this->setStyleSheet(
        "QMainWindow { background-color: #1a1a1a; }"
        "QTableWidget { "
        "  background-color: #262626; "
        "  color: #ffffff; "
        "  gridline-color: #444; "
        "  border: 1px solid #444; "
        "  border-radius: 8px; "
        "}"
        "QHeaderView::section { "
        "  background-color: #333333; "
        "  color: #ffffff; "
        "  font-weight: bold; "
        "  padding: 5px; "
        "}"
        "QTextEdit { "
        "  background-color: #262626; "
        "  color: #f0f0f0; "
        "  border: 1px solid #444; "
        "  border-radius: 8px; "
        "  padding: 10px; "
        "  font-size: 14px; "
        "}"
        "QPushButton { "
        "  background-color: #e74c3c; "
        "  color: white; "
        "  border: none; "
        "  border-radius: 8px; "
        "  padding: 8px 15px; "
        "  font-weight: bold; "
        "}"
        "QPushButton:hover { "
        "  background-color: #c0392b; "
        "}"
        "QLabel { "
        "  color: #ffffff; "
        "  font-size: 14px; "
        "  font-weight: bold; "
        "}"
    );

    QHBoxLayout* mainLayout = new QHBoxLayout(central);

    
    QVBoxLayout* leftLayout = new QVBoxLayout();
    leftLayout->addWidget(new QLabel("Пользователи:", this));

    tableUsers = new QTableWidget(this);
    tableUsers->setColumnCount(3);
    tableUsers->setHorizontalHeaderLabels({ "ID", "Логин", "Забанен" });
    tableUsers->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tableUsers->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableUsers->setEditTriggers(QAbstractItemView::NoEditTriggers); // Только чтение
    leftLayout->addWidget(tableUsers);

    // Кнопки управления пользователем
    QHBoxLayout* btnLayout = new QHBoxLayout();
    btnBan = new QPushButton("Забанить", this);
    btnUnban = new QPushButton("Разбанить", this);
    btnKick = new QPushButton("Кикнуть", this);

    btnLayout->addWidget(btnBan);
    btnLayout->addWidget(btnUnban);
    btnLayout->addWidget(btnKick);
    leftLayout->addLayout(btnLayout);


    QVBoxLayout* rightLayout = new QVBoxLayout();
    rightLayout->addWidget(new QLabel("Все сообщения:", this));

    textMessages = new QTextEdit(this);
    textMessages->setReadOnly(true);
    rightLayout->addWidget(textMessages);

    mainLayout->addLayout(leftLayout, 1);
    mainLayout->addLayout(rightLayout, 2);

    // Подключение кнопок к функциям
    connect(btnBan, &QPushButton::clicked, this, &AdminWindow::onBanClicked);
    connect(btnUnban, &QPushButton::clicked, this, &AdminWindow::onUnbanClicked);
    connect(btnKick, &QPushButton::clicked, this, &AdminWindow::onKickClicked);

    // Подключение к БД
    if (!db::connection()) {
        QMessageBox::critical(this, "Ошибка", "Не удалось подключиться к базе данных!");
    }

    // каждые 2 секунды вызывается updateData для просмотра логов (создания юзера или новые сообщения)
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &AdminWindow::updateData);
    timer->start(2000);

    updateData();
}

AdminWindow::~AdminWindow()
{}

int AdminWindow::getSelectedUserId()
{
    int row = tableUsers->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Внимание", "Выберите пользователя в таблице!");
        return -1;
    }
    return tableUsers->item(row, 0)->text().toInt(); // Берет Id из первой колонны когда выбрал 
}

// Загрузка пользователей
void AdminWindow::loadUsers()
{
    auto users = db::getAllUsers();
    tableUsers->setRowCount(users.size());

    for (int i = 0; i < users.size(); ++i) {
        tableUsers->setItem(i, 0, new QTableWidgetItem(QString::number(users[i].first)));
        tableUsers->setItem(i, 1, new QTableWidgetItem(users[i].second));

    
        QSqlQuery q;
        q.prepare("SELECT is_banned FROM users WHERE id = :id");
        q.bindValue(":id", users[i].first);
        q.exec();
        QString banned = "Нет";
        if (q.next() && q.value(0).toBool()) {
            banned = "ДА (Бан)";
        }
        tableUsers->setItem(i, 2, new QTableWidgetItem(banned));
    }
}

// Загрузка всех сообщений
void AdminWindow::loadMessages()
{
    textMessages->clear();
    auto all = db::AdminAccessToMessage();
    for (const QString& str : all) {
        textMessages->append(str);
    }
    textMessages->moveCursor(QTextCursor::End);
}

// Обновление данных
void AdminWindow::updateData()
{
    loadUsers();
    loadMessages();
}
// при нажатии на бан 
void AdminWindow::onBanClicked()
{
    int id = getSelectedUserId();
    if (id != -1) {
        if (db::BanUser(id)) {
            QMessageBox::information(this, "Успех", "Пользователь забанен.");
            updateData();
        }
        else {
            QMessageBox::critical(this, "Ошибка", "Не удалось забанить.");
        }
    }
}
// при нажатии на разбан
void AdminWindow::onUnbanClicked()
{
    int id = getSelectedUserId();
    if (id != -1) {
        if (db::UnbanUser(id)) {
            QMessageBox::information(this, "Успех", "Пользователь разбанен.");
            updateData();
        }
        else {
            QMessageBox::critical(this, "Ошибка", "Не удалось разбанить.");
        }
    }
}
// при нажатии на кик
void AdminWindow::onKickClicked()
{
    int id = getSelectedUserId();
    if (id != -1) {
        if (db::KickUser(id)) {
            QMessageBox::information(this, "Успех", "Пользователь кикнут (отключен).");
            updateData();
        }
        else {
            QMessageBox::critical(this, "Ошибка", "Не удалось кикнуть.");
        }
    }
}