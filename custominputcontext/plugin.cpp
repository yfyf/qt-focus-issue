#include <custominputcontext.h>
#include <plugin.h>

QPlatformInputContext *CustomInputContextPlugin::create(const QString &system, const QStringList &paramList)
{
    Q_UNUSED(system);
    Q_UNUSED(paramList);
    return new CustomInputContext();
}

QStringList CustomInputContextPlugin::keys() const
{
    return { QStringLiteral("custom") };
}
