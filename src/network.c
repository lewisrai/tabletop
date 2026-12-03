#define ENET_IMPLEMENTATION

#include "enet.h"

#include "network.h"

typedef enum NetworkState { NS_ENABLED, NS_INIT, NS_ERROR } NetworkState;

typedef struct Network {
    NetworkState state;
} Network;

static Network network = {NS_INIT};

void init_network() {
    if (enet_initialize() == 0) {
        network.state = NS_ENABLED;
    } else {
        network.state = NS_ERROR;
    }
}

void close_network() { enet_deinitialize(); }
