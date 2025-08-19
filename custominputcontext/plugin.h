#ifndef CUSTOMINPUTCONTEXTPLUGIN_H
#define CUSTOMINPUTCONTEXTPLUGIN_H

#include <qpa/qplatforminputcontextplugin_p.h>

class CustomInputContextPlugin : public QPlatformInputContextPlugin
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID QPlatformInputContextFactoryInterface_iid FILE "custom.json")

public:
    QStringList keys() const;
    QPlatformInputContext *create(const QString&, const QStringList&) override;
};

#endif // CUSTOMINPUTCONTEXTPLUGIN_H
