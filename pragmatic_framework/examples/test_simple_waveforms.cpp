#include "../TPCFramework.hh"
#include <iostream>
#include <vector>

/// @brief Test SEMPLICE della WaveformsTable
/// Solo salvataggio e caricamento waveform, niente analisi!
int main() {
    std::cout << "=== Test WaveformsTable SEMPLICE ===" << std::endl;
    
    // Crea tabella
    WaveformsTable wfTable;
    
    // Simula alcune waveform di test dal formato legacy
    std::vector<double> waveform1(510, 0.0);  // Waveform con picco
    std::vector<double> waveform2(510, 0.0);  // Waveform vuota
    
    // Waveform 1: picco a t=100
    for (int i = 95; i < 105; ++i) {
        waveform1[i] = 100.0 * std::exp(-0.5 * (i-100) * (i-100) / 4.0);
    }
    
    // Waveform 2: solo rumore sotto soglia (non verrà salvata)
    for (int i = 0; i < 510; ++i) {
        waveform2[i] = (rand() % 8) - 4; // Rumore -4 to +4 (sotto soglia 5.0)
    }
    
    // Aggiungi le waveform alla tabella
    std::cout << "Aggiungendo waveform dal formato legacy..." << std::endl;
    wfTable.addWaveformFromLegacy(1, 100, waveform1);  // Evento 1, Pad 100
    wfTable.addWaveformFromLegacy(1, 200, waveform2);  // Evento 1, Pad 200 (sarà vuota)
    
    // Aggiungi anche una waveform già compressa
    std::vector<short> samples = {50, 100, 80, 30};
    std::vector<int> timeIndices = {98, 99, 100, 101};
    wfTable.addWaveform(2, 150, samples, timeIndices);  // Evento 2, Pad 150
    
    // Stampa informazioni
    std::cout << std::endl;
    wfTable.printInfo();
    
    // Dettagli waveform
    std::cout << std::endl << "=== Dettagli Waveform ===" << std::endl;
    for (size_t i = 0; i < wfTable.size(); ++i) {
        wfTable.printWaveform(i);
        std::cout << std::endl;
    }
    
    // Test ricerca per evento
    std::cout << "=== Test Ricerca ===" << std::endl;
    auto wfInEvent1 = wfTable.findWaveformsInEvent(1);
    std::cout << "Waveform nell'evento 1: ";
    for (auto idx : wfInEvent1) {
        std::cout << idx << " ";
    }
    std::cout << std::endl;
    
    // Test decompressione
    std::cout << std::endl << "=== Test Decompressione ===" << std::endl;
    if (wfTable.size() > 0) {
        auto fullWf = wfTable.getFullWaveform(0);
        std::cout << "Waveform 0 ricostruita: " << fullWf.size() << " sample totali" << std::endl;
        
        // Conta sample non-zero
        int nonZeroSamples = 0;
        for (double val : fullWf) {
            if (std::abs(val) > 0.1) nonZeroSamples++;
        }
        std::cout << "Sample non-zero nella ricostruzione: " << nonZeroSamples << std::endl;
        
        // Mostra il picco
        std::cout << "Valori intorno al picco (t=95-105): ";
        for (int i = 95; i <= 105; ++i) {
            if (i < static_cast<int>(fullWf.size()) && std::abs(fullWf[i]) > 0.1) {
                std::cout << "t" << i << "=" << static_cast<int>(fullWf[i]) << " ";
            }
        }
        std::cout << std::endl;
    }
    
    std::cout << std::endl << "Test SEMPLICE completato!" << std::endl;
    std::cout << "Ora puoi aggiungere task di analisi separati che operano su questa tabella." << std::endl;
    
    return 0;
}
