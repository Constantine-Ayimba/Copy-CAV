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

#include "LeadApp.h"
#include <inet/common/TimeTag_m.h>
#include <string>
using json = nlohmann::json;

Define_Module(LeadApp);
using namespace inet;

LeadApp::LeadApp()
{
    selfSource_ = nullptr;
    selfSender_ = nullptr;
}

LeadApp::~LeadApp()
{
    cancelAndDelete(selfSource_);
    cancelAndDelete(selfSender_);
}


void LeadApp::initialize(int stage)
{
    if (stage == inet::INITSTAGE_LOCAL){
        carlaInetManager = check_and_cast<CarlaInetManager*>(getModuleByPath("<root>.carlaInetManager"));
    }
    // avoid multiple initializations
    if (stage!=inet::INITSTAGE_APPLICATION_LAYER)
        return;


    sampling_time = par("sampling_time");
    selfSender_ = new cMessage("selfSender");
    selfSource_ = new cMessage("selfSource");
    localPort_ = par("localPort");
    destPort_ = par("destPort");
    pktSize_= par("PacketSize").intValue();
    actor_id = getParentModule()->getFullName();
    initTraffic_ = new cMessage("initTraffic");
    //scheduleAt(simTime(), initTraffic_);
    initTraffic();

}

void LeadApp::handleMessage(cMessage *msg){
    if (!(msg->isSelfMessage())){
        if(!strcmp(msg->getName(), "ChosenPacket"))
            sentFromServer(msg);
    }else{
        if(!strcmp(msg->getName(), "selfSource")){
            if(blnKeepAlive)sendTowPacket();
        }else if(!strcmp(msg->getName(), "initTraffic"))
            initTraffic();
    }
}
void LeadApp::initTraffic()
{
    std::string destAddress = par("destAddress").stringValue();
    cModule* destModule = findModuleByPath(par("destAddress").stringValue());
    if(destModule == nullptr){
        // this might happen when users are created dynamically
        EV << simTime() << "LeadApp::initTraffic - destination " << destAddress << " not found" << endl;

        simtime_t offset = 0.01; // TODO check value
        scheduleAt(simTime()+offset, initTraffic_);
        EV << simTime() << "LeadApp::initTraffic - the node will retry to initialize traffic in " << offset << " seconds " << endl;
    }else{
        delete initTraffic_;

        socket.setOutputGate(gate("socketOut"));
        socket.bind(localPort_);
        //int tos = par("tos");
        //if (tos != -1)
        //    socket.setTos(tos);

        simtime_t startTime = par("startTime");

        scheduleAt(simTime()+startTime, selfSource_);
        EV << "\t starting traffic in " << startTime << " seconds " << endl;
    }
}

void LeadApp::sentFromServer(cMessage *message){
    Packet* pPacket = check_and_cast<Packet*>(message);

    if (pPacket == 0){
        throw cRuntimeError("TowControl::sentFromCar - FATAL! Error when casting to inet packet");
    }
    // read Packet header

    auto carPack = pPacket->popAtFront<ChosenPacket>();
    json msg;
    msg["timestamp"] = simTime().dbl();
    msg["actor_id"] = actor_id;
    msg["user_defined"] = "{\"chosen_ID\": \""+std::to_string(carPack->getChosenCarID())+"\"}";
    json GotFromCarla=carlaInetManager->sendToAndGetFromCarla(msg);

    if(carPack->getChosenCarID()!=carlaCariD){
        blnKeepAlive=false;
        EV << "Sending delete message to carPack->getChosenCarID(): " << carPack->getChosenCarID() << " carlaCariD: " << carlaCariD << actor_id << endl;
    }

}

void LeadApp::sendTowPacket(){

    json msg;
    msg["timestamp"] = simTime().dbl();
    msg["actor_id"] = actor_id;
    msg["user_defined"] = "";

    json GotFromCarla=carlaInetManager->sendToAndGetFromCarla(msg);

    if(!strcmp(GotFromCarla.dump().c_str(), "{}")){
        return;
    }
    EV << "Message from CARLA " << GotFromCarla << endl;

    carlaCariD=GotFromCarla["carla_id"].get<int>();

    //json jsonResp = json::parse(static_cast<std::obj>(GotFromCarla));

    //if (destAddress_.isUnspecified())
    destAddress_ = L3AddressResolver().resolve(par("destAddress"));
    Packet* packet;
    if(GotFromCarla["Tow"].get<int>()==0){
        packet = new inet::Packet("carPacket");
        const auto& TowCar = makeShared<carPacket>();

        TowCar->setCarlaID(GotFromCarla["carla_id"].get<int>());
        TowCar->setPktTimestamp(GotFromCarla["timestamp"].get<double>());
        TowCar->setCarVelocity(GotFromCarla["velocity"].get<double>());
        TowCar->setCarRpmRatio(GotFromCarla["RpmRatio"].get<double>());
        TowCar->setChunkLength(B(pktSize_));
        packet->insertAtBack(TowCar);
    }else if(GotFromCarla["Tow"].get<int>()==1){
        packet = new inet::Packet("TowPacket");
        const auto& TowCar = makeShared<TowPacket>();
        TowCar->setCarlaID(GotFromCarla["carla_id"].get<int>());
        TowCar->setPktTimestamp(GotFromCarla["timestamp"].get<double>());
        TowCar->setX_ord(GotFromCarla["x_ord"].get<double>());
        TowCar->setY_ord(GotFromCarla["y_ord"].get<double>());
        TowCar->setY_ord(GotFromCarla["z_ord"].get<double>());
        TowCar->setVelocity(GotFromCarla["velocity"].get<double>());
        TowCar->setChunkLength(B(pktSize_));
        packet->insertAtBack(TowCar);
    }
    socket.sendTo(packet, destAddress_, destPort_);
    EV << "LeadApp::sendTowPacket - Car packet sent to " << destAddress_ << " @ " <<  destPort_ << " Tow?=" << GotFromCarla["Tow"].get<int>()<< endl;

    scheduleAt(simTime() + sampling_time, selfSource_);

}


