#pragma once
#include "iwp/session.h"

// Model keys: idn, voltage, temperature
class HelloSession : public iwp::SessionBase
{
    Q_OBJECT
public:
    HelloSession(const Endpoints &endpoints, iwp::DeviceModel *model, QObject *parent = nullptr);

protected:
    void onStart() override;
};
