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
#include <iostream>
#include <sstream>
#include <stdio.h>
#include <stdlib.h>
#include "FollowApp.h"

using json = nlohmann::json;

Define_Module(FollowApp);
using json = nlohmann::json;

using namespace inet;

FollowApp::FollowApp()
{
    selfSource_ = nullptr;
    selfSender_ = nullptr;
}

FollowApp::~FollowApp()
{
    cancelAndDelete(selfSource_);
    cancelAndDelete(selfSender_);
}


void FollowApp::initialize(int stage)
{
    if (stage == inet::INITSTAGE_LOCAL){
        carlaInetManager = check_and_cast<CarlaInetManager*>(getModuleByPath("<root>.carlaInetManager"));
    }
    // avoid multiple initializations
    if (stage!=inet::INITSTAGE_APPLICATION_LAYER)
        return;
    if (stage != inet::INITSTAGE_LAST){

    }
    sampling_time = par("sampling_time");
    selfSender_ = new cMessage("selfSender");
    selfSource_ = new cMessage("selfSource");
    localPort_ = par("localPort").intValue();
    destPort_ = par("destPort");
    pktSize_= par("PacketSize").intValue();
    actor_id = getParentModule()->getFullName();

    initTraffic_ = new cMessage("initTraffic");
    //scheduleAt(simTime(), initTraffic_);
    initTraffic();


}
void FollowApp::initTraffic(){
    std::string destAddress = par("destAddress").stringValue();
    cModule* destModule = findModuleByPath(par("destAddress").stringValue());
    if(destModule == nullptr){
        // this might happen when users are created dynamically
        EV << simTime() << "FollowApp::initTraffic - destination " << destAddress << " not found" << endl;

        simtime_t offset = 0.01; // TODO check value
        scheduleAt(simTime()+offset, initTraffic_);
        EV << simTime() << "FollowApp::initTraffic - the node will retry to initialize traffic in " << offset << " seconds " << endl;
    }else{
        delete initTraffic_;

        socket.setOutputGate(gate("socketOut"));
        socket.bind(localPort_);
        //int tos = par("tos");
        //if (tos != -1)
        //    socket.setTos(tos);

        simtime_t startTime = par("startTime");

        scheduleAt(simTime()+startTime, selfSource_);
        EV << "\t FollowApp::initTraffic - starting traffic in " << startTime << " seconds " << endl;
    }
}
void FollowApp::writeLog(std::string strLog){
    char filename[] = "/data/ayimba/carla_inet/carla_side/carpos";
    std::fstream appendFileToWorkWith;
    appendFileToWorkWith.open(filename, std::fstream::in | std::fstream::out | std::fstream::app);
    // If file does not exist, Create new file
    if(!appendFileToWorkWith){
        appendFileToWorkWith.open(filename,  std::fstream::in | std::fstream::out | std::fstream::trunc);
        appendFileToWorkWith << strLog << "";
        appendFileToWorkWith.close();
    }else{
        appendFileToWorkWith << strLog << "";
        appendFileToWorkWith.close();
    }
}
void FollowApp::handleMessage(cMessage *msg){
    if (!(msg->isSelfMessage())){
        if(!strcmp(msg->getName(), "WayPacket")){
            Packet* pPacket = check_and_cast<Packet*>(msg);
            auto wayPack = pPacket->popAtFront<WayPacket>();
            const char* retString=wayPack->getJsonString();

            json jsonResp = json::parse(retString);
            EV << "Received from server " << jsonResp << endl;

            std::stringstream ss;
            std::string strPoints="";
            std::string strPointer="";
            for (auto& elem : jsonResp){
                if(elem["EndSim"]=="1"){
                    EndSim=true;
                    break;
                }
                ss<< elem["timestamp"] << "\t" << elem["x_ord"] << "\t" << elem["y_ord"] << "\t" << elem["z_ord"] << "\n";
                strPoints+=ss.str();
                ss.str(std::string());
            }

            if(!EndSim && !strcmp(retString, "[{\"EndSim\":\"0\"}]")) return;

            json msg;
            msg["timestamp"] = simTime().dbl();
            msg["actor_id"] = actor_id;
            msg["user_defined"] = retString;
            json GotFromCarla=carlaInetManager->sendToAndGetFromCarla(msg);

            EV << "GOT FROM CARLA " << GotFromCarla << endl;

            ///*
            if(GotFromCarla["SPACE"].get<double>()>0.0 || GotFromCarla["END"].get<double>()==1.0){
                Packet* packet = new inet::Packet("FollowPacket");
                const auto& FollowCar = makeShared<FollowPacket>();
                FollowCar->setPktTimestamp(GotFromCarla["timestamp"].get<double>());
                FollowCar->setTimeStarted(GotFromCarla["StartedAt"].get<double>());
                FollowCar->setFollowSpeed(GotFromCarla["velocity"].get<double>());
                FollowCar->setEnd(GotFromCarla["END"].get<double>());
                FollowCar->setSpacing(GotFromCarla["SPACE"].get<double>());
                FollowCar->setChunkLength(B(pktSize_));
                packet->insertAtBack(FollowCar);

                socket.sendTo(packet, destAddress_, destPort_);
            }

            //*/
        }
    }else{
        if(!strcmp(msg->getName(), "selfSource")){
            json msg;
            msg["timestamp"] = simTime().dbl();
            msg["actor_id"] = actor_id;
            msg["user_defined"] = "";
            json GotFromCarla=carlaInetManager->sendToAndGetFromCarla(msg);
            destAddress_ = L3AddressResolver().resolve(par("destAddress"));
            if(GotFromCarla["END"].get<double>()>0.0){
                if(EndSim){
                    endSimulation();
                }
                Packet* packet = new inet::Packet("FollowPacket");
                const auto& FollowCar = makeShared<FollowPacket>();
                FollowCar->setPktTimestamp(GotFromCarla["timestamp"].get<double>());
                FollowCar->setTimeStarted(GotFromCarla["StartedAt"].get<double>());
                FollowCar->setFollowSpeed(GotFromCarla["velocity"].get<double>());
                FollowCar->setEnd(GotFromCarla["END"].get<double>());
                FollowCar->setSpacing(GotFromCarla["SPACE"].get<double>());
                FollowCar->setChunkLength(B(pktSize_));
                packet->insertAtBack(FollowCar);

                socket.sendTo(packet, destAddress_, destPort_);
            }else{
                Packet* packet = new inet::Packet("TailPacket");
                const auto& TowCar = makeShared<TowPacket>();
                TowCar->setCarlaID(GotFromCarla["carla_id"].get<int>());
                TowCar->setPktTimestamp(GotFromCarla["timestamp"].get<double>());
                TowCar->setX_ord(GotFromCarla["x_ord"].get<double>());
                TowCar->setY_ord(GotFromCarla["y_ord"].get<double>());
                TowCar->setY_ord(GotFromCarla["z_ord"].get<double>());
                TowCar->setChunkLength(B(pktSize_));
                packet->insertAtBack(TowCar);
                socket.sendTo(packet, destAddress_, destPort_);
                EV << "FollowApp::sendTailPacket - Car packet sent to " << destAddress_ << " @ " <<  destPort_ << " Tow?=" << GotFromCarla["Tow"].get<int>()<< endl;
            }
            scheduleAt(simTime()+sampling_time, selfSource_);
        }else if(!strcmp(msg->getName(), "initTraffic"))
            initTraffic();
    }
}
