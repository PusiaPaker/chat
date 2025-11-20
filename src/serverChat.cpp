#include <server.hpp>

int main(void) {
    Server s;
    while(s.running()) {
        s.accept();
    }

    return 0;
}
