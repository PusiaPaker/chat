#include <server.hpp>
#include <sstream>
#include <iostream>
#include <sys/socket.h>
#include <unistd.h>

bool Server::running() { return _running; }
void Server::setRunning(bool running) { _running = running; }
const std::vector<Client>& Server::getClients() const { return _clients; }
std::vector<Client>&       Server::getClients()       { return _clients; }

Server::Server(int PORT) {
    _PORT = PORT;
    
    createSocket();
    setSocketOpt();

    _address.sin_family = AF_INET;
    _address.sin_addr.s_addr = INADDR_ANY;
    _address.sin_port = htons(_PORT);
    
    bind();
    listen();

    std::cout << "Server listening on PORT:" << _PORT << std::endl;

    startThread();
}

Server::~Server() {
    for (auto& c : _clients) {
        if (c.recv.joinable()) c.recv.join();
        close(c.sock);
    }
    if (_sendThread.joinable()) _sendThread.join();

    close(_serverFD);
}

void Server::createSocket() {
    _serverFD = ::socket(AF_INET, SOCK_STREAM, 0);
    if(_serverFD == 0) {
        perror("scoket failed");
        exit(EXIT_FAILURE);
    }
}

void Server::setSocketOpt() {
    int opt = 1;
    if (setsockopt(_serverFD, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("setsockopt(SO_REUSEADDR) failed");
        exit(EXIT_FAILURE);
    }
}

void Server::bind() {
    if(::bind(_serverFD, (struct sockaddr*)&_address, sizeof(_address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
}

void Server::listen() {
    if(::listen(_serverFD, 5) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }
}

void Server::accept() {
    struct sockaddr_in addr;
    socklen_t addrlen = sizeof(addr);
    int sock = ::accept(_serverFD, (sockaddr*)&addr, &addrlen);

    if(sock < 0) {
        perror("accept failed");
        return;
    }

    Client c = {sock, std::thread(recvLoop, this, sock)};
    _clients.emplace_back(std::move(c));

    std::cout << "\033[2K\r" << "Client Connected" << std::endl;
    std::cout << "> " << std::flush;
    
    _clients.back().recv.detach();
}

void Server::closeSocket(int sock) {
    close(sock);
    for(auto it = _clients.begin(); it != _clients.end(); ++it){
        if((*it).sock == sock) {
            _clients.erase(it);
            break;
        }
    }
}

void Server::startThread() {
    _sendThread = std::thread(sendLoop, this);
}

void Server::sendAll(std::string msg) {
    for(auto& client : _clients) {
        ::send(client.sock, msg.c_str(), msg.size(), 0);
    }
}

void Server::send(int sock, std::string msg) {
    ::send(sock, msg.c_str(), msg.size(), 0);
}

void sendLoop(Server *s) {
    std::string msg;
    std::cout << "> " << std::flush;

    while(s->running() && std::getline(std::cin, msg)) {
        std::stringstream ss;
        ss << "[Server] " << msg;
        msg = ss.str();

        s->sendAll(msg);
        std::cout << "\033[1A\033[2K\r" << msg << std::endl;
        std::cout << "> " << std::flush;
    }
    s->setRunning(false);
}

void recvLoop(Server *s, int sock) {
    char buffer[1024] = {0};
    while(s->running()) {
        int n = read(sock, buffer, 1024);
        if(n <= 0) {
            s->closeSocket(sock);
            return;
        } 
        buffer[n] = '\0';

        std::string msg(buffer);
        s->sendAll(msg); 
        std::cout << "\033[2K\r" << buffer << std::endl;
        std::cout << "> " << std::flush;
    }
     s->setRunning(false);
}
