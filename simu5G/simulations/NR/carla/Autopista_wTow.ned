//
//                  Simu5G
//
// Authors: Giovanni Nardini, Giovanni Stea, Antonio Virdis (University of Pisa)
//
// This file is part of a software released under the license included in file
// "license.pdf". Please read LICENSE and README files before using it.
// The above files and the present reference are part of the software itself,
// and cannot be removed from it.
//

package simu5g.simulations.NR.carla;

import inet.networklayer.configurator.ipv4.Ipv4NetworkConfigurator;
import inet.networklayer.ipv4.RoutingTableRecorder;
import inet.node.ethernet.Eth10G;
import simu5g.world.radio.LteChannelControl;
import simu5g.common.binder.Binder;
import simu5g.common.carrierAggregation.CarrierAggregation;
import simu5g.nodes.Upf;
import simu5g.nodes.NR.gNodeB;
import simu5g.nodes.NR.NRUe;
import simu5g.nodes.mec.MECHost;
import simu5g.nodes.mec.MECOrchestrator.MecOrchestrator;
import simu5g.nodes.mec.UALCMP.UALCMP;

import simu5g.nodes.cars.NRCar;

import org.car2x.veins.subprojects.veins_inet.VeinsInetManager;

network Autopista_wTow
{
    parameters:
        @display("i=block/network2;bgb=3000,2000;bgi=background/pisa");
        int numUes = default(0);

        double playgroundSizeX @unit(m); // x size of the area the nodes are in (in meters)
        double playgroundSizeY @unit(m); // y size of the area the nodes are in (in meters)
        double playgroundSizeZ @unit(m); // z size of the area the nodes are in (in meters)

    submodules:

        routingRecorder: RoutingTableRecorder {
            @display("p=49.621876,443.67795;is=s");
        }
        configurator: Ipv4NetworkConfigurator {
            @display("p=49.621876,525.4081;is=s");
        }

        //# Veins manager module
        veinsManager: VeinsInetManager {
            @display("p=50,227;is=s");
        }

        channelControl: LteChannelControl {
            @display("p=49.621876,364.86673;is=s");
        }
        binder: Binder {
            @display("p=49.621876,653.8412;is=s");
        }
        carrierAggregation: CarrierAggregation {
            @display("p=49.621876,732.6524;is=s");
        }
        upf: Upf {
            @display("p=1281.412,732.6524;is=s");
        }
        iUpf: Upf {
            @display("p=1088.7623,732.6524;is=s");
        }
        gNodeB1: gNodeB {
            @display("p=875.6802,732.6524;is=l");
        }

        //# MEC module
        mecHost: MECHost {
            @display("p=1088.7623,627.5708;is=s");
        }

        mecOrchestrator: MecOrchestrator {
            @display("p=1278.493,548.7596;is=s");
        }

        ualcmp: UALCMP {
            @display("p=1281.412,642.16547;i=device/smallrouter;is=s");
        }
		//# submodule vector to store all cars - will be filled dynamically during simulations
        car[0]: NRCar {
            @display("p=1958.6046,1293.0876;i=device/car;is=vs");
        }
    connections allowunconnected:

        upf.pppg++ <--> Eth10G <--> iUpf.pppg++;
        iUpf.pppg++ <--> Eth10G <--> gNodeB1.ppp;
        ualcmp.ppp++ <--> Eth10G <--> upf.filterGate;

        ualcmp.toMecOrchestrator --> mecOrchestrator.fromUALCMP;
        ualcmp.fromMecOrchestrator <-- mecOrchestrator.toUALCMP;

        mecHost.ppp++ <--> Eth10G <--> iUpf.pppg++;
}
