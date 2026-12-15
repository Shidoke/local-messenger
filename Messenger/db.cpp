#include "stdafx.h"
#include "db.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <qvariant>

// подключение бд
bool db::connection() {
	QSqlDatabase db = QSqlDatabase::addDatabase("QPSQL");
	db.setHostName("127.0.0.1");
	db.setPort(5432);
	db.setDatabaseName("chat_db");
	db.setUserName("postgres");
	db.setPassword("shigetora1"); // в данном случае пароль тот который вы выбрали

	if (!db.open()) {
		qCritical() << "Ошибка подключения к БД PostgreSQL:" << db.lastError().text();
			return false;
	}

	qDebug() << "Подключение установлено!";
	return true;

}
// Регистрация юзера 
bool db::UserRegister(const QString& login, const QString& password, const QString& name) {
	QSqlQuery query;
	query.prepare("INSERT INTO users (login, password, username) VALUES (:login, :password, :name)");
	query.bindValue(":login", login);
	query.bindValue(":password", password);
	query.bindValue(":name", name);
	return query.exec();
}

// Вход юзера (через админ надо другой exe файл использовать)
bool db::UserLogin(const QString& login, const QString& password, int& ResultUserId, QString& ResultName, bool& isBanned) {
    QSqlQuery query;
    query.prepare("SELECT id, username, is_banned FROM users WHERE login = :login AND password = :password");
    query.bindValue(":login", login);
    query.bindValue(":password", password);

    isBanned = false; // стоит обычно по умолчанию

    if (query.exec() && query.next()) { 
        if (query.value("is_banned").toBool()) { 
            isBanned = true; 
            qDebug() << "Юзер забанен";
            return false;
        }

        ResultUserId = query.value("id").toInt();
        ResultName = query.value("username").toString();

        QSqlQuery updateQuery;
        updateQuery.prepare("UPDATE users SET is_online = true WHERE id = :id"); 
        updateQuery.bindValue(":id", ResultUserId);
        updateQuery.exec();

        return true;
    }
    return false; 
}



bool db::MessageSend(int senderId, int receiverId, const QString& text) {
	QSqlQuery query;
	if (receiverId == 0) { // Общий чат
		query.prepare("INSERT INTO messages (sender_id, text) VALUES (:sender, :text)");
		query.bindValue(":sender", senderId);
	}
	else { // Личное сообщение
		query.prepare("INSERT INTO messages (sender_id, receiver_id, text) VALUES (:sender, :receiver, :text)");
		query.bindValue(":sender", senderId);
		query.bindValue(":receiver", receiverId);
	}

	query.bindValue(":text", text);
	return query.exec();
}

// в контактах показываются все юзеры
QList<QPair<int, QString>> db::getAllUsers() {
    QList<QPair<int, QString>> userList;
    QSqlQuery query("SELECT id, username FROM users ORDER BY username");
    while (query.next()) {
        userList.append(qMakePair(query.value("id").toInt(), query.value("username").toString()));
    }
    return userList;
}

// реализация отправки сообщения
QList<MessageData> db::MessageGet(int userId, int receiverId) {
    QList<MessageData> messages;
    QSqlQuery query;

    if (receiverId == 0) {
        // если получатель равен 0, то присылается сообщение всем
        query.prepare("SELECT m.id, u.username as sender, m.text, m.timestamp "
            "FROM messages m JOIN users u ON m.sender_id = u.id "
            "WHERE m.receiver_id IS NULL ORDER BY m.timestamp ASC");
    }
    else {
        // В противном случае вы уже отправляете кому то
        query.prepare("SELECT m.id, u.username as sender, m.text, m.timestamp "
            "FROM messages m JOIN users u ON m.sender_id = u.id "
            "WHERE (m.sender_id = :uid AND m.receiver_id = :rid) "
            "   OR (m.sender_id = :rid2 AND m.receiver_id = :uid2) "
            "ORDER BY m.timestamp ASC");
        query.bindValue(":uid", userId);
        query.bindValue(":rid", receiverId);
        query.bindValue(":rid2", receiverId);
        query.bindValue(":uid2", userId);
    }

    query.exec();
    while (query.next()) {
        MessageData msg;
        msg.id = query.value("id").toInt();
        msg.senderName = query.value("sender").toString();
        msg.text = query.value("text").toString();
        msg.timestamp = query.value("timestamp").toDateTime();
        messages.append(msg);
    }
    return messages;
}

// проверяет кикнуло ли вас 
bool db::checkKickStatus(int userId) {
    QSqlQuery query;
    query.prepare("SELECT is_online FROM users WHERE id = :id");
    query.bindValue(":id", userId);
    if (query.exec() && query.next()) {
        return !query.value("is_online").toBool(); // Если false, значит нас выкинули
    }
    return true;
}


// Бан юзера
bool db::BanUser(int userId) {
    QSqlQuery query;
    query.prepare("UPDATE users SET is_banned = TRUE WHERE id = :id");
    query.bindValue(":id", userId);
    return query.exec();
}
// Разбан юзера
bool db::UnbanUser(int userId) {
    QSqlQuery query;
    query.prepare("UPDATE users SET is_banned = FALSE WHERE id = :id");
    query.bindValue(":id", userId);
    return query.exec();
}
// Кик юзера
bool db::KickUser(int userId) {
    QSqlQuery query;
    query.prepare("UPDATE users SET is_online = FALSE WHERE id = :id");
    query.bindValue(":id", userId);
    return query.exec();
}


QList<QString> db::AdminAccessToMessage() {
    QList<QString> allMessages;
    QSqlQuery query;

    // берем всю инфу про отправителя, получателя и время отправления сообщения
    query.exec("SELECT u1.username as sender, u2.username as receiver, m.text, m.timestamp "
        "FROM messages m "
        "JOIN users u1 ON m.sender_id = u1.id "
        "LEFT JOIN users u2 ON m.receiver_id = u2.id "
        "ORDER BY m.timestamp ASC");

    while (query.next()) {
        QString sender = query.value("sender").toString();
        QString receiver = query.value("receiver").toString();
        QString text = query.value("text").toString();
        QString time = query.value("timestamp").toDateTime().toString("HH:mm:ss");

        if (receiver.isEmpty()) receiver = "ВСЕМ (Broadcast)";

        allMessages.append(QString("[%1] %2 -> %3: %4").arg(time, sender, receiver, text));
    }
    return allMessages;
}
// создание группы (отдельный чат)
bool db::createGroup(const QString& name, int creatorId) {
    QSqlQuery query;
    query.prepare("INSERT INTO groups (name, creator_id) VALUES (:name, :creator)");
    query.bindValue(":name", name);
    query.bindValue(":creator", creatorId);
    if (!query.exec()) return false;

    // Автоматически добавляем создателя в группу
    int groupId = query.lastInsertId().toInt();
    return joinGroup(groupId, creatorId);
}
// в данном случае я сделал так чтобы показывались все группы, чтобы туда зайти нужно нажать присоединиться
QList<QPair<int, QString>> db::getAllGroups() {
    QList<QPair<int, QString>> list;
    QSqlQuery query("SELECT id, name FROM groups ORDER BY name");
    while (query.next()) {
        list.append(qMakePair(query.value("id").toInt(), query.value("name").toString()));
    }
    return list;
}
// присоединение в группу (отдельный чат)
bool db::joinGroup(int groupId, int userId) {
    QSqlQuery query;
    query.prepare("INSERT INTO group_members (group_id, user_id) VALUES (:gid, :uid) ON CONFLICT DO NOTHING");
    query.bindValue(":gid", groupId);
    query.bindValue(":uid", userId);
    return query.exec();
}
// реализация корявая, но в случае если вы там находитесь, то вы туда можете отправлять сообщения
bool db::sendGroupMessage(int groupId, int senderId, const QString& text) {
    QSqlQuery query;
    query.prepare("INSERT INTO group_messages (group_id, sender_id, text) VALUES (:gid, :uid, :text)");
    query.bindValue(":gid", groupId);
    query.bindValue(":uid", senderId);
    query.bindValue(":text", text);
    return query.exec();
}
// отправка сообщения в бд группы
QList<MessageData> db::getGroupMessages(int groupId) {
    QList<MessageData> list;
    QSqlQuery query;
    query.prepare("SELECT m.id, u.username as sender, m.text, m.timestamp "
        "FROM group_messages m JOIN users u ON m.sender_id = u.id "
        "WHERE m.group_id = :gid ORDER BY m.timestamp ASC");
    query.bindValue(":gid", groupId);
    query.exec();
    while (query.next()) {
        MessageData msg;
        msg.id = query.value("id").toInt();
        msg.senderName = query.value("sender").toString();
        msg.text = query.value("text").toString();
        msg.timestamp = query.value("timestamp").toDateTime();
        list.append(msg);
    }
    return list;
}
// в случае если юзер выходит у него ставится оффлайн
void db::UserLogout(int userId) {
    QSqlQuery query;
    query.prepare("UPDATE users SET is_online = FALSE WHERE id = :id");
    query.bindValue(":id", userId);
    query.exec();
}

