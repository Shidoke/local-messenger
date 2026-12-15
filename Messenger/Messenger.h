#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_Messenger.h"

class Messenger : public QMainWindow
{
    Q_OBJECT

public:
    Messenger(QWidget *parent = nullptr);
    ~Messenger();

private:
    Ui::MessengerClass *ui;
    void onLoginClicked();
    void onRegisterClicked();

protected: void closeEvent(QCloseEvent* event) override;
};

