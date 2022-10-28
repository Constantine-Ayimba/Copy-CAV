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

#include <cmath>
#include <inet/common/TimeTag_m.h>
#include "apps/wtow/TowControl.h"
#include <fstream>
#include <string>
#include <iostream>
#include <sstream>
#include <stdio.h>
#include <stdlib.h>
#include <chrono>
#include <thread>



#define round(x) floor((x) + 0.5)

Define_Module(TowControl);
using namespace inet;
using namespace std::this_thread; // sleep_for, sleep_until
using namespace std::chrono; // nanoseconds, system_clock, seconds
std::vector<std::vector<double>> TowControl::carPackQ;
std::map<double,std::vector<double>> TowControl::carTowQ;
std::map<std::string,inet::UdpSocket> TowControl::CarSocks;

std::map<int,bool> TowControl::writtenCar;
bool TowControl::blnCarChosen=false;
int  TowControl::ChosenCarID=-1;
int TowControl::epsilon_Act=-1;
double TowControl::epsilon_Val=1.0;
int TowControl::pick_Value=0.0;
unsigned int TowControl::end_Sims=0;

TowControl::TowControl()
{
    selfSource_ = nullptr;
    selfSender_ = nullptr;
}

TowControl::~TowControl()
{
    cancelAndDelete(selfSource_);
    cancelAndDelete(selfSender_);
}

void TowControl::initialize(int stage)
{
    EV << "TowControl initialize: stage " << stage << endl;

    cSimpleModule::initialize(stage);

    // avoid multiple initializations
    if (stage!=inet::INITSTAGE_APPLICATION_LAYER)
        return;


    sampling_time = par("sampling_time");
    selfSender_ = new cMessage("selfSender");
    selfSource_ = new cMessage("selfSource");
    localPort_ = par("localPort");
    destPort_ = par("destPort");
    pktSize_= par("PacketSize").intValue();
    std::ofstream ofs("CarComparator", std::ofstream::trunc);
    std::ofstream offCar("/data/ayimba/carla_inet/carla_side/carpos", std::ofstream::trunc);
    std::ofstream offTail("Follow_Log", std::ofstream::trunc);
    std::ofstream offLead("Lead_Log", std::ofstream::trunc);
    //std::ofstream offRewards("reward_me", std::ofstream::trunc);
    scheduleAt(simTime()+par("pickTime"), selfSender_);
    initTraffic_ = new cMessage("initTraffic");
    initTraffic();
}

void TowControl::handleMessage(cMessage *msg){

    if (!strcmp(msg->getName(), "selfSender")){
        if(!blnCarChosen){
            FILE *process;
            char buff[1024];
            process = popen("./ChooseLeader.py", "r");
            if (process != NULL) {
                while (!feof(process)) {
                    fgets(buff, sizeof(buff), process);
                }
                pclose(process);
            }


            char *token = std::strtok(buff, " ");
            EV << "TowControl::handleMessage - BUFFER " << buff << endl;
            //*
            // Keep printing tokens while one of the
            // delimiters present in str[].
            std::vector<char*> tokenVec;
            tokenVec.push_back(buff);
            while (token != NULL){
                printf("%s\n", token);
                token = std::strtok(NULL, " ");
                tokenVec.push_back(token);
                EV << "TowControl::handleMessage - TOKEN " << token << endl;
            }
            //*/
            ChosenCarID=atoi(tokenVec[0]);
            epsilon_Act=atoi(tokenVec[1]);
            epsilon_Val=atof(tokenVec[2]);
            pick_Value=atoi(tokenVec[3]);
            blnCarChosen=true;
        }
        EV << "TowControl::handleMessage - Sending Control Packet with ID " << ChosenCarID << ", Epsilon " << epsilon_Val << endl;
        sendCtrlPacket();
    }else if (!strcmp(msg->getName(), "TailPacket")){
        EV << "TowControl::handleMessage - TAIL Packet received " << msg << endl;
        sendTailPacket("");
    }else if (!strcmp(msg->getName(), "carPacket")){
        EV << "TowControl::handleMessage - Got from Car " << msg << endl;
        sentFromCar(msg);
    }else if (!strcmp(msg->getName(), "TowPacket")){
        EV << "TowControl::handleMessage - Tow Packet received " << msg << endl;
        FromTowCar(msg);
    }else if(!strcmp(msg->getName(), "initTraffic")){
        initTraffic();
    }else if(!strcmp(msg->getName(), "FollowPacket")){
        EV << "TowControl::handleMessage - FOLLOW Packet received " << msg << endl;
        recordFollowLog(msg);
    }
}

void TowControl::initTraffic()
{
    int port = par("localPort");
    EV << "TowControl::initialize - binding to port: local:" << port << endl;
    if (port != -1)
    {
        socket.setOutputGate(gate("socketOut"));
        socket.bind(port);
    }
}
void TowControl::FromTowCar(cMessage *msg){
    if (msg->isSelfMessage())
                return;
    Packet* pPacket = check_and_cast<Packet*>(msg);

    if (pPacket == 0)
    {
        throw cRuntimeError("TowControl::sentFromCar - FATAL! Error when casting to inet packet");
    }

    // read Packet header
    auto towPack = pPacket->popAtFront<TowPacket>();
    std::vector<double> towSpecs={towPack->getPktTimestamp().dbl(),towPack->getX_ord(),towPack->getY_ord(),towPack->getZ_ord()};
    carTowQ[towPack->getPktTimestamp().dbl()]=towSpecs;
    recordLeadLog(towPack->getPktTimestamp().dbl(),towPack->getVelocity());
    EV << "TowControl::FromTowCar - CarTowQ.size():" << carTowQ.size() << endl;
    if(!selfSource_->isScheduled())scheduleAt(simTime() + sampling_time, selfSource_);
}
void TowControl::sentFromCar(cMessage *msg){
    if (msg->isSelfMessage())
            return;
    Packet* pPacket = check_and_cast<Packet*>(msg);

    if (pPacket == 0)
    {
        throw cRuntimeError("TowControl::sentFromCar - FATAL! Error when casting to inet packet");
    }

    // read Packet header
    auto carPack = pPacket->popAtFront<carPacket>();
    std::vector<double> carSpecs={static_cast<double>(carPack->getCarlaID()),carPack->getPktTimestamp(),carPack->getCarVelocity(),carPack->getCarRpmRatio()};
    carPackQ.push_back(carSpecs);
    EV << "TowControl::sentFromCar Time: " << carPack->getPktTimestamp() << ", Car ID: " << carPack->getCarlaID()  << ", velocity " << carPack->getCarVelocity() <<" - Tow Control sent \n";
    if(simTime()>=29.5 && simTime()<=30.5){
        chooseLeader(carPackQ);
    }
}
bool SortCol( const std::vector<double>& v1,const std::vector<double>& v2 )
{
    return v1[0] < v2[0];
}
void TowControl::chooseLeader(std::vector<std::vector<double>> &speedStats){
    int firstCar=-1;
    double speedSum;int SpeedCount;
    double squareSpeeds;double diffMeans;double carRPM;
    std::vector<double> carSpeedAvg;
    std::vector<std::vector<double>> carStats={};
    std::vector<std::vector<double>> carSquareSpeeds={};
    std::vector<std::vector<double>> carStdDeviations={};
    std::sort(speedStats.begin(), speedStats.end(), SortCol);
    for(unsigned int i = 0; i < speedStats.size(); i++){
        if(firstCar!=static_cast<int>(speedStats[i][0])){
            if(firstCar!=-1){
                if(SpeedCount>0){
                    carSpeedAvg={static_cast<double>(firstCar),(speedSum/SpeedCount),(squareSpeeds/SpeedCount),sqrt((squareSpeeds/SpeedCount)-((speedSum/SpeedCount)*(speedSum/SpeedCount))),carRPM};
                }else{
                    carSpeedAvg={static_cast<double>(firstCar),0.0,0.0,0.0,carRPM};
                }
                carStats.push_back(carSpeedAvg);
            }
            firstCar=static_cast<int>(speedStats[i][0]);carRPM=speedStats[i][3];
            speedSum=0.0;SpeedCount=0;squareSpeeds=0.0;
        }
        speedSum+=speedStats[i][2];squareSpeeds+=speedStats[i][2]*speedStats[i][2];SpeedCount++;
    }
    if(SpeedCount>0){
        carSpeedAvg={static_cast<double>(firstCar),(speedSum/SpeedCount),(squareSpeeds/SpeedCount),sqrt((squareSpeeds/SpeedCount)-((speedSum/SpeedCount)*(speedSum/SpeedCount))),carRPM};
    }else{
        carSpeedAvg={static_cast<double>(firstCar),0.0,0.0,0.0,carRPM};
    }
    carStats.push_back(carSpeedAvg);


    std::map<int,bool>::iterator it;

    for(unsigned int i = 0; i < carStats.size(); i++){
        std::stringstream ss;
        try{
            it = writtenCar.find(static_cast<int>(carStats[i][0]));
            if (it == writtenCar.end()){
                writtenCar[static_cast<int>(carStats[i][0])]=true;
                ss << carStats[i][0] << "\t" << ((carStats[i][1]*carStats[i][1])/carStats[i][2])*(carStats[i][3]/3.0) << "\t" << carStats[i][4];
                writeLog(ss.str());
                EV << "TowControl::chooseLeader Car ID: " << carStats[i][0] << ", RpmRatio: " << carStats[i][4] << ", Chai: " << ((carStats[i][1]*carStats[i][1])/carStats[i][2])*(carStats[i][3]/3.0) << " \n";
                EV << "========================================" << endl;
            }
        }catch(...){
            EV << simTime() << " Error on exiting car" << endl;
        }
    }
}
void TowControl::writeLog(std::string strLog){
    char filename[] = "./CarComparator";
    std::fstream appendFileToWorkWith;
    appendFileToWorkWith.open(filename, std::fstream::in | std::fstream::out | std::fstream::app);
    // If file does not exist, Create new file
    if(!appendFileToWorkWith){
        appendFileToWorkWith.open(filename,  std::fstream::in | std::fstream::out | std::fstream::trunc);
        appendFileToWorkWith << strLog << "\n";
        appendFileToWorkWith.close();
    }else{
        appendFileToWorkWith << strLog << "\n";
        appendFileToWorkWith.close();
    }
}

void TowControl::recordFollowLog(omnetpp::cMessage *msg){
    std::stringstream ss;
    std::stringstream ss2;
    Packet* pPacket = check_and_cast<Packet*>(msg);

    if (pPacket == 0){
        throw cRuntimeError("TowControl::recordFollowLog - FATAL! Error when casting to inet packet");
    }

    // read Packet header
    auto followPack = pPacket->popAtFront<FollowPacket>();
    ss << round(followPack->getPktTimestamp()*1000)/1000 << "\t" << round(followPack->getSpacing()*1000)/1000 << "\t" << round(followPack->getFollowSpeed()*1000)/1000;
    std::string strLog=ss.str();ss.str(std::string());

    char filename[] = "./Follow_Log";
    std::fstream appendFileToWorkWith;
    appendFileToWorkWith.open(filename, std::fstream::in | std::fstream::out | std::fstream::app);
    // If file does not exist, Create new file
    if(!appendFileToWorkWith){
        appendFileToWorkWith.open(filename,  std::fstream::in | std::fstream::out | std::fstream::trunc);
        appendFileToWorkWith << strLog << "\n";
        appendFileToWorkWith.close();
    }else{
        appendFileToWorkWith << strLog << "\n";
        appendFileToWorkWith.close();
    }
    if(followPack->getEnd()==1){
        end_Sims=1;
        ///*
        char fileReward[]="./reward_me";std::fstream appendFileRewards;
        appendFileRewards.open(fileReward, std::fstream::in | std::fstream::out | std::fstream::app);

        if(!appendFileRewards){
            appendFileRewards.open(fileReward,  std::fstream::in | std::fstream::out | std::fstream::trunc);
            appendFileRewards << "./RewardThis.py " <<  ChosenCarID << " " << epsilon_Act << " " << epsilon_Val << " " << pick_Value << " " << (followPack->getPktTimestamp()-followPack->getTimeStarted()) << "\n";
            appendFileRewards.close();
        }else{
            appendFileRewards << "./RewardThis.py " <<  ChosenCarID << " " << epsilon_Act << " " << epsilon_Val << " " << pick_Value << " " << (followPack->getPktTimestamp()-followPack->getTimeStarted()) << "\n";
            appendFileRewards.close();
        }

        sleep_until(system_clock::now() + seconds(2));
        //*/
        ss2 << ChosenCarID << " " << epsilon_Act << " " << epsilon_Val << " " << pick_Value << " " << (followPack->getPktTimestamp()-followPack->getTimeStarted());
        //FILE *process=popen(ss2.str().c_str(), "r");
        EV << "TowControl::recordFollowLog - command:" << ss2.str() << endl;
        sendTailPacket(ss2.str());
    }
}

void TowControl::recordLeadLog(double timeStamp,double towVelocity){
    std::stringstream ss;

    ss << round(timeStamp*1000)/1000 << "\t" << round(towVelocity*1000)/1000;
    std::string strLog=ss.str();ss.str(std::string());

    char filename[] = "./Lead_Log";
    std::fstream appendFileToWorkWith;
    appendFileToWorkWith.open(filename, std::fstream::in | std::fstream::out | std::fstream::app);
    // If file does not exist, Create new file
    if(!appendFileToWorkWith){
        appendFileToWorkWith.open(filename,  std::fstream::in | std::fstream::out | std::fstream::trunc);
        appendFileToWorkWith << strLog << "\n";
        appendFileToWorkWith.close();
    }else{
        appendFileToWorkWith << strLog << "\n";
        appendFileToWorkWith.close();
    }
}
void TowControl::sendTailPacket(std::string strRec){
    cModule* followMe = findModuleByPath(par("FollowAppName").stringValue());
    inet::L3Address TailCar;
    if (followMe==nullptr) return;

    TailCar = L3AddressResolver().resolve(par("FollowAppName").stringValue());

    std::vector<std::vector<double>> carTowTmp;

    for(std::map<double,std::vector<double>>::iterator itq=carTowQ.begin(); itq!=carTowQ.end();itq++){
        carTowTmp.push_back(itq->second);
    }
    std::string strAdditional="\"EndSim\":\""+std::to_string(end_Sims)+"\"";

    if(strlen(strRec.c_str())>0){
        strAdditional=strAdditional+",\"ARGS\":\""+strRec+"\"";
    }


    std::string strPoints="[";
    if(carTowTmp.size()>0){
        std::sort(carTowTmp.begin(), carTowTmp.end(), SortCol);
        for(unsigned int i = 0; i < carTowTmp.size(); i++){
            strPoints=strPoints+"{\"timestamp\": \""+std::to_string(carTowTmp[i][0])+"\",\"x_ord\": \""+std::to_string(carTowTmp[i][1])+"\",";
            strPoints=strPoints+"\"y_ord\":\""+std::to_string(carTowTmp[i][2])+"\",\"z_ord\":\""+std::to_string(carTowTmp[i][3])+"\","+strAdditional+"},";
        }
    }else{
        strPoints=strPoints+"{"+strAdditional+"},";
    }
    strPoints=strPoints.substr(0,strPoints.length()-1);
    strPoints=strPoints+"]";


    std::vector<std::vector<double>> carTowQIT;
    for(unsigned int i = 0; i < carTowTmp.size(); i++){
        std::map<double,std::vector<double>>::iterator it=carTowQ.find(carTowTmp[i][0]);
        if (it != carTowQ.end()){
            carTowQ.erase (it);
            EV << "Found point" << endl;
        }
    }
    //*/
    carTowTmp.clear();
    EV << "JSON Points :"<< strPoints << endl;


    Packet* packet = new inet::Packet("WayPacket");
    auto TowPointer = makeShared<WayPacket>();
    TowPointer->setPktTimestamp(simTime());
    TowPointer->setJsonString(strPoints.c_str());
    TowPointer->setChunkLength(B(1024));
    //TowPointer->setChunkLength(B(strPoints.size()));
    packet->insertAtBack(TowPointer);
    EV << "TowControl::sendTailPacket - way packet sent \n";

    socket.connect(TailCar, par("destPort").intValue());
    socket.sendTo(packet, TailCar, par("destPort").intValue());
    EV << "TowControl::sendTailPacket - Tail packet sent to " << TailCar << " @ " <<  par("destPort").intValue() << endl;

}
void TowControl::sendCtrlPacket(){
    cModule* destModule = findModuleByPath(par("destAddress").stringValue());
    if(destModule == nullptr) return;
    if (destAddress_.isUnspecified())
        destAddress_ = L3AddressResolver().resolve(par("destAddress"));

    Packet* packet = new inet::Packet("ChosenPacket");
    auto TowCtrl = makeShared<ChosenPacket>();
    TowCtrl->setChosenCarID(ChosenCarID);
    TowCtrl->setPayloadTimestamp(simTime());
    TowCtrl->setChunkLength(B(pktSize_));
    packet->insertAtBack(TowCtrl);
    EV << "TowControl::sendCtrlPacket - Tow Control sent \n";

    socket.sendTo(packet, destAddress_, destPort_);

    //scheduleAt(simTime() + sampling_time, selfSender_);
}
