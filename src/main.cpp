#include "ui/numpad.h"
#include <QApplication>
#include "ciws_core.h"
#define  ORGANIZATION_NAME "STAUM TECHNOLOGIES"
#define  APPLICATION_NAME "HMI"
#include <QDebug>
#include <QTransform>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QGraphicsProxyWidget>
#include <QDesktopWidget>
#include <QGuiApplication>
#include <QScreen>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

       Numpad *mainWidget = new Numpad;

       QGraphicsScene *scene = new QGraphicsScene;
       QGraphicsView *view = new QGraphicsView(scene);
       QGraphicsProxyWidget *proxy = scene->addWidget(mainWidget);

       QTransform transform;
       transform.rotate(180);
       view->setTransform(transform);


       view->setFixedSize(mainWidget->size());

       QList<QScreen *> screens = QGuiApplication::screens();
           if (!screens.isEmpty()) {
               QScreen *screen = screens.first();
               QRect screenGeometry = screen->geometry();
               int x = (screenGeometry.width() - view->width()) / 2;
               int y = (screenGeometry.height() - view->height()) / 2;
               view->setGeometry(x, y, view->width(), view->height());
           }
           view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
           view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
           view->setWindowFlags(Qt::FramelessWindowHint);
       view->show();

       bool ok=app.exec();
       return ok;
}
