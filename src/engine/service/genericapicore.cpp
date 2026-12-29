// GenericAPI::GenericAPICore: the requests of a client, what is still to be sent and what waits for its response.
#include "genericapi_core.h"

namespace GenericAPI {

GenericAPICore::GenericAPICore(const char* host, short port, unsigned int aTimeout, unsigned int a4, unsigned int a5, unsigned int a6, unsigned int a7,
                               unsigned int a8, unsigned int a9, unsigned int a10)
    : nextTrack(0), f48(0), waiting(0), sent(0), timeout(aTimeout), suspended(0), current(0)
{
    connections.push_back(new GenericConnection(host, port, this, a4, a5, a6, a7, a8, a9, a10));
}

GenericAPICore::GenericAPICore(const char** hosts, const short* ports, unsigned int count, unsigned int aTimeout, unsigned int a4, unsigned int a5,
                               unsigned int a6, unsigned int a7, unsigned int a8, unsigned int a9, unsigned int a10)
    : nextTrack(0), f48(0), waiting(0), sent(0), timeout(aTimeout), suspended(0), current(0)
{
    for (unsigned int i = 0; i < count; i++)
        connections.push_back(new GenericConnection(hosts[i], ports[i], this, a4, a5, a6, a7, a8, a9, a10));
}

GenericAPICore::~GenericAPICore()
{
    for (Connections::iterator it = connections.begin(); it != connections.end(); ++it)
        delete *it;
    connections.clear();
    for (Responses::iterator it = responses.begin(); it != responses.end(); ++it)
        delete (*it).second;
    while (waiting > 0) {
        delete requests.front().second;
        delete requests.front().first;
        requests.pop();
        waiting--;
    }
}

int GenericAPICore::submitRequest(GenericRequest* request, GenericResponse* response)
{
    waiting++;
    if (nextTrack == 0)
        nextTrack = 1;
    request->track = nextTrack;
    response->track = nextTrack;
    long until = time(0) + timeout;
    request->timeout = until;
    response->timeout = until;
    requests.push(Exchange(request, response));
    return nextTrack++;
}

void GenericAPICore::process()
{
    if (!suspended) {
        while (waiting > 0) {
            GenericRequest* request = requests.front().first;
            const long& until = request->timeout;
            if (time(0) < until)
                break;
            GenericResponse* response = requests.front().second;
            waiting--;
            requests.pop();
            responseCallback(response);
            delete response;
            delete request;
        }
        while (sent > 0) {
            long now = time(0);
            Responses::iterator it = responses.begin();
            GenericResponse* response = (*it).second;
            bool late = now >= response->timeout;
            if (!late)
                break;
            sent--;
            responses.erase(it);
            responseCallback(response);
            delete response;
        }
        while (waiting > 0) {
            GenericConnection* connection = getNextActiveConnection();
            if (connection) {
            Base::ByteStream stream;
            Exchange exchange = requests.front();
            exchange.first->pack(stream);
            connection->Send(stream);
            responses.insert(pair<unsigned int, GenericResponse*>(exchange.second->track, exchange.second));
            waiting--;
            sent++;
            requests.pop();
            delete exchange.first;
            } else
                break;
        }
    }
    for (Connections::iterator it = connections.begin(); it != connections.end(); ++it)
        (*it)->process();
}

}
