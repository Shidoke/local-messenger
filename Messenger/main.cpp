#include "stdafx.h"
#include "Messenger.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setQuitOnLastWindowClosed(false); // чтобы не выкидывало когда закрываешь чат чтобы можно было заново зайти под другого юзера
    Messenger window;
    window.show();
    return app.exec();
    
}
