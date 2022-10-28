//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU Lesser General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
// 
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU Lesser General Public License for more details.
// 
// You should have received a copy of the GNU Lesser General Public License
// along with this program.  If not, see http://www.gnu.org/licenses/.
// 

package simu5g.simulations.NR.carla;

import inet.tutorials.configurator.Eth100MLong;
import inet.networklayer.configurator.ipv4.Ipv4NetworkConfigurator;
import inet.networklayer.ipv4.RoutingTableRecorder;
import inet.node.ethernet.Eth10G;
import inet.node.ethernet.Eth100M;
import inet.node.inet.Router;
import inet.node.inet.StandardHost;
import simu5g.common.binder.Binder;
import simu5g.common.carrierAggregation.CarrierAggregation;
import simu5g.nodes.Upf;
import simu5g.nodes.NR.gNodeB;
import simu5g.nodes.NR.NRUe;
import simu5g.nodes.backgroundCell.BackgroundCell;
import simu5g.world.radio.LteChannelControl;
import carlainet.CarlaInetManager;
import simu5g.nodes.cars.CarlaCar;

// SingleCell_standalone
//
// This network represents the deployment option 3 in 3GPP 38.801
//
network CarlaTow
{
    parameters:
        double playgroundSizeX @unit(m); // x size of the area the nodes are in (in meters)
        double playgroundSizeY @unit(m); // y size of the area the nodes are in (in meters)
        double playgroundSizeZ @unit(m); // z size of the area the nodes are in (in meters)
        @display("bgb=-600,-500,white");

        int numUe = default(1);
        int numBgUes = default(0);
        int numInitialCars = default(1);
        bool withBgBackhaul = default(false);

        double bitErrorRate = default(0);
        double todDistance @unit(m) @display("i=block/network2;p=-600,-500;b=100,100,rect") = default(1km);
    submodules:
        channelControl: LteChannelControl {
            @display("p=568.264,857.41595;is=s");
        }
        routingRecorder: RoutingTableRecorder {
            @display("p=301.19998,839.344;is=s");
        }
        configurator: Ipv4NetworkConfigurator {
            config = xmldoc("demo.xml");
            @display("p=1036.9839,744.78296;is=s");
        }
        binder: Binder {
            @display("p=120.479996,931.712;is=s");
        }
        carrierAggregation: CarrierAggregation {
            @display("p=210.84,931.712;is=s");
        }
        server: StandardHost {
            @display("p=1008.016,116.464;is=n;i=device/server");
        }
        router: Router {
            @display("p=771.07196,114.45599;i=device/smallrouter;is=s");
        }
        upf: Upf {
            @display("p=527.35,116.9125;is=s");
        }
        gnb1: gNodeB {
            //@display("p=210.84,435.736;is=vl");
            //@display("p=-540,400");
            @display("p=-420,187.5");
        }
        gnb2: gNodeB {
            //@display("p=210.84,435.736;is=vl");
            //@display("p=-540,-450");
            @display("p=-420,-237.5");
        }
        gnb3: gNodeB {
            //@display("p=210.84,435.736;is=vl");
            //@display("p=420,-450");
            @display("p=300,-237.5");
        }
        gnb4: gNodeB {
            //@display("p=210.84,435.736;is=vl");
            //@display("p=420,400");
            @display("p=300,187.5");
        }
        car[numInitialCars]: CarlaCar {
            @display("p=540,330");
        }
//		Follower: CarlaCar {
//            @display("p=540,330");
//        }

//        for i=0..numBgUes-1 {
//    		bgUe[0:numBgUes-1].mobility.initialX= uniform(-1000m, 1000m);
//		}
//        

        carlaInetManager: CarlaInetManager {
            @display("p=1006.22595,562.43195;is=s");
        }

        bgBhClient: StandardHost if withBgBackhaul {
            @display("p=771,291;is=s");
        }

    connections:
        server.pppg++ <--> Eth10G {  ber = parent.bitErrorRate; length = parent.todDistance;@display("ls=white"); } <--> router.pppg++;
        router.pppg++ <--> Eth10G { @display("ls=white"); } <--> upf.filterGate;
        if withBgBackhaul {
            bgBhClient.ethg++ <--> Eth10G { @display("ls=white"); } <--> router.ethg++;
        }

        upf.pppg++ <--> Eth10G { @display("ls=white"); } <--> gnb1.ppp;
        upf.pppg++ <--> Eth10G { @display("ls=white"); } <--> gnb2.ppp;
        upf.pppg++ <--> Eth10G { @display("ls=white"); } <--> gnb3.ppp;
        upf.pppg++ <--> Eth10G { @display("ls=white"); } <--> gnb4.ppp;
		//# X2 connections
        gnb1.x2++ <--> Eth10G { @display("ls=white"); } <--> gnb2.x2++;
        gnb1.x2++ <--> Eth10G { @display("ls=white"); } <--> gnb3.x2++;
        gnb1.x2++ <--> Eth10G { @display("ls=white"); } <--> gnb4.x2++;
        gnb2.x2++ <--> Eth10G { @display("ls=white"); } <--> gnb3.x2++;
        gnb2.x2++ <--> Eth10G { @display("ls=white"); } <--> gnb4.x2++;
        gnb3.x2++ <--> Eth10G { @display("ls=white"); } <--> gnb4.x2++;


}
