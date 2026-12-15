#ifndef DB_H
#define DB_H

#include <QString>
#include <QList>
#include <QPair>
#include <QDateTime>
#include <QLabel> 


struct MessageData {
	int id;
	QString senderName;
	QString receiverName;
	QString text;
	QDateTime timestamp;
};

class db {
	public:
		static bool connection();
		static bool UserLogin(const QString& login, const QString& password, int& resultUserId, 
		QString & ResultName);
		static bool UserRegister(const QString& login, const QString& password, const QString& name);
		static void UserLogout(int userId);
		static bool MessageSend(int senderID, int receiverId, const QString& text);
		static bool BanUser(int userId);
		static bool UnbanUser(int userId);
		static bool KickUser(int userId); 

		static bool checkKickStatus(int userId); // Проверяет, не выкинули ли нас

		static QList<QPair<int, QString >> getAllUsers();
		static QList<MessageData> MessageGet(int userId, int receiverId);
		static QList<QString> AdminAccessToMessage();
		


};

#endif
