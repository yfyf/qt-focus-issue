#include <QApplication>
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QUrl>
#include <QVBoxLayout>
#include <QQuickWidget>
#include <QWidget>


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
    QObject::connect(view, &QQuickWidget::statusChanged, [&](QQuickWidget::Status status) {
        qDebug() << "~~ statusChanged, status==" << status;
    });

    view->setSource(viewQml);
    layout->addWidget(view);
    view->show();

    qDebug() << "view->status() == " << view->status();
    qDebug() << "qApp->focusObject() == " << qApp->focusObject();
    view->clearFocus();
    qDebug() << "view focus cleared.";
    qDebug() << "qApp->focusObject() == " << qApp->focusObject();
    qDebug() << "Setting view focus";
    qDebug() << "view->status() == " << view->status();
    view->setFocus();
    qDebug() << "view focus set.";
    qDebug() << "qApp->focusObject() == " << qApp->focusObject();

    QObject::connect(qApp, &QGuiApplication::focusObjectChanged, [](QObject *focusObject) {
        qDebug() << "~~ focusObjectChanged focusObject==" << focusObject;
        qDebug() << "~~ focusObjectChanged qApp->focusObject()==" << qApp->focusObject();
    });

    return app.exec();
}
