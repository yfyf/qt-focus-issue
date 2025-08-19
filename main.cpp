#include <QApplication>
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QUrl>
#include <QVBoxLayout>
#include <QQuickWidget>
#include <QWidget>
#include <QTimer>


int main(int argc, char *argv[])
{
    qputenv("QT_IM_MODULE", QByteArray("custom"));

    QApplication app(argc, argv);

    QWidget mainWidget;

    QVBoxLayout *layout = new QVBoxLayout(&mainWidget);
    layout->setContentsMargins(0,0,0,0);
    layout->setSpacing(0);
    mainWidget.setLayout(layout);

    mainWidget.resize(200, 200);
    mainWidget.show();

    QString viewQml = QString("qrc:/%2").arg("view.qml");
    QQuickWidget *view = new QQuickWidget;
    view->setSource(viewQml);
    layout->addWidget(view);
    view->show();


    //QObject::connect(qApp, &QGuiApplication::focusObjectChanged, [](QObject *focusObject) {
    //    qDebug() << "~~ focusObjectChanged focusObject==" << focusObject;
    //    qDebug() << "~~ focusObjectChanged qApp->focusObject()==" << qApp->focusObject();
    //});

    QTimer::singleShot(1000, [&]() {
        qDebug() << "qApp->focusObject() == " << qApp->focusObject();
        view->clearFocus();
        qDebug() << "view focus cleared.";
        qDebug() << "qApp->focusObject() == " << qApp->focusObject();
        qDebug() << "Setting view focus";
        view->setFocus();
        qDebug() << "view focus set.";
        qDebug() << "qApp->focusObject() == " << qApp->focusObject();
    });

    return app.exec();
}
