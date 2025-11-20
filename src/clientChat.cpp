#include <client.hpp>
#include <iostream>

int main(int argc, char* argv[]) {
    if(argc < 2) {
        Client c("Client");
    } else {
        Client c(argv[1]);
    }


    return 0;
}
