#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

void readColumnCSV(const char* infile, vector<float>& y, const char* par){

	//Open csv file
	std::ifstream ifile(infile);
	if(!ifile){
		std::cerr << "Can't open this file " << infile << "!" << std::endl;
		exit(-1);
	}
	
	
	std::string first_line;
	std::getline(ifile, first_line);
	std::replace(first_line.begin(), first_line.end(), ';', ' ');
	std::replace(first_line.begin(), first_line.end(), ',', ' ');
	std::stringstream fss(first_line);
	std::string word;
	int par_pos=0;
	while(fss >> word){
		if(word==par) break;
		++par_pos;
	}
	
	
	std::string line;
	
	while(ifile){
		std::getline(ifile, line);
		
		if(line.size()>1){
			std::replace(line.begin(), line.end(), ',', ' ');
			std::stringstream ss(line);
			
			
			float value;
			int count=0;
			while(ss >> value){
				if(count==par_pos){
					y.push_back(value);
				}
				++count;
			}
		} else break;

	}
	ifile.close();
}


int DrawGraph(const char* filename="v_drift_data.csv", bool file = 1, bool fit = 0){
	
	//Canvas definition
	gStyle->SetOptFit(1);

    float cv_rateo = 560./380.;
	int y_g= 600;
	int x_g=cv_rateo*y_g;
	TCanvas* calib_canv = new TCanvas("calib_canv","Calibration", x_g, y_g);
	
	
	std::string x_title = "TPC Voltage (kV)";
	std::string y_title = "Drift velocity (cm/#mus)";

	
	//Define the data points: manually if file=0, from file "calib.csv" if file=1
	vector<float> x {66.82, 1216.5, 1392.4};				//Known gamma energies (keV)
	vector<float> y {59.6, 1173.3,  1332.5};				//Measured centroids (ADC ch)
	vector<float> sy,sx;
	if(file){
		x.clear();
		y.clear();
		sy.clear();
		sx.clear();
		readColumnCSV(filename, y, "v_drift");
		readColumnCSV(filename, x, "VHV");
		readColumnCSV(filename, sy, "err_vd");
		//readColumnCSV(filename,sx,"err0");
	}

	// TGraph and fit
	TGraphErrors* g = new TGraphErrors(x.size(), &x[0], &y[0], nullptr, &sy[0]); //, nullptr, &sy[0]);
	TF1* f1 = new TF1("f1", "[0]*x+[1]", 0, 3000);
	f1->SetParName(0, "#alpha");
	f1->SetParName(1, "#beta");
	f1->SetLineColor(kBlue+2);
    if(fit){
	    TFitResultPtr r1 = g->Fit("f1", "S");

	    const Double_t* params1 = r1->GetParams();
        const Double_t* errors1 = r1->GetErrors();
	    double chi1 = r1->Chi2();
	    unsigned int ndf1 = r1->Ndf();
	    std::cout << "Fit results are the following\n";
	    std::cout << "Chi squared / Ndf = " << chi1 << "  /  " << ndf1 << "\n";
	    std::cout << "Slope #alpha  = " << params1[0] << "  +-  " << errors1[0] << "\n";
	    std::cout << "Constant #beta  = " << params1[1] << "  +-  " << errors1[1] << "\n";
    }

	//These are necessary for the graphics
		g->SetLineColor(kBlue+2);						
   		g->SetLineWidth(1);			
   		g->SetMarkerStyle(kFullCircle);	
   		g->SetMarkerSize(1);			
   		g->SetMarkerColor(kBlue+2);	

		g->SetTitle("");
        g->GetYaxis()->SetLabelFont(43);
		g->GetYaxis()->SetLabelSize(20);
        g->GetYaxis()->SetTitleFont(43);
        g->GetYaxis()->SetTitleSize(20);
		g->GetYaxis()->CenterTitle();
		g->GetYaxis()->SetNdivisions(505);
		g->GetYaxis()->SetTitle(y_title.c_str());
		g->GetXaxis()->SetLabelFont(43);
		g->GetXaxis()->SetLabelSize(20);
        g->GetXaxis()->SetTitleFont(43);
        g->GetXaxis()->SetTitleSize(20);
		g->GetXaxis()->CenterTitle();
		g->GetXaxis()->SetNdivisions(505);
		g->GetXaxis()->SetTitle(x_title.c_str());
		//g->GetYaxis()->SetRangeUser(-5,70);
	
    //Drawing the graph
	g->Draw("AP");

    TLegend* legenda = new TLegend(0.15,0.9,0.45,0.70);
	legenda->SetFillColor(0);
	legenda->SetTextFont(43); 
	legenda->SetTextSize(20);
	legenda->SetBorderSize(0); 
    legenda->AddEntry(g, "points", "P");
	//legenda->AddEntry(f1, "Linear fit","L");
    legenda->Draw();

	

	calib_canv->Modified();
	//calib_canv->SaveAs("Calibration.pdf");

	return 0;
}
