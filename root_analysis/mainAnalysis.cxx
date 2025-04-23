#include "DataReader.hh"
#include "TPCAnalysis.hh"

int main(int argc, char** argv) {
    DataReader reader("file.root");
    TPCAnalysis analyzer("file.root");

    int theEvent = 0;
    while (reader.nextEvent()) {
        analyzer.AnalyzeEvent(reader.getWaveforms());
        ++theEvent;
    }

    analyzer.WriteOutput();
    return 0;
}