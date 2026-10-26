#include "webui_shared.h"
#include <cassert>
#include <iostream>
#include <string>
using namespace WebUiShared;

int main() {
    Model m;
    m.board="Test dual radio";
    m.capabilities.writableManagement=true;
    m.config.tcpPort=5055;
    m.config.tcpPortReadOnly=true;
    m.config.tcpToken="secret-test-fixture";
    RadioEndpointModel first;
    first.id=0; first.label="RF1"; first.tcpPort=5055;
    first.ready=true; first.txReady=true;
    first.radio.available=true; first.radio.frequencyHz=910525000;
    first.counters.rxPackets=11;
    RadioEndpointModel second=first;
    second.id=1; second.label="RF2<&\""; second.tcpPort=5056;
    second.ready=false; second.txReady=false;
    second.radio.frequencyHz=915000000;
    second.counters.rxPackets=22;
    m.radios={first,second};
    const auto html=renderRootPage(m);
    const auto stats=renderStatsPage(m);
    for (const auto* text : {&html,&stats}) {
        assert(text->find("Radio endpoints")!=std::string::npos);
        assert(text->find("RF2&lt;&amp;&quot;")!=std::string::npos);
        assert(text->find("5056")!=std::string::npos);
        assert(text->find("Not ready")!=std::string::npos);
    }
    assert(html.find("value='5055' readonly")!=std::string::npos);
    assert(html.find("Ports are assigned by the board")!=std::string::npos);
    SetupModel setup;
    setup.tcpPort=5055; setup.tcpPortReadOnly=true;
    assert(renderSetupPage(setup).find("value='5055' readonly")!=std::string::npos);
    const auto json=renderRadiosJson(m);
    assert(json.find("secret-test-fixture")==std::string::npos);
    const auto aggregate=renderStatsJson(m);
    assert(aggregate.find("\"radios\":[")!=std::string::npos);
    std::cout << json << '\n';
    m.radios.clear(); m.config.tcpPortReadOnly=false;
    assert(renderRootPage(m).find("Radio endpoints")==std::string::npos);
    assert(renderRootPage(m).find("value='5055' readonly")==std::string::npos);
    assert(renderStatsJson(m).find("\"radios\"")==std::string::npos);
}
