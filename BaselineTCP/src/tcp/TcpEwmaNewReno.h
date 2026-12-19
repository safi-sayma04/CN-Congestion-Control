#ifndef INET_TCPEWMANEWRENO_H
#define INET_TCPEWMANEWRENO_H

#include "inet/transportlayer/tcp/flavours/TcpNewReno.h"

namespace inet {
namespace tcp {


class TcpEwmaNewReno : public TcpNewReno
{
  protected:
    double alpha = 0.10;   // EWMA smoothing factor
    double beta  = 0.50;   // congestion threshold: ewmaRtt > (1+beta) * minRtt
    double decrease = 0.85; // congestion hole cwnd = cwnd * decrease

    simtime_t ewmaRtt;
    simtime_t minRtt;
    simtime_t lastReduction;
    bool ewmaInitialized = false;

    cOutVector ewmaRttVector;
    cOutVector minRttVector;
    cOutVector congestionVector;

    virtual void rttMeasurementComplete(simtime_t tSent, simtime_t tAcked) override;
    virtual void adjustSendingRate();

  public:
    TcpEwmaNewReno();
};

} // namespace tcp
} // namespace inet

#endif
