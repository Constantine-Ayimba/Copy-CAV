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

#ifndef __OMNET_SIDE_FOLLOWAPP_H_
#define __OMNET_SIDE_FOLLOWAPP_H_

#include <omnetpp.h>
#include "inet/common/InitStages.h"
#include "/data/ayimba/carla_inet/omnet_side/src/carlainet/carlainet.h"
#include "inet/networklayer/common/L3Address.h"
#include "inet/transportlayer/contract/udp/UdpSocket.h"
#include "inet/networklayer/common/L3AddressResolver.h"
#include "apps/wtow/WayPacket_m.h"
#include "apps/wtow/TowPacket_m.h"
#include "apps/wtow/FollowPacket_m.h"

using namespace omnetpp;
using namespace inet;

/**
 * TODO - Generated class
 */
class FollowApp : public cSimpleModule{
        inet::UdpSocket socket;

        omnetpp::cMessage* selfSource_;
        omnetpp::cMessage *selfSender_;

        omnetpp::cMessage *initTraffic_;

        omnetpp::simtime_t sampling_time;
        int localPort_;
        int destPort_;
        int pktSize_;

        unsigned int carlaCariD;
        bool blnKeepAlive=true;
        bool EndSim=false;

        void initTraffic();
        void writeLog(std::string strLog);
        void sendFollowPacket();
        void sentFromServer(cMessage *msg);

        const char* actor_id;
        L3Address destAddress_;
    public:
        ~FollowApp();
        FollowApp();
    protected:
        virtual void initialize(int stage) override;
        virtual int numInitStages() const override { return inet::NUM_INIT_STAGES; }
        virtual void handleMessage(cMessage *msg) override;

  private:
    CarlaInetManager *carlaInetManager = nullptr;
};

#endif
