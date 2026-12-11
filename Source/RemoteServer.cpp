#include "RemoteServer.h"
#include "PluginProcessor.h"
#include "Presets.h"
#include "BinaryData.h"

namespace
{
juce::String queryValue (const juce::String& query, const juce::String& key)
{
    for (const auto& kv : juce::StringArray::fromTokens (query, "&", ""))
        if (kv.upToFirstOccurrenceOf ("=", false, false) == key)
            return juce::URL::removeEscapeChars (kv.fromFirstOccurrenceOf ("=", false, false));
    return {};
}

juce::String quoted (const juce::String& s) { return juce::JSON::toString (juce::var (s), true); }
}

RemoteServer::RemoteServer (NoirProcessor& p) : juce::Thread ("Noir remote"), proc (p) {}

bool RemoteServer::start()
{
    if (running) return true;
    for (int tryPort = 8765; tryPort < 8776; ++tryPort)
    {
        if (listener.createListener (tryPort, "0.0.0.0"))
        {
            port = tryPort;
            running = true;
            startThread();
            return true;
        }
    }
    return false;
}

void RemoteServer::stop()
{
    if (! running) return;
    signalThreadShouldExit();
    listener.close();
    stopThread (2000);
    running = false;
    port = 0;
}

void RemoteServer::run()
{
    while (! threadShouldExit() && listener.isConnected())
    {
        std::unique_ptr<juce::StreamingSocket> c (listener.waitForNextConnection());
        if (c != nullptr)
            handle (*c);
        else if (! threadShouldExit())
            wait (20);
    }
}

juce::StringArray RemoteServer::localAddresses()
{
    juce::StringArray out;
    juce::Array<juce::IPAddress> all;
    juce::IPAddress::findAllAddresses (all);
    for (const auto& a : all)
    {
        const auto s = a.toString();
        if (s.startsWith ("127.") || s.startsWith ("169.254.") || s.contains (":")) continue;
        out.add (s);
    }
    return out;
}

void RemoteServer::reply (juce::StreamingSocket& s, int status, const char* type, const void* body, int size)
{
    const char* text = status == 200 ? "OK" : (status == 401 ? "Unauthorized" : (status == 404 ? "Not Found" : "Bad Request"));
    const auto head = juce::String ("HTTP/1.1 ") + juce::String (status) + " " + text + "\r\nContent-Type: " + type
                    + "\r\nContent-Length: " + juce::String (size)
                    + "\r\nCache-Control: no-store\r\nConnection: close\r\n\r\n";
    auto sendAll = [&s] (const char* d, int n)
    {
        int done = 0;
        const auto t0 = juce::Time::getMillisecondCounter();
        while (done < n && juce::Time::getMillisecondCounter() - t0 < 2000)
        {
            if (s.waitUntilReady (false, 200) < 0) return;
            const int w = s.write (d + done, n - done);
            if (w < 0) return;
            done += w;
        }
    };
    sendAll (head.toRawUTF8(), (int) std::strlen (head.toRawUTF8()));
    sendAll ((const char*) body, size);
}

void RemoteServer::handle (juce::StreamingSocket& c)
{
    char buf[4096];
    int n = 0;
    const auto t0 = juce::Time::getMillisecondCounter();
    while (n < 4095 && juce::Time::getMillisecondCounter() - t0 < 1000)
    {
        const int rdy = c.waitUntilReady (true, 200);
        if (rdy < 0) break;
        if (rdy == 0) continue;
        const int r = c.read (buf + n, 4095 - n, false);
        if (r <= 0) break;
        n += r;
        buf[n] = 0;
        if (std::strstr (buf, "\r\n\r\n") != nullptr) break;
    }
    if (n <= 0) return;
    buf[n] = 0;

    const juce::String req = juce::String::fromUTF8 (buf);
    const auto first = req.upToFirstOccurrenceOf ("\r\n", false, false).trim();
    const auto parts = juce::StringArray::fromTokens (first, " ", "");
    if (parts.size() < 2 || (parts[0] != "GET" && parts[0] != "POST")) { replyText (c, 400, "text/plain", "bad request"); return; }

    hits.fetch_add (1);
    const auto target = parts[1];
    const auto path = target.upToFirstOccurrenceOf ("?", false, false);
    const auto query = target.fromFirstOccurrenceOf ("?", false, false);

    if (path == "/ping") { replyText (c, 200, "text/plain", "noir remote ok"); return; }

    if (path == "/" || path == "/index.html")
    {
        reply (c, 200, "text/html; charset=utf-8", BinaryData::index_html, BinaryData::index_htmlSize);
        return;
    }

    if (path != "/state" && path != "/act") { replyText (c, 404, "text/plain", "not found"); return; }

    if (queryValue (query, "p") != proc.remotePin)
    {
        juce::Thread::sleep (400);                        // slows down PIN guessing
        replyText (c, 401, "application/json", "{\"err\":\"pin\"}");
        return;
    }

    if (path == "/state") { replyText (c, 200, "application/json", stateJson()); return; }

    const int k = queryValue (query, "k").getIntValue();
    const int a = queryValue (query, "a").getIntValue();
    const int b = queryValue (query, "b").getIntValue();
    const bool ok = proc.queueRemote ({ k, a, b });
    replyText (c, ok ? 200 : 400, "application/json", ok ? "{\"ok\":1}" : "{\"ok\":0}");
}

juce::String RemoteServer::stateJson() const
{
    juce::String j;
    j << "{\"pi\":" << proc.currentPreset.load()
      << ",\"pw\":" << (proc.paramRaw (Power) > 0.5f ? 1 : 0)
      << ",\"pwid\":" << (int) Power
      << ",\"mid\":" << (int) Macro1
      << ",\"lsel\":" << proc.selectedLoopTrack()
      << ",\"lm\":" << (int) proc.loopMute.load();

    j << ",\"pre\":[";
    const auto& presets = factoryPresets();
    for (size_t i = 0; i < presets.size(); ++i) j << (i ? "," : "") << quoted (presets[i].name);
    j << "],\"sl\":[";
    for (int i = 0; i < NumSlots; ++i) j << (i ? "," : "") << quoted (kSlotShort[i]);
    j << "],\"sid\":[";
    for (int i = 0; i < NumSlots; ++i) j << (i ? "," : "") << (int) kSlotOn[i];
    j << "],\"on\":[";
    for (int i = 0; i < NumSlots; ++i) j << (i ? "," : "") << (proc.paramRaw (kSlotOn[i]) > 0.5f ? 1 : 0);
    j << "],\"ls\":[";
    for (int t = 0; t < noir::Looper::NumTracks; ++t) j << (t ? "," : "") << proc.loopState[t].load();
    j << "],\"mac\":[";
    for (int m = 0; m < 8; ++m)
    {
        auto* p = proc.param ((Id) (Macro1 + m));
        j << (m ? "," : "") << juce::String (p != nullptr ? p->getValue() : 0.0f, 3);
    }
    j << "]}";
    return j;
}
