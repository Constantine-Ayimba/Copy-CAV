import inet.common.INETDefs;
import inet.common.packet.chunk.Chunk;

namespace inet;

class carPacket extends FieldsChunk {
    unsigned int carlaID;    
    double pktTimestamp;
    double carVelocity;
    double carRpmRatio;
}
