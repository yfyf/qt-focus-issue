#include <QApplication>
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QUrl>
#include <QVBoxLayout>
#include <QWebEngineView>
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

    QWebEngineView *webView = new QWebEngineView;
    layout->addWidget(webView);

    QString htmlPath = QString("qrc:/%2").arg("form.html");
    QObject::connect(webView, &QWebEngineView::loadFinished, [&webView](bool ok) {
        if (ok) {
            qDebug() << "qApp->focusObject() == " << qApp->focusObject();
            qDebug() << "Web page loaded, clearing webView focus.";
            webView->clearFocus();
            qDebug() << "webView focus cleared.";
            qDebug() << "qApp->focusObject() == " << qApp->focusObject();
            qDebug() << "Setting webView focus";
            webView->setFocus();
            qDebug() << "webView focus set.";
            qDebug() << "qApp->focusObject() == " << qApp->focusObject();
        } else {
            qDebug() << "Web page failed to load.";
        }
    });

    // uncomment to show what focusObjectChanged events are emitted
    //QObject::connect(qApp, &QGuiApplication::focusObjectChanged, [](QObject *focusObject) {
    //    qDebug() << "~~ focusObjectChanged signal with focusObject==" << focusObject;
    //});


    webView->load(htmlPath);

    return app.exec();
}
