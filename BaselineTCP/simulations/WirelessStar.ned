package simulations;

import inet.networklayer.configurator.ipv4.Ipv4NetworkConfigurator;
import inet.node.inet.WirelessHost;
import inet.node.inet.StandardHost;
import inet.node.wireless.AccessPoint;
import inet.physicallayer.wireless.ieee80211.packetlevel.Ieee80211ScalarRadioMedium;

network WirelessStar
{
    parameters:
        int numClients = default(10);

        @display("bgb=800,800");
    submodules:

        configurator: Ipv4NetworkConfigurator {
            @display("p=80,50");
        }

        radioMedium: Ieee80211ScalarRadioMedium {
            @display("p=80,192");
        }

        ap: AccessPoint {
            @display("p=400,400");
        }

        server: StandardHost {
            @display("p=700,400");
        }

        client[numClients]: WirelessHost;
    connections:

        ap.ethg++ <--> {  datarate = 100Mbps; delay = 1ms; } <--> server.ethg++;
}
