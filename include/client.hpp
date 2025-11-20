#pragma once

#include <string>
#include <arpa/inet.h>
#include <unistd.h>
#include <thread>

class Client {
public:
    Client(const char* name, int PORT = 8080, const char* serverAddr = "127.0.0.1");
    ~Client();

    bool running() const;
    void setRunning(bool);
    int getSocket() const;
    const char* getName() const;

private:
    void createSocket();
    void addressCheck();
    void connect() const;
    void startThreads();

    struct sockaddr_in _address;
    int _PORT;
    int _sock;
    const char* _serverAddr;
    const char* _name;

    bool _running = true;

    std::thread _send;
    std::thread _recv;
};

void recieveLoop(Client *);
void sendLoop(Client *);
