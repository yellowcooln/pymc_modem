#pragma once
#include "Arduino.h"
#include "IPAddress.h"
#include <map>
#include <vector>

// The only fake boundary is the unavailable Arduino network driver. Listener
// queues, reads and writes are observable; the real server/parser own sessions.
struct RadioSocketStub {
    bool open = true;
    IPAddress local{192,168,1,20}, remote{192,168,1,2};
    std::deque<uint8_t> input;
    std::vector<uint8_t> output;
    size_t reads = 0;
};
struct WiFiClient {
    std::shared_ptr<RadioSocketStub> socket;
    explicit operator bool() const { return socket && socket->open; }
    bool connected() { return bool(*this); }
    void stop() { if (socket) socket->open = false; }
    IPAddress remoteIP() { return socket ? socket->remote : IPAddress(); }
    IPAddress localIP() { return socket ? socket->local : IPAddress(); }
    void setNoDelay(bool) {}
    int available() { return socket ? int(socket->input.size()) : 0; }
    int read() {
        if (!socket || socket->input.empty()) return -1;
        const int byte = socket->input.front();
        socket->input.pop_front(); ++socket->reads; return byte;
    }
    size_t write(const uint8_t* data, size_t length) {
        if (!connected()) return 0;
        socket->output.insert(socket->output.end(), data, data + length);
        return length;
    }
};
struct RadioListenerStub {
    bool listening = false;
    size_t begins = 0, ends = 0, accepts = 0;
    std::deque<WiFiClient> pending;
};
inline std::map<uint16_t, RadioListenerStub> radioListeners;
struct WiFiServer {
    uint16_t port;
    explicit WiFiServer(uint16_t value) : port(value) {}
    void begin() { auto& l = radioListeners[port]; l.listening = true; ++l.begins; }
    void end() { auto& l = radioListeners[port]; l.listening = false; ++l.ends; }
    void setNoDelay(bool) {}
    WiFiClient available() {
        auto& l = radioListeners[port];
        if (!l.listening || l.pending.empty()) return {};
        auto result = l.pending.front(); l.pending.pop_front(); ++l.accepts;
        return result;
    }
};
inline std::shared_ptr<RadioSocketStub> connectRadio(uint16_t port,
        IPAddress remote = IPAddress(192,168,1,2),
        IPAddress local = IPAddress(192,168,1,20)) {
    auto socket = std::make_shared<RadioSocketStub>();
    socket->remote = remote; socket->local = local;
    radioListeners[port].pending.push_back(WiFiClient{socket});
    return socket;
}

struct FirmwareWiFiStub {
 IPAddress localIP(){return IPAddress(192,168,1,20);} IPAddress softAPIP(){return IPAddress(192,168,4,1);}
 void setHostname(const char*){} void macAddress(uint8_t p[6]){memset(p,1,6);}
}; inline FirmwareWiFiStub WiFi;
