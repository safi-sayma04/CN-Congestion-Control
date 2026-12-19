#include <cmath>
#include "CoDelQueue.h"
#include "inet/common/ModuleMixin.h"

namespace inet {

Define_Module(CoDelQueue);

simsignal_t CoDelQueue::sojournTimeSignal = cComponent::registerSignal("sojournTime");
simsignal_t CoDelQueue::codelDropSignal = cComponent::registerSignal("codelDrop");
simsignal_t CoDelQueue::codelQueueLengthSignal = cComponent::registerSignal("codelQueueLength");

void CoDelQueue::initialize(int stage)
{
    PacketQueue::initialize(stage);
    if (stage == INITSTAGE_LOCAL) {
        target = par("target");
        interval = par("interval");
        firstAboveTime = SIMTIME_ZERO;
        dropNext = SIMTIME_ZERO;
    }
}

void CoDelQueue::pushPacket(Packet *packet, const cGate *gate)
{
    // enqueue timestamp
    enqueueTime[packet->getId()] = simTime();
    PacketQueue::pushPacket(packet, gate);
    cComponent::emit(codelQueueLengthSignal, (long)getNumPackets());
}

simtime_t CoDelQueue::controlLaw(simtime_t t) const
{
    return t + interval / std::sqrt((double)count);
}

bool CoDelQueue::okToDrop(simtime_t sojourn, simtime_t now)
{

    if (sojourn < target || getNumPackets() <= 1) {
        firstAboveTime = SIMTIME_ZERO;
        return false;
    }
    if (firstAboveTime == SIMTIME_ZERO) {
        firstAboveTime = now + interval;
        return false;
    }
    return now >= firstAboveTime;
}

Packet *CoDelQueue::pullPacket(const cGate *gate)
{
    Enter_Method("pullPacket");
    simtime_t now = simTime();
    while (true) {
        Packet *packet = PacketQueue::pullPacket(gate);

        // sojourn time
        simtime_t sojourn = SIMTIME_ZERO;
        auto it = enqueueTime.find(packet->getId());
        if (it != enqueueTime.end()) {
            sojourn = now - it->second;
            enqueueTime.erase(it);
        }
        cComponent::emit(sojournTimeSignal, sojourn);

        bool drop = okToDrop(sojourn, now);
        bool doDrop = false;

        if (dropping) {
            if (!drop)
                dropping = false;               // delay normal hoyeche
            else if (now >= dropNext) {
                count++;
                dropNext = controlLaw(dropNext);
                doDrop = true;
            }
        }
        else if (drop) {
            dropping = true;

            count = (count > 2 && now - dropNext < 16 * interval) ? count - 2 : 1;
            dropNext = controlLaw(now);
            doDrop = true;
        }


        if (doDrop && !isEmpty()) {
            numCoDelDrops++;
            cComponent::emit(codelDropSignal, 1L);
            dropPacket(packet, CONGESTION);
            continue;
        }
        cComponent::emit(codelQueueLengthSignal, (long)getNumPackets());
        return packet;
    }
}

void CoDelQueue::finish()
{
    recordScalar("codelDrops", numCoDelDrops);
}

} // namespace inet



namespace inet {
namespace internal {

void refreshDisplayString(cModule *thisModule, const StringFormat::IResolver *thisModuleAsResolver)
{
    if (thisModule->hasPar("displayStringTextFormat")) {
        const char *fmt = thisModule->par("displayStringTextFormat").stringValue();
        if (fmt != nullptr && *fmt != '\0') {
            std::string text = StringFormat::formatString(fmt, thisModuleAsResolver);
            thisModule->getDisplayString().setTagArg("t", 0, text.c_str());
        }
    }
}

std::string doResolveExpression(cModule *thisModule, const char *expression)
{
    if (thisModule->hasPar(expression)) {
        cPar& p = thisModule->par(expression);
        return p.getType() == cPar::STRING ? p.stdstringValue() : p.str();
    }
    return "";
}

} // namespace internal
} // namespace inet
