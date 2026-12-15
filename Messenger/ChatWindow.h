#pragma once
#include <QMainWindow>
#include <QListWidget>
#include <QTextEdit>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QTimer>

class ChatWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit ChatWindow(int userId, const QString& userName, QWidget* parent = nullptr);
    ~ChatWindow() override;

private slots:
    void onUserSelected(QListWidgetItem* item); 
    void onSendClicked();
    void onGlobalChatClicked();
    void updateMessages();
    void onGroupSelected(QListWidgetItem* item);
    void onCreateGroupClicked();
    void onJoinGroupClicked();

protected:
    void closeEvent(QCloseEvent* event) override; // выход в меню входа (регистрации)

private:
    int currentUserId;
    QString currentUserName;

    // RecieverID: 0 - общий чат, >0 - личный пользователь, <0 - группа
    int selectedReceiverId = 0;
    QString selectedReceiverName = "Общий чат";
    bool isGroupChat = false;
    int selectedGroupId = -1;


    QListWidget* listUsers = nullptr;
    QListWidget* listGroups = nullptr;
    QPushButton* btnGlobal = nullptr;
    QPushButton* btnCreateGroup = nullptr;
    QPushButton* btnJoinGroup = nullptr;

    QTextEdit* chatHistory = nullptr;
    QLineEdit* inputMessage = nullptr;
    QPushButton* btnSend = nullptr;

    
    QLabel* labelCurrent = nullptr;
    QLabel* labelMe = nullptr;

    QTimer* timer = nullptr;

    void setupUi();
    void applyStyles();
    void connectSignals();
    void startTimers();
    void loadUsers();
    void loadGroups();
    void loadMessages();
};