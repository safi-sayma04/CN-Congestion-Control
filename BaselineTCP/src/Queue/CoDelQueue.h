#ifndef CODELQUEUE_H
#define CODELQUEUE_H

#include <unordered_map>
#include "inet/queueing/queue/PacketQueue.h"

namespace inet {

class CoDelQueue : public queueing::PacketQueue
{
  protected:
    simtime_t target;      // default 5ms
    simtime_t interval;    // default 100ms

    std::unordered_map<long, simtime_t> enqueueTime;
    simtime_t firstAboveTime;
    simtime_t dropNext;
    bool dropping = false;
    unsigned int count = 0;
    unsigned int lastCount = 0;
    long numCoDelDrops = 0;

    static simsignal_t sojournTimeSignal;
    static simsignal_t codelDropSignal;
    static simsignal_t codelQueueLengthSignal;

    virtual void initialize(int stage) override;
    virtual void finish() override;
    bool okToDrop(simtime_t sojourn, simtime_t now);
    simtime_t controlLaw(simtime_t t) const;

  public:
    virtual void pushPacket(Packet *packet, const cGate *gate) override;
    virtual Packet *pullPacket(const cGate *gate) override;
};

} // namespace inet

#endif
