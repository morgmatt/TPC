#include <TChain.h>
#include <TFile.h>
#include <TTree.h>
#include <TSystemDirectory.h>
#include <TSystemFile.h>
#include <TList.h>
#include <TString.h>
#include <iostream>
#include <vector>
#include <filesystem>

using namespace std;
vector<string> files = {
    "/root_data/analyzed/R2025_04_02-18_55_07-000.root",
    "../root_data/analyzed/R2025_04_02-18_55_07-001.root",
    "../root_data/analyzed/R2025_04_02-18_55_07-002.root",
    "../root_data/analyzed/R2025_04_02-18_55_07-003.root",
    "../root_data/analyzed/R2025_04_02-18_55_07-004.root",
};

void MergeMultipleTrees(const vector<string>& inputFiles = files, const char* treeName = "analyzed", const char* outputFile = "R2025_04_02-18_55_07-all.root") {
    TChain chain(treeName);

    // Add the files to the chain
    for (const auto& fname : inputFiles) {
        int added = chain.Add(fname.c_str());
        if (added == 0) {
            std::cerr << "Error: can't add file " << fname << std::endl;
        }
    }

    // Create output
    TFile* outFile = TFile::Open(outputFile, "RECREATE");
    if (!outFile || outFile->IsZombie()) {
        std::cerr << "Error: can't generate output." << std::endl;
        return;
    }

    // Clones and writes the total tree
    TTree* mergedTree = chain.CloneTree(-1);  // all the entries
    mergedTree->Write(treeName);
    outFile->Close();

    std::cout << "Merge successful. TTree saved in " << outputFile << std::endl;
}
