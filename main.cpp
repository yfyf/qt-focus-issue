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

    QObject::connect(qApp->inputMethod(), &QInputMethod::anchorRectangleChanged, [&]() {
        qDebug() << "~~ anchorRectangleChanged: " << qApp->inputMethod()->anchorRectangle();
    });

    QObject::connect(qApp->inputMethod(), &QInputMethod::cursorRectangleChanged, [&]() {
        qDebug() << "~~ cursorRectangleChanged: " << qApp->inputMethod()->cursorRectangle();
    });

    webView->load(htmlPath);

    return app.exec();
}
