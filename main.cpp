#include <iostream>
#include <fstream>
#include <unordered_map>
#include <string>
#include <sstream>

using namespace std;

struct SignalInfo {
    int eventCount = 0;
    int lastTime = -1;
    int glitchCount = 0;
};

int main(int argc, char* argv[]) {

    if (argc < 3) {
        cout << "Usage: ./analyzer <logfile> <glitch_threshold>\n";
        return 1;
    }

    string filename = argv[1];
    int glitchThreshold = stoi(argv[2]);

    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Could not open file.\n";
        return 1;
    }

    unordered_map<string, int> gateUsage;
    unordered_map<string, SignalInfo> signalStats;

    string line;

    // Stream processing: reads one line at a time (good for large files)
    while (getline(file, line)) {

        int time = -1;
        string signal, gate;

        string token;
        stringstream ss(line);

        while (ss >> token) {
            if (token.find("TIME=") == 0)
                time = stoi(token.substr(5));
            else if (token.find("SIGNAL=") == 0)
                signal = token.substr(7);
            else if (token.find("GATE=") == 0)
                gate = token.substr(5);
        }

        if (time == -1 || signal.empty() || gate.empty())
            continue;

        // Gate usage analysis
        gateUsage[gate]++;

        // Signal-wise activity tracking
        SignalInfo &info = signalStats[signal];
        info.eventCount++;

        // Glitch detection
        if (info.lastTime != -1) {
            if ((time - info.lastTime) <= glitchThreshold) {
                info.glitchCount++;
            }
        }

        info.lastTime = time;
    }

    file.close();

    // Reporting
    cout << "\nGate Usage Report:\n";
    for (auto &g : gateUsage) {
        cout << g.first << " : " << g.second;
        if (g.second > 2)
            cout << " (overused)";
        cout << endl;
    }

    cout << "\nSignal Activity Report:\n";
    for (auto &s : signalStats) {
        cout << "Signal " << s.first
             << " | Events: " << s.second.eventCount
             << " | Glitches: " << s.second.glitchCount
             << endl;
    }

    // Find most active signal
    string mostActiveSignal;
    int maxEvents = 0;

    for (auto &s : signalStats) {
        if (s.second.eventCount > maxEvents) {
            maxEvents = s.second.eventCount;
            mostActiveSignal = s.first;
        }
    }

    cout << "\nMost Active Signal: "
         << mostActiveSignal << " (" << maxEvents << " events)\n";

    return 0;
}
