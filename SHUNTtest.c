#include "TH1.h"
#include <vector>

#include "WaferTests.h"

void WaferTests::SHUNTtest(){
	vector<TH1F*>* HistVec = new vector<TH1F*>();
	TH1F* hist;

	ifstream ifs1(m_file.c_str());
	string str;
	TString diePos = "";

	int itr = 0;
	int sweepitr = 0;

	bool insideSHUNT = false;

	while(getline(ifs1, str)){

		//store the die position
		if(str.find("Site 1:W") != string::npos){
			diePos = str;
			diePos = diePos(8,8);
		}

		if(!insideSHUNT && str.find("Started Testsuite SHUNT_CTRL_SWEEP") != string::npos){
			insideSHUNT = true;

			sweepitr++;
			stringstream itrss;
			itrss<<sweepitr;
			TString itrstr = itrss.str();
			if(diePos != "") itrstr = diePos;
			hist = new TH1F(itrstr+"_shunt", "Die_"+itrstr+"shunt", 7, -0.5, 6.5);
			itr=0;

		}
		if(insideSHUNT && str.find("Ended Testsuite SHUNT_CTRL_SWEEP") != string::npos){
			HistVec->push_back(hist);
			diePos = "";
			insideSHUNT = false;
		}

		if(!insideSHUNT) continue;

		if(str.find("SHUNT_CTRL ") != string::npos){
			if (itr > 7) continue;

			float val = GetVal(str);
			hist->SetBinContent(hist->FindBin(itr), val);

			itr++;
		}
	}
	TFile fnew("HistsSHUNT_"+(TString)m_file+".root", "RECREATE");
	
	for (int i=0; i < HistVec->size(); i++){
		HistVec->at(i)->Write();
	}
}