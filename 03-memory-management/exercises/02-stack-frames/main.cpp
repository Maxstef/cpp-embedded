#include <iostream>


int payloadSize(int packetLength) {
    const int headerSize = 2; // Size of the packet header in bytes
    return packetLength - headerSize;
}

int processPacket(int packetLength) {
    return payloadSize(packetLength);
}

int main() {
    int packetLength = 12;
    int payload = processPacket(packetLength);
    std::cout << "Packet length: " << packetLength << " bytes" << std::endl;
    std::cout << "Payload size: " << payload << " bytes" << std::endl;

    return 0;
}