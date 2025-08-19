#include <QObject>
#include <QDebug>
#include <QGuiApplication>
#include <QKeyEvent>
#include <QPointer>
#include <qpa/qplatforminputcontext.h>

class CustomInputContext : public QPlatformInputContext
{
    Q_OBJECT
public:
    CustomInputContext();
    ~CustomInputContext();

    bool isValid() const override;
    void setFocusObject(QObject *object) override;
    bool isInputPanelVisible() const override;

private:
    QPointer<QObject> m_focusObject;
};

