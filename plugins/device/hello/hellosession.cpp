#include "hellosession.h"

static const QString kScpi = QStringLiteral("scpi");

HelloSession::HelloSession(const Endpoints &endpoints, iwp::DeviceModel *model, QObject *parent)
    : SessionBase(endpoints, model, parent)
{
    poll("voltage", 500, kScpi, "MEAS:VOLT?", [this](const iwp::Response &r) {
        if (r.ok)
            this->model()->update("voltage", r.toDouble(), kScpi);
    });
    poll("temperature", 1000, kScpi, "MEAS:TEMP?", [this](const iwp::Response &r) {
        if (r.ok)
            this->model()->update("temperature", r.toDouble(), kScpi);
    });
}

void HelloSession::onStart()
{
    query(kScpi, "*IDN?", [this](const iwp::Response &r) {
        if (!r.ok) {
            fail(tr("No answer to *IDN?: %1").arg(r.error));
            return;
        }
        model()->update("idn", r.text(), kScpi);
        setRunning();   // starts the polling
    }, 0, 2000);
}
