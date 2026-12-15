#include "stdafx.h"
#include "Messenger.h"
#include "ui_messenger.h"
#include "db.h"
#include <QMessageBox>
#include <QPushButton>
#include "ChatWindow.h"
#include "QCloseEvent"
#include <QApplication>

Messenger::Messenger(QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::MessengerClass)
{
    ui->setupUi(this);
    this->setFixedSize(this->size()); // чтобы нельзя было расстягивать

    this->setStyleSheet(
        "QMainWindow { background-color: #1a1a1a; }"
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
        "  padding: 6px 14px; "
        "  font-weight: bold; "
        "  font-size: 12px; "
        "}"
        "QPushButton:hover { "
        "  background-color: #c0392b; "
        "}"
        "QLabel { "
        "  color: #ffffff; "
        "  font-size: 14px; "
        "}"
    );

    if (!db::connection()) {
        QMessageBox::critical(this, "err", "не удалось подключиться к базе данных.");
    }


    connect(ui->btnLogin, &QPushButton::clicked, this, &Messenger::onLoginClicked);
    connect(ui->btnRegister, &QPushButton::clicked, this, &Messenger::onRegisterClicked);
} 
// при нажатии в Вход
void Messenger::onLoginClicked() {
    QString login = ui->inputLogin->text().trimmed();
    QString password = ui->inputPassword->text();

    if (login.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "Внимание", "Заполните все поля!");
        return;
    }

    int userId = -1;
    QString userName;
    bool isBanned = false;

    if (db::UserLogin(login, password, userId, userName, isBanned)) {
        ChatWindow* chat = new ChatWindow(userId, userName);
        chat->show();
        this->hide();
    }
    else if (isBanned) {
        QMessageBox::critical(this, "Доступ запрещен", "Ваш аккаунт забанен администратором!");
    }
    else {
        QMessageBox::critical(this, "Ошибка", "Неверный логин или пароль.");
    }
}
// При нажатии на регистрацию
void Messenger::onRegisterClicked() {
    QString login = ui->inputLogin->text();
    QString password = ui->inputPassword->text();

    if (login.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "Внимание", "Введите логин и пароль!");
        return;
    }

    if (db::UserRegister(login, password, login)) {
        QMessageBox::information(this, "Успех", "Зарегистрирован! Теперь войдите.");
    }
    else {
        QMessageBox::critical(this, "Ошибка", "Логин занят или ошибка БД.");
    }
} 

Messenger::~Messenger()
{}

void Messenger::closeEvent(QCloseEvent* event)
{
    QApplication::quit(); // Выход из приложения
}