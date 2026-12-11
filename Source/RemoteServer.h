#pragma once

#include <juce_core/juce_core.h>
#include <atomic>

class NoirProcessor;

// Tiny HTTP server that lets a phone (or any browser on the same network) act as a footswitch / MIDI-style controller.
// It serves the controller page (remote/index.html) and a small JSON API:
//   GET /state?p=PIN                -> current preset, pedal on/off states, looper track states, macros
//   GET /act?k=KIND&a=A&b=B&p=PIN   -> one command (see NoirProcessor::applyRemote)
// Nothing is reachable until the user switches "Phone remote" on, and every call needs the 4-digit PIN.
class RemoteServer : private juce::Thread
{
public:
    explicit RemoteServer (NoirProcessor&);
    ~RemoteServer() override { stop(); }

    bool start();
    void stop();
    bool isRunning() const { return running; }
    int getPort() const { return port; }
    int getHits() const { return hits.load(); }          // requests received so far (to see whether the phone reaches us)
    static juce::StringArray localAddresses();

private:
    void run() override;
    void handle (juce::StreamingSocket&);
    void reply (juce::StreamingSocket&, int status, const char* type, const void* body, int size);
    void replyText (juce::StreamingSocket& s, int status, const char* type, const juce::String& t)
    {
        const auto u = t.toRawUTF8();
        reply (s, status, type, u, (int) std::strlen (u));
    }
    juce::String stateJson() const;

    NoirProcessor& proc;
    juce::StreamingSocket listener;
    int port = 0;
    bool running = false;
    std::atomic<int> hits { 0 };
};
