#include "helloplugin.h"

#include "iwp/keyvaluepage.h"
#include "hellosession.h"

QList<iwp::EndpointRole> HelloPlugin::endpointRoles() const
{
    // One SCPI channel: TCP, a serial port, or the "Simulator" transport for a test without hardware.
    iwp::EndpointRole scpi;
    scpi.role = QStringLiteral("scpi");
    scpi.kind = QStringLiteral("scpi");
    scpi.description = tr("SCPI command channel");
    scpi.defaults = {{"terminator", "LF"}};
    return {scpi};
}

iwp::SessionBase *HelloPlugin::createSession(const QHash<QString, iwp::IEndpoint *> &endpoints,
                                             iwp::DeviceModel *model)
{
    return new HelloSession(endpoints, model);
}

QWidget *HelloPlugin::createPage(iwp::DeviceModel *model, QWidget *parent)
{
    // The SDK's generic page: status and a table of the model values. Enough for a start.
    return new iwp::KeyValuePage(model, parent);
}
