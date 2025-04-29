#include "DataReader.hh"
#include "TPCAnalysis.hh"

int main(int argc, char** argv) 
{
    DataReader reader("file.root", "tree");
    TPCAnalysis analyzer("file.root");

    int theEvent = 0;
    while (reader.nextEvent()) {
        auto& wf = reader.getWaveforms();
        analyzer.AnalyzeEvent(wf);
        ++theEvent;
    }

    analyzer.WriteOutput();
    return 0;
}