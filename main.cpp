#include "numbersmodel.h"
#include "numberswindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setOrganizationName("OopLabs");
    app.setApplicationName("Numbers32");

    NumbersModel model;
    NumbersWindow window(model);
    model.restore();
    window.show();
    return app.exec();
}
