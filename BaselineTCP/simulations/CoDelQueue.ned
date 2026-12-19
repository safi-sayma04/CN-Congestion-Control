package simulations;

import inet.queueing.contract.IPacketQueue;
import inet.queueing.queue.PacketQueue;

simple CoDelQueue extends PacketQueue like IPacketQueue
{
    parameters:
        @class(inet::CoDelQueue);
        dropperClass = default("inet::queueing::PacketAtCollectionBeginDropper");
        double target @unit(s) = default(5ms);
        double interval @unit(s) = default(100ms);
        @signal[sojournTime](type=simtime_t);
        @signal[codelDrop](type=long);
        @statistic[sojournTime](title="sojourn time"; record=vector,mean,max,histogram; unit=s);
        @statistic[codelDrop](title="CoDel drops"; record=count,vector(sum); interpolationmode=none);
        @signal[codelQueueLength](type=long);
@statistic[codelQueueLength](title="CoDel queue length"; record=timeavg,max,vector; interpolationmode=sample-hold);

}