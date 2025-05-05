#include "DataReader.hh"
#include "TPCAnalysis.hh"

int AnalyzeFile(const string& filename, const string& treename = "events")
{
    DataReader reader(filename, treename);
    if (!reader.isValid()) {
        cerr << FAIL << "Error reading file [" << filename << "] (press a key...)" << ENDC << endl;
        cin.get();
        return -1;
    }

    TPCAnalysis analyzer(filename);
    int theEvent = 0;
    while (reader.nextEvent()) {
        auto& wf = reader.getWaveforms();
        analyzer.AnalyzeEvent(theEvent, wf);
        ++theEvent;
    }

    analyzer.WriteOutput();
    return 0;
}
