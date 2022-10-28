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

package simu5g.apps.wtow;

import inet.applications.contract.IApp;
//
// TODO auto-generated module
//
simple LeadApp like IApp
{
    parameters:
        int localPort = default(-1);
        int destPort = default(3000);
        int destFollowerPort = default(3004);
        string destAddress;
        int PacketSize = default(1024);    
        //int carID = default(-1);      
        double sampling_time @unit("s") = default(0.1s);
        double startTime @unit("s") = default(0.1s);
        int tos = default(-1); // if not -1, set the Type Of Service (IPv4) / Traffic Class (IPv6) field of sent packets to this value
        @display("i=block/source");
    gates:
        input socketIn;
        output socketOut;
	
}
