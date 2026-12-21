#pragma once
#include <QObject>

#include "iwp/ifactories.h"

// Example of a closed device plugin. It uses only the public SDK (iwp/*.h), like any open plugin.
// "apiVersion" in hello.json must be equal to IWP_API_VERSION of the IWP it is built with
// (iwp/sdk/include/iwp/version.h); otherwise the host does not load it.
class HelloPlugin : public QObject, public iwp::IDeviceFactory
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID IWP_DEVICE_FACTORY_IID FILE "hello.json")
    Q_INTERFACES(iwp::IDeviceFactory)
public:
    QString deviceId() const override { return QStringLiteral("example_hello"); }
    QString displayName() const override { return tr("Hello instrument (example)"); }
    QList<iwp::EndpointRole> endpointRoles() const override;
    iwp::SessionBase *createSession(const QHash<QString, iwp::IEndpoint *> &endpoints,
                                    iwp::DeviceModel *model) override;
    QWidget *createPage(iwp::DeviceModel *model, QWidget *parent) override;
};
