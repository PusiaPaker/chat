#pragma once

class enum MessageType {
    Command,
    Message,
    Info
};

struct PacketContent {
    MessageType type;
    const char* content;
    const char* owner;
}

PacketConent parseBufer(const char*);
const char*  toBuffer(PacketContent);
