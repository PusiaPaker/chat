#include <client.hpp>
#include <iostream>
#include <sstream>

Client::Client(const char* name, int PORT, const char* address) {
    _PORT = PORT;
    _serverAddr = address;
    _name = name;

    createSocket();
    
    _address.sin_family = AF_INET;
    _address.sin_port = htons(_PORT);
    
    addressCheck();
    connect();

    startThreads();
}

Client::~Client() {
    _recv.join();
    _send.join();
    close(_sock);
}

bool Client::running() const { return _running; }
void Client::setRunning(bool running) { _running = running; }
int Client::getSocket() const { return _sock; }
const char* Client::getName() const { return _name; }

void Client::createSocket() {
    _sock = socket(AF_INET, SOCK_STREAM, 0);
    if( _sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }
}

void Client::addressCheck() {
    if(inet_pton(AF_INET, _serverAddr, &_address.sin_addr) <= 0) {
        perror("invalid address");
        exit(EXIT_FAILURE);
    }
}

void Client::connect() const {
    if(::connect(_sock, (struct sockaddr*)&_address, sizeof(_address)) < 0) {
        perror("Connection Failed");
        exit(EXIT_FAILURE);
    }
    std::cout << "Connection Established at " << _serverAddr << ":" << _PORT << std::endl;
}

void Client::startThreads() {
    _recv = std::thread(recieveLoop, this);
    _send = std::thread(sendLoop, this);
}

void recieveLoop(Client *c) {
    char buffer[1024] = {0};
    while(c->running()) {
        int n = read(c->getSocket(), buffer, 1024);
        if(n <= 0) break;
        buffer[n] = '\0';

        std::string msg(buffer);

        std::cout << "\033[2K\r" << msg << std::endl;
        std::cout << "> " << std::flush; 
    }
    c->setRunning(false);
}

void sendLoop(Client *c) {
    std::string msg;
    std::cout << "> " << std::flush;

    while(c->running() && std::getline(std::cin, msg)) {
        std::stringstream ss;
        ss << '[' << c->getName() << "] " << msg;
        msg = ss.str();

        send(c->getSocket(), msg.c_str(), msg.size(), 0);
        std::cout << "\033[1A\033[2K\r";
    }
    c->setRunning(false);
}
