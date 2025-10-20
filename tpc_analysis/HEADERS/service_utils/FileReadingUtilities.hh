#ifndef FILEREADINGUTILS_HH
#define FILEREADINGUTILS_HH

#include <ROOT/RDataFrame.hxx>
#include <TFile.h>
#include <TChain.h>
#include <TKey.h>
#include <TString.h>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace FileReadingUtils {
  std::unique_ptr<TFile> openFile(const char* fileName) {
    std::unique_ptr<TFile> file(TFile::Open(fileName));
    if (!file || file->IsZombie()) {
      throw std::runtime_error(Form("Failed to open file: %s", fileName));
    }
    return file;
  }

  namespace Histograms {
    TH1D* getTH1D(const char* fileName, const char* histName) {
      auto file = FileReadingUtils::openFile(fileName);
      TH1D* hist = dynamic_cast<TH1D*>(file->Get(histName));
      if (!hist) {
        throw std::runtime_error(Form("Failed to retrieve histogram: %s", histName));
      }
      hist->SetDirectory(0);
      
      return hist;
    }

    TH2D* getTH2D(const char* fileName, const char* histName) {
      auto file = FileReadingUtils::openFile(fileName);
      TH2D* hist = dynamic_cast<TH2D*>(file->Get(histName));
      if (!hist) {
        throw std::runtime_error(Form("Failed to retrieve histogram: %s", histName));
      }
      hist->SetDirectory(0);
      return hist;
    }

  } // namespace Histograms

  namespace DataFrames {
    
    TTree* getTree(const char* fileName, const char* treeName) {
      auto file = FileReadingUtils::openFile(fileName);
      TTree* tree = dynamic_cast<TTree*>(file->Get(treeName));
      if (!tree) {
        throw std::runtime_error(Form("Failed to retrieve tree: %s", treeName));
      }
      return tree;
    }

    ROOT::RDataFrame createDF(const char* inputFileName, const char* treeName) {

      auto file = FileReadingUtils::openFile(inputFileName);

      auto keys = file->GetListOfKeys();
      TChain* chain = new TChain(treeName);

      for (int i = 0; i < keys->GetEntries(); ++i) {
        TKey* key = (TKey*)keys->At(i);
        TString keyname = key->GetName();
        if (keyname.Contains("DF_")) {
          TString treePath = TString::Format("%s/%s/%s", inputFileName, keyname.Data(), treeName);
          chain->Add(treePath);
        }
      }

      if (chain->GetEntries() == 0) {
        delete chain;
        throw std::runtime_error(Form("No entries found in the chain for file: %s, tree name: %s", inputFileName, treeName));
      }

      return ROOT::RDataFrame(*chain);
    }
  } // namespace DataFrames

  namespace CSV {
    int getColumnPosition(const char* fileName, const char* columnName) {
      std::ifstream ifile(fileName);
      if (!ifile) {
        throw std::runtime_error(Form("Failed to open file: %s", fileName));
      }

      std::string first_line;
      if (!std::getline(ifile, first_line)) {
        throw std::runtime_error(Form("CSV file %s is empty", fileName));
      }
      std::replace(first_line.begin(), first_line.end(), ';', ',');

      std::stringstream fss(first_line);
      std::string cell;
      int column_position = -1;
      int current_position = 0;

      while (std::getline(fss, cell, ',')) {
        cell.erase(std::remove_if(cell.begin(), cell.end(), ::isspace), cell.end());
        if (cell == columnName) {
          column_position = current_position;
          break;
        }
        ++current_position;
      }

      if (column_position == -1) {
        throw std::runtime_error(Form("Column not found: %s, in file: %s", columnName, fileName));
      }

      return column_position;
    }

    void readCSVColumn(const char* fileName, const char* columnName, std::vector<double>& columnData) {

      std::ifstream ifile(fileName);
      if (!ifile) {
		    throw std::runtime_error(Form("Failed to open file: %s", fileName));
	    }

	    int column_position = FileReadingUtils::CSV::getColumnPosition(fileName, columnName);

	    std::string header;
      std::getline(ifile, header); // skip header

      std::string line;
	    while(std::getline(ifile, line)){
        if (line.empty()) continue;

			  std::replace(line.begin(), line.end(), ';', ',');
        std::replace(line.begin(), line.end(), ',', ' ');

			  std::stringstream ss(line);

			  float value;
			  int count = 0;
			  while(ss >> value){
				  if(count == column_position){
					  columnData.push_back(value);
            break;
				  }
				  ++count;
			  }
		  }
	    
      if (columnData.empty()) {
        throw std::runtime_error(Form("No data found for column: %s, in file: %s", columnName, fileName));
      }
    }

    double readCSVCell(const char* fileName, const char* columnName, int row) {
      std::ifstream ifile(fileName);
      if (!ifile) {
        throw std::runtime_error(Form("Failed to open file: %s", fileName));
      }

      int column_position = FileReadingUtils::CSV::getColumnPosition(fileName, columnName);
      std::string header;
      std::getline(ifile, header); // skip header

      std::string line;
      int current_row = 1;
      while (std::getline(ifile, line)) {
        if (current_row == row) {
          std::replace(line.begin(), line.end(), ';', ',');
          std::stringstream ss(line);
          std::string cell;
          int current_col = 0;

          while (std::getline(ss, cell, ',')) {
            if (current_col == column_position) {
              return std::stod(cell);
            }
            ++current_col;
          }
        }
        ++current_row;
      }

      throw std::runtime_error(Form("Cell not found at row: %d, col: %s, file: %s", row, columnName, fileName));
    }

    int searchRow(const char* fileName, const char* columnName, double value, double tolerance = 1.e-4) {
      std::ifstream ifile(fileName);
      if (!ifile) {
        throw std::runtime_error(Form("Failed to open file: %s", fileName));
      }

      int column_position = FileReadingUtils::CSV::getColumnPosition(fileName, columnName);

      std::string line;
      int current_row = 0;

      while (std::getline(ifile, line)) {
        std::replace(line.begin(), line.end(), ';', ',');
        std::stringstream ss(line);
        std::string cell;
        int current_col = 0;

        while (std::getline(ss, cell, ',')) {
          if (current_col == column_position) {
            try {
              double cellContent = std::stod(cell);
              if (std::abs(cellContent - value) <= tolerance) {
                return current_row;
              }
            } catch (const std::invalid_argument& e) {
              // Skip invalid values
            }
          }
          ++current_col;
        }
        ++current_row;
      }

      throw std::runtime_error(Form("Value not found: %f, in file: %s, at column: %s", value, fileName, columnName));
    }
  } // namespace CSV


} // namespace FileReadingUtils


#endif // FILEREADINGUTILS_HH