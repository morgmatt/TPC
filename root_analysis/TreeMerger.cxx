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
    "analyzed/R2025_04_03-19_29_00-000.root",
    "analyzed/R2025_04_03-19_29_00-001.root",
    "analyzed/R2025_04_03-19_29_00-002.root",
    "analyzed/R2025_04_03-19_29_00-003.root",

};

void MergeMultipleTrees(const vector<string>& inputFiles = files, const char* treeName = "analyzed", const char* outputFile = "R2025_04_03-19_29_00-all.root") {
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
