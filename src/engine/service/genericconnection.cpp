// GenericAPI::GenericConnection: one connection of a client to its server, and the packets that come in on it.
#include "genericapi_core.h"

extern "C" int printf(const char* format, ...);

namespace GenericAPI {

GenericConnection::GenericConnection(const char* aHost, short aPort, GenericAPICore* aCore, unsigned int aConnectTimeout, unsigned int a5, unsigned int a6,
                                     unsigned int a7, unsigned int a8, unsigned int a9, unsigned int a10)
    : connected(false), core(aCore), connection(0), host(aHost), nextHost(aHost), port(aPort), nextPort(aPort), lastTrack(123455), state(Disconnected),
      connectTimeout(aConnectTimeout)
{
    TcpManager::TcpParams params;
    params.f48 = a7 * 1024;
    params.f4C = a8 * 1024;
    params.f44 = 1;
    params.port = 0;
    params.f58 = a10 * 1024;
    params.f5C = a9 * 1000;
    params.f60 = a5 * 1000;
    manager = new TcpManager(params);
}

GenericConnection::~GenericConnection()
{
    if (connection) {
        connection->handler = 0;
        connection->Disconnect(true);
        connection->Release();
    }
    manager->Release();
}

void GenericConnection::OnRoutePacket(TcpConnection*, const unsigned char* data, int size)
{
    short type;
    unsigned int track;
    Base::ByteStream stream(data, size);
    Base::ByteStream::ReadIterator it(stream.begin());
    Base::get(it, type);
    Base::get(it, track);
    if (track != 0 && track == lastTrack) {
        printf("!!! ERROR !!! Got a duplicate track ID %u\n", track);
        return;
    }
    lastTrack = track;
    if (track == 0) {
        core->responseCallback(type, it);
    } else {
        GenericAPICore::Responses::iterator found = core->responses.find(track);
        if (found != core->responses.end()) {
            it = stream.begin();
            GenericResponse* response = (*found).second;
            response->unpack(it);
            core->responseCallback(response);
            core->sent--;
            core->responses.erase(found);
            delete response;
        }
    }
}

void GenericConnection::process()
{
    switch (state) {
    case Disconnected:
        host = nextHost;
        port = nextPort;
        connection = manager->EstablishConnection(host.c_str(), port, 0);
        if (connection) {
            connection->SetHandler(this);
            state = Connecting;
            timeout = time(0) + connectTimeout;
        }
        break;
    case Connecting:
        if (connection->GetStatus() == TcpConnection::StateConnected) {
            state = Connected;
            core->OnConnect(host.c_str(), port);
            connected = true;
        } else if (time(0) > timeout) {
            connection->Disconnect(true);
            connection = 0;
            state = Disconnected;
            connected = false;
        }
        break;
    case Connected:
        break;
    default:
        state = Disconnected;
        connected = false;
        if (connection) {
            connection->Disconnect(true);
            connection = 0;
        }
        break;
    }
    manager->GiveTime(5, 5, 5);
}

}
