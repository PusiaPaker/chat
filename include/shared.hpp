#pragma once

class enum MessageType {
    Command,
    Message,
    Info
};

struct Payload {
    MessageType type;
    const char* content;
    const char* owner;
};

Payload parsePayload(const char*);
const char*  encodePayload(Payload);
