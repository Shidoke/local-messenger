#pragma once

#include <QMainWindow>
#include <QTableWidget>
#include <QTextEdit>
#include <QPushButton>
#include <QTimer>
#include <QTabWidget>

class AdminWindow : public QMainWindow
{
    Q_OBJECT

public:
    AdminWindow(QWidget* parent = nullptr);
    ~AdminWindow();

private slots:
    void updateData(); // обновляет таблицу пользователей и сообщения
    void onBanClicked();     
    void onUnbanClicked();   
    void onKickClicked();    

private:
    QTableWidget* tableUsers;
    QTextEdit* textMessages;
    QPushButton* btnBan;
    QPushButton* btnUnban;
    QPushButton* btnKick;
    QTimer* timer;

    int getSelectedUserId(); // Вспомогательная функция: получить ID выбранного юзера

    void loadUsers();
    void loadMessages();
};