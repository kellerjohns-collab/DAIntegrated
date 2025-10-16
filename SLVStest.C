#include "TH1.h"
#include <vector>

#include "WaferTests.h"


void WaferTests::SLVStest(){

  ifstream ifs1(m_file.c_str());  
  string str;
  TString diePos;

  int linecount = 0;

  vector<TH1F*>* v_SLVS0_Lfixed_DATL = new vector<TH1F*>();
  vector<TH1F*>* v_SLVS0_Rfixed_DATL = new vector<TH1F*>();
  vector<TH1F*>* v_SLVS0_Lfixed_DATR = new vector<TH1F*>();
  vector<TH1F*>* v_SLVS0_Rfixed_DATR = new vector<TH1F*>();
  vector<TH1F*>* v_SLVS0_Lfixed_XOFFL = new vector<TH1F*>();
  vector<TH1F*>* v_SLVS0_Rfixed_XOFFL = new vector<TH1F*>();  
  vector<TH1F*>* v_SLVS0_Lfixed_XOFFR = new vector<TH1F*>();
  vector<TH1F*>* v_SLVS0_Rfixed_XOFFR = new vector<TH1F*>();
  vector<TH1F*>* v_SLVS1_Lfixed_DATL = new vector<TH1F*>();
  vector<TH1F*>* v_SLVS1_Rfixed_DATL = new vector<TH1F*>();
  vector<TH1F*>* v_SLVS1_Lfixed_DATR = new vector<TH1F*>();
  vector<TH1F*>* v_SLVS1_Rfixed_DATR = new vector<TH1F*>();
  vector<TH1F*>* v_SLVS1_Lfixed_XOFFL = new vector<TH1F*>();
  vector<TH1F*>* v_SLVS1_Rfixed_XOFFL = new vector<TH1F*>();  
  vector<TH1F*>* v_SLVS1_Lfixed_XOFFR = new vector<TH1F*>();
  vector<TH1F*>* v_SLVS1_Rfixed_XOFFR = new vector<TH1F*>();
  
  bool insideSLVS = false;
  bool skipper = false;

  int testindex = 0;

  vector<float> measurements;
  vector<TString> names;
    
  //loop through file until the part we need
  // while (getline(ifs1,str)){
  //   if(str.find("Level die started") != string::npos ){
  //     break;
  //   }
  //   else linecount++;
  // }
  
  while (getline(ifs1,str)){
    linecount++;
    if(linecount % 50000 == 0) cout<<"On line "<<linecount<<endl;
      
    //store the die position
    if( str.find("Site 1: W") != string::npos){
      diePos = str;
      diePos = diePos(8,8);
    }

    //At start of test
    if( !insideSLVS && str.find("Started Testsuite SLVS_TESTS") != string::npos ){
      insideSLVS = true;
      testindex++;
      names.clear();
      measurements.clear();
    }

    //At end of test
    if( insideSLVS && str.find("Ended Testsuite SLVS_TESTS")   != string::npos ){
      insideSLVS = false;
      
      stringstream itrss;
      itrss<<testindex;
      //TString itrstr = diePos;
      TString itrstr = itrss.str()+"_"+diePos;
      
      //Declare the histograms
      TH1F* h_SLVS0_Lfixed_DATL = new TH1F("h_SLVS0_Lfixed_DATL_"+itrstr, "h_SLVS0_Lfixed_DATL_"+itrstr,8,-0.5,7.5);
      TH1F* h_SLVS0_Rfixed_DATL = new TH1F("h_SLVS0_Rfixed_DATL_"+itrstr, "h_SLVS0_Rfixed_DATL_"+itrstr,8,-0.5,7.5);
      TH1F* h_SLVS0_Lfixed_DATR = new TH1F("h_SLVS0_Lfixed_DATR_"+itrstr, "h_SLVS0_Lfixed_DATR_"+itrstr,8,-0.5,7.5);
      TH1F* h_SLVS0_Rfixed_DATR = new TH1F("h_SLVS0_Rfixed_DATR_"+itrstr, "h_SLVS0_Rfixed_DATR_"+itrstr,8,-0.5,7.5);
      TH1F* h_SLVS0_Lfixed_XOFFL = new TH1F("h_SLVS0_Lfixed_XOFFL_"+itrstr, "h_SLVS0_Lfixed_XOFFL_"+itrstr,8,-0.5,7.5);
      TH1F* h_SLVS0_Rfixed_XOFFL = new TH1F("h_SLVS0_Rfixed_XOFFL_"+itrstr, "h_SLVS0_Rfixed_XOFFL_"+itrstr,8,-0.5,7.5);
      TH1F* h_SLVS0_Lfixed_XOFFR = new TH1F("h_SLVS0_Lfixed_XOFFR_"+itrstr, "h_SLVS0_Lfixed_XOFFR_"+itrstr,8,-0.5,7.5);
      TH1F* h_SLVS0_Rfixed_XOFFR = new TH1F("h_SLVS0_Rfixed_XOFFR_"+itrstr, "h_SLVS0_Rfixed_XOFFR_"+itrstr,8,-0.5,7.5);
      TH1F* h_SLVS1_Lfixed_DATL = new TH1F("h_SLVS1_Lfixed_DATL_"+itrstr, "h_SLVS1_Lfixed_DATL_"+itrstr,8,-0.5,7.5);
      TH1F* h_SLVS1_Rfixed_DATL = new TH1F("h_SLVS1_Rfixed_DATL_"+itrstr, "h_SLVS1_Rfixed_DATL_"+itrstr,8,-0.5,7.5);
      TH1F* h_SLVS1_Lfixed_DATR = new TH1F("h_SLVS1_Lfixed_DATR_"+itrstr, "h_SLVS1_Lfixed_DATR_"+itrstr,8,-0.5,7.5);
      TH1F* h_SLVS1_Rfixed_DATR = new TH1F("h_SLVS1_Rfixed_DATR_"+itrstr, "h_SLVS1_Rfixed_DATR_"+itrstr,8,-0.5,7.5);
      TH1F* h_SLVS1_Lfixed_XOFFL = new TH1F("h_SLVS1_Lfixed_XOFFL_"+itrstr, "h_SLVS1_Lfixed_XOFFL_"+itrstr,8,-0.5,7.5);
      TH1F* h_SLVS1_Rfixed_XOFFL = new TH1F("h_SLVS1_Rfixed_XOFFL_"+itrstr, "h_SLVS1_Rfixed_XOFFL_"+itrstr,8,-0.5,7.5);
      TH1F* h_SLVS1_Lfixed_XOFFR = new TH1F("h_SLVS1_Lfixed_XOFFR_"+itrstr, "h_SLVS1_Lfixed_XOFFR_"+itrstr,8,-0.5,7.5);
      TH1F* h_SLVS1_Rfixed_XOFFR = new TH1F("h_SLVS1_Rfixed_XOFFR_"+itrstr, "h_SLVS1_Rfixed_XOFFR_"+itrstr,8,-0.5,7.5);

      //Find the right measurements for the right hists
      int itr_SLVS0_Lfixed_DATL = 0;
      int itr_SLVS0_Rfixed_DATL = 0;
      int itr_SLVS0_Lfixed_DATR = 0;
      int itr_SLVS0_Rfixed_DATR = 0;
      int itr_SLVS0_Lfixed_XOFFL = 0;
      int itr_SLVS0_Rfixed_XOFFL = 0;
      int itr_SLVS0_Lfixed_XOFFR = 0;
      int itr_SLVS0_Rfixed_XOFFR = 0;
      int itr_SLVS1_Lfixed_DATL = 0;
      int itr_SLVS1_Rfixed_DATL = 0;
      int itr_SLVS1_Lfixed_DATR = 0;
      int itr_SLVS1_Rfixed_DATR = 0;
      int itr_SLVS1_Lfixed_XOFFL = 0;
      int itr_SLVS1_Rfixed_XOFFL = 0;
      int itr_SLVS1_Lfixed_XOFFR = 0;
      int itr_SLVS1_Rfixed_XOFFR = 0;

      for(int i = 0; i < names.size(); i++){
	if(names.at(i).Contains("SLVS0_L0_R1@DATL")) itr_SLVS0_Lfixed_DATL = i-1;
	if(names.at(i).Contains("SLVS0_L1_R0@DATL")) itr_SLVS0_Rfixed_DATL = i-1;
	if(names.at(i).Contains("SLVS0_L0_R1@DATR")) itr_SLVS0_Lfixed_DATR = i-1;
	if(names.at(i).Contains("SLVS0_L1_R0@DATR")) itr_SLVS0_Rfixed_DATR = i-1;
	if(names.at(i).Contains("SLVS0_L0_R1@XOFFL")) itr_SLVS0_Lfixed_XOFFL = i-1;
	if(names.at(i).Contains("SLVS0_L1_R0@XOFFL")) itr_SLVS0_Rfixed_XOFFL = i-1;
	if(names.at(i).Contains("SLVS0_L0_R1@XOFFR")) itr_SLVS0_Lfixed_XOFFR = i-1;
	if(names.at(i).Contains("SLVS0_L1_R0@XOFFR")) itr_SLVS0_Rfixed_XOFFR = i-1;
	if(names.at(i).Contains("SLVS1_L0_R1@DATL")) itr_SLVS1_Lfixed_DATL = i-1;
	if(names.at(i).Contains("SLVS1_L1_R0@DATL")) itr_SLVS1_Rfixed_DATL = i-1;
	if(names.at(i).Contains("SLVS1_L0_R1@DATR")) itr_SLVS1_Lfixed_DATR = i-1;
	if(names.at(i).Contains("SLVS1_L1_R0@DATR")) itr_SLVS1_Rfixed_DATR = i-1;
	if(names.at(i).Contains("SLVS1_L0_R1@XOFFL")) itr_SLVS1_Lfixed_XOFFL = i-1;
	if(names.at(i).Contains("SLVS1_L1_R0@XOFFL")) itr_SLVS1_Rfixed_XOFFL = i-1;
	if(names.at(i).Contains("SLVS1_L0_R1@XOFFR")) itr_SLVS1_Lfixed_XOFFR = i-1;
	if(names.at(i).Contains("SLVS1_L1_R0@XOFFR")) itr_SLVS1_Rfixed_XOFFR = i-1;
      }

      //Fill histograms with appropriate values
      for(int j = 0; j < 8; j++){
        h_SLVS0_Lfixed_DATL->SetBinContent(j+1, measurements.at(itr_SLVS0_Lfixed_DATL + j));
        h_SLVS0_Rfixed_DATL->SetBinContent(j+1, measurements.at(itr_SLVS0_Rfixed_DATL + j));
        h_SLVS0_Lfixed_DATR->SetBinContent(j+1, measurements.at(itr_SLVS0_Lfixed_DATR + j));
        h_SLVS0_Rfixed_DATR->SetBinContent(j+1, measurements.at(itr_SLVS0_Rfixed_DATR + j));
        h_SLVS0_Lfixed_XOFFL->SetBinContent(j+1, measurements.at(itr_SLVS0_Lfixed_XOFFL + j));
        h_SLVS0_Rfixed_XOFFL->SetBinContent(j+1, measurements.at(itr_SLVS0_Rfixed_XOFFL + j));
        h_SLVS0_Lfixed_XOFFR->SetBinContent(j+1, measurements.at(itr_SLVS0_Lfixed_XOFFR + j));
        h_SLVS0_Rfixed_XOFFR->SetBinContent(j+1, measurements.at(itr_SLVS0_Rfixed_XOFFR + j));
        h_SLVS1_Lfixed_DATL->SetBinContent(j+1, measurements.at(itr_SLVS1_Lfixed_DATL + j));
        h_SLVS1_Rfixed_DATL->SetBinContent(j+1, measurements.at(itr_SLVS1_Rfixed_DATL + j));
        h_SLVS1_Lfixed_DATR->SetBinContent(j+1, measurements.at(itr_SLVS1_Lfixed_DATR + j));
        h_SLVS1_Rfixed_DATR->SetBinContent(j+1, measurements.at(itr_SLVS1_Rfixed_DATR + j));
        h_SLVS1_Lfixed_XOFFL->SetBinContent(j+1, measurements.at(itr_SLVS1_Lfixed_XOFFL + j));
        h_SLVS1_Rfixed_XOFFL->SetBinContent(j+1, measurements.at(itr_SLVS1_Rfixed_XOFFL + j));
        h_SLVS1_Lfixed_XOFFR->SetBinContent(j+1, measurements.at(itr_SLVS1_Lfixed_XOFFR + j));
        h_SLVS1_Rfixed_XOFFR->SetBinContent(j+1, measurements.at(itr_SLVS1_Rfixed_XOFFR + j));
      }

      //store hists
      v_SLVS0_Lfixed_DATL->push_back(h_SLVS0_Lfixed_DATL);
      v_SLVS0_Rfixed_DATL->push_back(h_SLVS0_Rfixed_DATL);
      v_SLVS0_Lfixed_DATR->push_back(h_SLVS0_Lfixed_DATR);
      v_SLVS0_Rfixed_DATR->push_back(h_SLVS0_Rfixed_DATR);
      v_SLVS0_Lfixed_XOFFL->push_back(h_SLVS0_Lfixed_XOFFL);
      v_SLVS0_Rfixed_XOFFL->push_back(h_SLVS0_Rfixed_XOFFL);
      v_SLVS0_Lfixed_XOFFR->push_back(h_SLVS0_Lfixed_XOFFR);
      v_SLVS0_Rfixed_XOFFR->push_back(h_SLVS0_Rfixed_XOFFR);
      v_SLVS1_Lfixed_DATL->push_back(h_SLVS1_Lfixed_DATL);
      v_SLVS1_Rfixed_DATL->push_back(h_SLVS1_Rfixed_DATL);
      v_SLVS1_Lfixed_DATR->push_back(h_SLVS1_Lfixed_DATR);
      v_SLVS1_Rfixed_DATR->push_back(h_SLVS1_Rfixed_DATR);
      v_SLVS1_Lfixed_XOFFL->push_back(h_SLVS1_Lfixed_XOFFL);
      v_SLVS1_Rfixed_XOFFL->push_back(h_SLVS1_Rfixed_XOFFL);
      v_SLVS1_Lfixed_XOFFR->push_back(h_SLVS1_Lfixed_XOFFR);
      v_SLVS1_Rfixed_XOFFR->push_back(h_SLVS1_Rfixed_XOFFR);
					    
    }

    if(!insideSLVS) continue;

    //Don't keep these
    if( str.find("Test Name: ") != string::npos && str.find("I_") == string::npos && str.find("_BIAS") == string::npos ) skipper = false;
    if( str.find("Test Name: ") != string::npos && (str.find("I_") != string::npos || str.find("_BIAS") != string::npos) ) skipper = true;
    if(skipper) continue;

    //Record the measurement value and a string that tells us what was measured
    if(str.find("Test Name: ") != string::npos) names.push_back( (TString)str );
    if( str.find("DATL ") != string::npos || str.find("DATR ") != string::npos || str.find("XOFFL ") != string::npos || str.find("XOFFR ") != string::npos){
      float val = 1000*GetVal( str );
      measurements.push_back(val);
    }
    
  } //end loop over file

  //Analyze histograms for pass/fail, and write to file
  TFile fnew("HistsSLVS_"+(TString)m_file+".root","RECREATE");
  
  for(unsigned int h = 0; h < v_SLVS0_Lfixed_DATL->size(); h++){

    SLVSgrade(v_SLVS0_Lfixed_DATL->at(h));
    SLVSgrade(v_SLVS0_Rfixed_DATL->at(h));
    SLVSgrade(v_SLVS0_Lfixed_DATR->at(h));
    SLVSgrade(v_SLVS0_Rfixed_DATR->at(h));
    SLVSgrade(v_SLVS0_Lfixed_XOFFL->at(h));
    SLVSgrade(v_SLVS0_Rfixed_XOFFL->at(h));
    SLVSgrade(v_SLVS0_Lfixed_XOFFR->at(h));
    SLVSgrade(v_SLVS0_Rfixed_XOFFR->at(h));
    SLVSgrade(v_SLVS1_Lfixed_DATL->at(h));
    SLVSgrade(v_SLVS1_Rfixed_DATL->at(h));
    SLVSgrade(v_SLVS1_Lfixed_DATR->at(h));
    SLVSgrade(v_SLVS1_Rfixed_DATR->at(h));
    SLVSgrade(v_SLVS1_Lfixed_XOFFL->at(h));
    SLVSgrade(v_SLVS1_Rfixed_XOFFL->at(h));
    SLVSgrade(v_SLVS1_Lfixed_XOFFR->at(h));
    SLVSgrade(v_SLVS1_Rfixed_XOFFR->at(h));    
    
    v_SLVS0_Lfixed_DATL->at(h)->Write();
    v_SLVS0_Rfixed_DATL->at(h)->Write();
    v_SLVS0_Lfixed_DATR->at(h)->Write();
    v_SLVS0_Rfixed_DATR->at(h)->Write();
    v_SLVS0_Lfixed_XOFFL->at(h)->Write();
    v_SLVS0_Rfixed_XOFFL->at(h)->Write();
    v_SLVS0_Lfixed_XOFFR->at(h)->Write();
    v_SLVS0_Rfixed_XOFFR->at(h)->Write();
    v_SLVS1_Lfixed_DATL->at(h)->Write();
    v_SLVS1_Rfixed_DATL->at(h)->Write();
    v_SLVS1_Lfixed_DATR->at(h)->Write();
    v_SLVS1_Rfixed_DATR->at(h)->Write();
    v_SLVS1_Lfixed_XOFFL->at(h)->Write();
    v_SLVS1_Rfixed_XOFFL->at(h)->Write();
    v_SLVS1_Lfixed_XOFFR->at(h)->Write();
    v_SLVS1_Rfixed_XOFFR->at(h)->Write();

  }
  
}

void WaferTests::SLVSgrade(TH1F* h){

  //To be added

  return;
  
}
