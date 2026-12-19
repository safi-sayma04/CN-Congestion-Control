#include "TcpEwmaNewReno.h"
#include "inet/transportlayer/tcp/TcpConnection.h"

namespace inet {
namespace tcp {

Register_Class(TcpEwmaNewReno);

TcpEwmaNewReno::TcpEwmaNewReno() : TcpNewReno()
{
    ewmaRttVector.setName("ewmaRtt");
    minRttVector.setName("minRtt");
    congestionVector.setName("congestionEvent");
}

void TcpEwmaNewReno::rttMeasurementComplete(simtime_t tSent, simtime_t tAcked)
{
    // INET er original SRTT/RTO hishab thakbe
    TcpNewReno::rttMeasurementComplete(tSent, tAcked);

    simtime_t sample = tAcked - tSent;
    if (sample <= SIMTIME_ZERO)
        return;

    // ---- Step 2: EWMA filter ----
    if (!ewmaInitialized) {
        ewmaRtt = sample;
        minRtt = sample;
        lastReduction = SIMTIME_ZERO;
        ewmaInitialized = true;
    }
    else {
        ewmaRtt = (1.0 - alpha) * ewmaRtt + alpha * sample;
        if (sample < minRtt)
            minRtt = sample;
    }


    {
        cContextSwitcher ctx(conn);
        ewmaRttVector.record(ewmaRtt);
        minRttVector.record(minRtt);
    }


    adjustSendingRate();
}

void TcpEwmaNewReno::adjustSendingRate()
{

    if (state->lossRecovery)
        return;

    simtime_t now = simTime();
    bool congested = ewmaRtt > (1.0 + beta) * minRtt;


    if (congested && now - lastReduction >= ewmaRtt) {
        uint32_t newCwnd = (uint32_t)(state->snd_cwnd * decrease);
        uint32_t minCwnd = 2 * state->snd_mss;
        if (newCwnd < minCwnd)
            newCwnd = minCwnd;

        state->snd_cwnd = newCwnd;
        state->ssthresh = newCwnd;
        lastReduction = now;

        conn->emit(cwndSignal, state->snd_cwnd);
        conn->emit(ssthreshSignal, state->ssthresh);

        cContextSwitcher ctx(conn);
        congestionVector.record(1);

        EV_INFO << "EWMA congestion: ewmaRtt=" << ewmaRtt * 1000 << "ms minRtt="
                << minRtt * 1000 << "ms -> cwnd=" << state->snd_cwnd << "\n";
    }

}

} // namespace tcp
} // namespace inet
