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

#ifndef _TOWCONTROL_H_
#define _TOWCONTROL_H_

#include <string.h>
#include <omnetpp.h>
#include <queue>

#include "inet/transportlayer/contract/udp/UdpSocket.h"
#include "inet/networklayer/common/L3AddressResolver.h"
#include "apps/wtow/TowPacket_m.h"
#include "apps/wtow/carPacket_m.h"
#include "apps/wtow/ChosenPacket_m.h"
#include "apps/wtow/WayPacket_m.h"
#include "apps/wtow/FollowPacket_m.h"

class TowControl : public omnetpp::cSimpleModule
{
    inet::UdpSocket socket;

    inet::UdpSocket FollowAppsocket;

    omnetpp::cMessage* selfSource_;
    omnetpp::cMessage *selfSender_;

    omnetpp::cMessage *initTraffic_;

    omnetpp::simtime_t sampling_time;
    int localPort_;
    int destPort_;
    inet::L3Address destAddress_;

    void initTraffic();

    void sendCtrlPacket();
    void sentFromCar(omnetpp::cMessage *msg);
    static std::vector<std::vector<double>> carPackQ;

    static std::map<double,std::vector<double>> carTowQ;
    static std::map<std::string,inet::UdpSocket> CarSocks;

    static std::map<int,bool> writtenCar;
    static bool blnCarChosen;
    static int ChosenCarID;
    static int epsilon_Act;
    static double epsilon_Val;
    static int pick_Value;
    static unsigned int end_Sims;
    int pktSize_;

    void chooseLeader(std::vector<std::vector<double>> &speedStats);
    void writeLog(std::string strLog);
    void recordFollowLog(omnetpp::cMessage *msg);
    void recordLeadLog(double timeStamp,double towVelocity);
    void FromTowCar(omnetpp::cMessage *msg);
    void sendTailPacket(std::string strRec);
  public:
    ~TowControl();
    TowControl();

  protected:

    virtual int numInitStages() const  override { return inet::NUM_INIT_STAGES; }
    void initialize(int stage) override;
    void handleMessage(omnetpp::cMessage *msg) override;

};

#endif

