#pragma once

#include <netinet/in.h>
#include <thread>
#include <vector>

struct Client {
    int sock;
    std::thread recv;
    
    Client(int s, std::thread&& t) : sock(s), recv(std::move(t)) {}

    Client(const Client&) = delete;
    Client& operator=(const Client&) = delete;
    Client(Client&&) = default;
    Client& operator=(Client&&) = default;
};

class Server {
    public:
        Server(int PORT = 8080);
        ~Server();

        bool running(); 
        void setRunning(bool);
        const std::vector<Client>& getClients() const;
        std::vector<Client>& getClients();

        void accept();
        void closeSocket(int sock);
        void sendAll(std::string);
        void send(int, std::string);

    private:
        void createSocket();
        void setSocketOpt();
        void bind();
        void listen();
        void startThread();

        bool _running = true;
        std::vector<Client> _clients;
        int _serverFD;
        int _PORT;
        struct sockaddr_in _address;
        std::thread _sendThread;
};

void sendLoop(Server *);
void recvLoop(Server *, int);
