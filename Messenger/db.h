#ifndef DB_H
#define DB_H

#include <QString>
#include <QList>
#include <QPair>
#include <QDateTime>

// структура сообщения
struct MessageData {
    int id;
    QString senderName;
    QString receiverName;
    QString text;
    QDateTime timestamp;
};

class db {
public:
    static bool connection(); // для подключения к бд
    // юзер
    static bool UserLogin(const QString& login, const QString& password, int& resultUserId, QString& ResultName, bool& isBanned);
    static bool UserRegister(const QString& login, const QString& password, const QString& name);
    static void UserLogout(int userId);
    static QList<QPair<int, QString>> getAllUsers();

    // сообщения
    static bool MessageSend(int senderID, int receiverId, const QString& text);
    static QList<MessageData> MessageGet(int userId, int receiverId);

    // функция для кика, бана и проверки статуса
    static bool BanUser(int userId);
    static bool UnbanUser(int userId);
    static bool KickUser(int userId);
    static bool checkKickStatus(int userId);

    
    // группа
    static bool createGroup(const QString& name, int creatorId);
    static QList<QPair<int, QString>> getAllGroups();
    static bool joinGroup(int groupId, int userId);
    static bool sendGroupMessage(int groupId, int senderId, const QString& text);
    static QList<MessageData> getGroupMessages(int groupId);

    static QList<QString> AdminAccessToMessage();
};

#endif // DB_H