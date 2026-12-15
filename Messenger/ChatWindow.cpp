#include "stdafx.h"
#include "ChatWindow.h"
#include "db.h"
#include "Messenger.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QMessageBox>
#include <QCloseEvent>
#include <QInputDialog>
#include <QTimer>



ChatWindow::ChatWindow(int userId, const QString& userName, QWidget* parent)
    : QMainWindow(parent),
    currentUserId(userId),
    currentUserName(userName)
{
    setWindowTitle("Messenger - " + currentUserName);
    resize(800, 600);

    setupUi(); // чтобы не раскидывать все ui по разным местам
    applyStyles(); // функция для QSS 
    connectSignals(); // функция для подключения к массивам при действии пользователя или админа
    startTimers();

    loadUsers();
    loadGroups();
    loadMessages();
}

ChatWindow::~ChatWindow()
{}

void ChatWindow::setupUi()
{
    QWidget* central = new QWidget(this);
    setCentralWidget(central);

    QHBoxLayout* mainLayout = new QHBoxLayout(central);
    QVBoxLayout* leftLayout = new QVBoxLayout();

    // пишет текущего юзера слева сверху
    labelMe = new QLabel(currentUserName, this);
    labelMe->setStyleSheet("color: #c0392b; font-size: 14px; font-weight: bold; padding: 5px;");

    // реализация левой части (общий чат, контакты, групп)
    btnGlobal = new QPushButton("Общий чат", this);
    listUsers = new QListWidget(this);

    QLabel* labelGroupsTitle = new QLabel("Группы", this); 
    labelGroupsTitle->setStyleSheet("color: #ffffff; font-size: 14px; font-weight: bold;");

    listGroups = new QListWidget(this);
    btnCreateGroup = new QPushButton("Создать группу", this);
    btnJoinGroup = new QPushButton("Вступить в группу", this);

    leftLayout->addWidget(labelMe);
    leftLayout->addWidget(btnGlobal);
    leftLayout->addWidget(listUsers);
    leftLayout->addWidget(labelGroupsTitle);
    leftLayout->addWidget(listGroups);
    leftLayout->addWidget(btnCreateGroup);
    leftLayout->addWidget(btnJoinGroup);
    
    // реализация правой части (чата и окно отправки) 
    QVBoxLayout* rightLayout = new QVBoxLayout();
   
    labelCurrent = new QLabel("Чат: " + selectedReceiverName, this);
    chatHistory = new QTextEdit(this);
    chatHistory->setReadOnly(true);

    QHBoxLayout* inputLayout = new QHBoxLayout();
    inputMessage = new QLineEdit(this);
    btnSend = new QPushButton("Отправить", this);

    inputLayout->addWidget(inputMessage);
    inputLayout->addWidget(btnSend);

    rightLayout->addWidget(labelCurrent);
    rightLayout->addWidget(chatHistory);
    rightLayout->addLayout(inputLayout);

    mainLayout->addLayout(leftLayout, 1);
    mainLayout->addLayout(rightLayout, 3);
}

// QSS стиль ( qt css style легче понять)
void ChatWindow::applyStyles()
{
    this->setStyleSheet(
        "QMainWindow { background-color: #1a1a1a; }"
        "QListWidget { "
        "  background-color: #262626; "
        "  color: #ffffff; "
        "  border: 1px solid #444; "
        "  border-radius: 8px; "
        "  padding: 5px; "
        "  outline: none; "
        "}"
        "QListWidget::item { "
        "  padding: 8px 12px; "
        "  border-radius: 5px; "
        "  border: none; "
        "}"
        "QListWidget::item:selected { "
        "  background-color: #3b3b5b; "
        "  color: #ffffff; "
        "  border: none; "
        "  outline: none; "
        "}"
        "QListWidget::item:hover { "
        "  background-color: #35354a; "
        "}"
        "QTextEdit { "
        "  background-color: #262626; "
        "  color: #f0f0f0; "
        "  border: 1px solid #444; "
        "  border-radius: 8px; "
        "  padding: 10px; "
        "  font-size: 14px; "
        "}"
        "QLineEdit { "
        "  background-color: #262626; "
        "  color: #ffffff; "
        "  border: 1px solid #444; "
        "  border-radius: 8px; "
        "  padding: 4px 8px; "
        "  font-size: 14px; "
        "  min-height: 24px; "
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
        "  font-size: 16px; "
        "  font-weight: bold; "
        "}"
    );
}
// подключение всех функций к кнопкам
void ChatWindow::connectSignals()
{
    connect(btnSend, &QPushButton::clicked, this, &ChatWindow::onSendClicked);
    connect(inputMessage, &QLineEdit::returnPressed, this, &ChatWindow::onSendClicked);
    connect(btnGlobal, &QPushButton::clicked, this, &ChatWindow::onGlobalChatClicked);
    connect(listUsers, &QListWidget::itemClicked, this, &ChatWindow::onUserSelected);
    connect(listGroups, &QListWidget::itemClicked, this, &ChatWindow::onGroupSelected);
    connect(btnCreateGroup, &QPushButton::clicked, this, &ChatWindow::onCreateGroupClicked);
    connect(btnJoinGroup, &QPushButton::clicked, this, &ChatWindow::onJoinGroupClicked);
}
// каждые 2 секунды вызывается updateMessages и в случае если его кикнули выкидывают в меню входа (регистрации).
void ChatWindow::startTimers()
{
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &ChatWindow::updateMessages);
    timer->start(2000);
}
// загрузка всех юзеров
void ChatWindow::loadUsers()
{
    listUsers->clear();

    auto users = db::getAllUsers();
    for (const auto& pair : users) {
        int id = pair.first;
        QString name = pair.second;

        if (id == currentUserId) continue;

        QListWidgetItem* item = new QListWidgetItem(name);
        item->setData(Qt::UserRole, id);
        listUsers->addItem(item);
    }
}
// загрузка всех групп
void ChatWindow::loadGroups()
{
    listGroups->clear();

    auto groups = db::getAllGroups();
    for (const auto& pair : groups) {
        int id = pair.first;
        QString name = pair.second;

        QListWidgetItem* item = new QListWidgetItem(name);
        item->setData(Qt::UserRole, id);
        listGroups->addItem(item);
    }
}
// при выборе из контактов или группы чистит чат и показывает сообщения из выбранной
void ChatWindow::loadMessages()
{
    chatHistory->clear();

    if (isGroupChat) {
        auto messages = db::getGroupMessages(selectedGroupId);
        for (const auto& msg : messages) {
            QString time = msg.timestamp.toString("HH:mm:ss");
            QString line = QString("[%1] %2: %3").arg(time, msg.senderName, msg.text);
            chatHistory->append(line);
        }
    }
    else {
        auto messages = db::MessageGet(currentUserId, selectedReceiverId);
        for (const auto& msg : messages) {
            QString time = msg.timestamp.toString("HH:mm:ss");
            QString line = QString("[%1] %2: %3").arg(time, msg.senderName, msg.text);
            chatHistory->append(line);
        }
    }

    chatHistory->moveCursor(QTextCursor::End);
}
// при выборе юзера из контактов 
void ChatWindow::onUserSelected(QListWidgetItem* item)
{
    isGroupChat = false;
    selectedReceiverId = item->data(Qt::UserRole).toInt();
    selectedReceiverName = item->text();

    labelCurrent->setText("Чат: " + selectedReceiverName);
    loadMessages();
}
// переход на общий чат
void ChatWindow::onGlobalChatClicked()
{
    isGroupChat = false;
    selectedReceiverId = 0;
    selectedReceiverName = "Общий чат";

    labelCurrent->setText("Чат: " + selectedReceiverName);
    loadMessages();
}
// выбор группового чата (отдельного чата)
void ChatWindow::onGroupSelected(QListWidgetItem* item)
{
    isGroupChat = true;
    selectedGroupId = item->data(Qt::UserRole).toInt();
    selectedReceiverName = item->text();

    labelCurrent->setText("Группа: " + selectedReceiverName);
    loadMessages();
}
// при нажатии на кнопку создании группы
void ChatWindow::onCreateGroupClicked()
{
    QString name = QInputDialog::getText(this, "Новая группа", "Название группы:");
    if (name.isEmpty()) return;

    if (db::createGroup(name, currentUserId)) {
        loadGroups();
    }
    else {
        QMessageBox::warning(this, "Ошибка", "Не удалось создать группу.");
    }
}
// при присоединении в группу (нужно сначало выбрать группу)
void ChatWindow::onJoinGroupClicked()
{
    auto* item = listGroups->currentItem();
    if (!item) {
        QMessageBox::warning(this, "Внимание", "Выберите группу в списке.");
        return;
    }

    int groupId = item->data(Qt::UserRole).toInt();
    if (db::joinGroup(groupId, currentUserId)) {
        QMessageBox::information(this, "Успех", "Вы вступили в группу.");
    }
    else {
        QMessageBox::warning(this, "Ошибка", "Не удалось вступить в группу.");
    }
}
// отправка сообщения в чат

void ChatWindow::onSendClicked()
{
    QString text = inputMessage->text().trimmed();
    if (text.isEmpty()) return;

    bool ok;
    if (isGroupChat) {
        ok = db::sendGroupMessage(selectedGroupId, currentUserId, text);
    }
    else {
        ok = db::MessageSend(currentUserId, selectedReceiverId, text);
    }

    if (ok) {
        inputMessage->clear();
        loadMessages();
    }
    else {
        QMessageBox::warning(this, "Ошибка", "Не удалось отправить сообщение.");
    }
}
// постоянный апдейт инфы по юзерам, группе, сообщениям и KickStatus (если вас кикает админ то в bool будет true и вас выкидывает)
void ChatWindow::updateMessages()
{
    if (db::checkKickStatus(currentUserId)) { // если вас кикает админ из админ панеля
        timer->stop();
        db::UserLogout(currentUserId);
        QMessageBox::warning(this, "Отключен", "Администратор отключил вас из сессии.");
        Messenger* loginWindow = new Messenger();
        loginWindow->show();
        this->close();
        return;
    }
    loadUsers();
    loadGroups();
    loadMessages();
}
// логаут в меню входа (регистрации)
void ChatWindow::closeEvent(QCloseEvent* event)
{
    db::UserLogout(currentUserId);
    timer->stop();

    Messenger* loginWindow = new Messenger();
    loginWindow->show();

    event->accept();
}