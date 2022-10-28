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


import inet.common.INETDefs;
import inet.common.packet.chunk.Chunk;

namespace inet;

class TowPacket extends FieldsChunk {
    unsigned int CarlaID;    
    simtime_t pktTimestamp;
    double X_ord;
    double Y_ord;
    double Z_ord;
    double velocity;
}
