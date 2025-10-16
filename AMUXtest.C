#include "TH1.h"
#include <vector>

#include "WaferTests.h"


void WaferTests::AMUXtest(){

  vector<TH1F*>* TRDAC_HistVec = new vector<TH1F*>();
  vector<TH1F*>* VRef_HistVec = new vector<TH1F*>();
  vector<TH1F*>* IRef_HistVec = new vector<TH1F*>();
  vector<TH1F*>* R8B_HistVec = new vector<TH1F*>();
  vector<TH1F*>* Ipre_HistVec = new vector<TH1F*>();
  vector<TH1F*>* Ifeed_HistVec = new vector<TH1F*>();
  vector<TH1F*>* VCS_HistVec = new vector<TH1F*>();
  vector<TH1F*>* VCD_HistVec = new vector<TH1F*>();
  vector<TH1F*>* VCSP_HistVec = new vector<TH1F*>();
  vector<TH1F*>* VBASE_HistVec = new vector<TH1F*>();
  vector<TH1F*>* VB_HistVec = new vector<TH1F*>();
  vector<TH1F*>* CALLINE_HistVec = new vector<TH1F*>();
  vector<TH1F*>* THDAC_HistVec = new vector<TH1F*>();
  vector<TH1F*>* COMP_BIAS_HistVec = new vector<TH1F*>();
    

  TH1F* h_TRDAC;
  TH1F* h_VRef;
  TH1F* h_IRef;
  TH1F* h_R8B;
  TH1F* h_Ipre;
  TH1F* h_Ifeed;
  TH1F* h_VCS;
  TH1F* h_VCD;
  TH1F* h_VCSP;
  TH1F* h_VBASE;
  TH1F* h_VB;
  TH1F* h_CALLINE;
  TH1F* h_THDAC;
  TH1F* h_COMP_BIAS;  
  
  ifstream ifs1(m_file.c_str());  
  string str;
  TString diePos = "";

  int linecount = 0;

  bool insideAMUX = false;
  bool insideCOMP_BIAS = false;
  
  bool inside_TRDAC = false;
  bool inside_VRef = false;
  bool inside_IRef = false;
  bool inside_R8B = false;
  bool inside_Ipre = false;
  bool inside_Ifeed = false;
  bool inside_VCS = false;
  bool inside_VCD = false;
  bool inside_VCSP = false;
  bool inside_VBASE = false;
  bool inside_VB = false;
  bool inside_CALLINE = false;
  bool inside_THDAC = false;

  int bigitr = 0;
  int littleitr = 0;
  
  //loop through file until the part we need
  // while (getline(ifs1,str)){
  //   if(str.find("Level die started") != string::npos ){
  //     break;
  //   }
  //   else linecount++;
  // }
  
  //loop through the file
  while (getline(ifs1,str)){
    linecount++;
    if(linecount % 50000 == 0) cout<<"On line "<<linecount<<endl;
    
    //store the die position
    if( str.find("Site 1: W") != string::npos){
      diePos = str;
      diePos = diePos(8,8);
    }
    
    //take only lines in the middle of an AMUX test or comp bias test
    if( !insideAMUX && str.find("Started Testsuite AMUX_TESTS") != string::npos ){
      insideAMUX = true;

      //things to initialize for a sweep
      bigitr++;
      stringstream itrss;
      itrss<<bigitr;
      TString itrstr = itrss.str();
      if(diePos != "") itrstr = diePos;
      h_TRDAC = new TH1F("h_TRDAC_"+itrstr,"h_TRDAC_"+itrstr,32,-0.5,31.5);
      h_VRef  = new TH1F("h_VRef_"+itrstr,"h_VRef_"+itrstr,32,-0.5,31.5);
      h_IRef  = new TH1F("h_IRef_"+itrstr,"h_IRef_"+itrstr,32,-0.5,31.5);
      h_R8B   = new TH1F("h_R8B_"+itrstr,"h_R8B_"+itrstr,32,-0.5,31.5);
      h_Ipre  = new TH1F("h_Ipre_"+itrstr,"h_Ipre_"+itrstr,32,-0.5,31.5);
      h_Ifeed = new TH1F("h_Ifeed_"+itrstr,"h_Ifeed_"+itrstr,32,-0.5,31.5);
      h_VCS   = new TH1F("h_VCS_"+itrstr,"h_VCS_"+itrstr,32,-0.5,31.5);
      h_VCD   = new TH1F("h_VCD_"+itrstr,"h_VCD_"+itrstr,32,-0.5,31.5);
      h_VCSP  = new TH1F("h_VCSP_"+itrstr,"h_VCSP_"+itrstr,32,-0.5,31.5);
      h_VBASE = new TH1F("h_VBASE_"+itrstr,"h_VBASE_"+itrstr,32,-0.5,31.5);
      h_VB    = new TH1F("h_VB_"+itrstr,"h_VB_"+itrstr,32,-0.5,31.5);
      h_CALLINE = new TH1F("h_CALLINE_"+itrstr,"h_CALLINE_"+itrstr,256,-0.5,255.5);
      h_THDAC = new TH1F("h_THDAC_"+itrstr,"h_THDAC_"+itrstr,256,-0.5,255.5);
    }
    if( insideAMUX && str.find("Ended Testsuite AMUX_TESTS")   != string::npos ){

      TRDAC_HistVec->push_back(h_TRDAC);
      VRef_HistVec->push_back(h_VRef);
      IRef_HistVec->push_back(h_IRef);
      R8B_HistVec->push_back(h_R8B);
      Ipre_HistVec->push_back(h_Ipre);
      Ifeed_HistVec->push_back(h_Ifeed);
      VCS_HistVec->push_back(h_VCS);
      VCD_HistVec->push_back(h_VCD);
      VCSP_HistVec->push_back(h_VCSP);
      VBASE_HistVec->push_back(h_VBASE);
      VB_HistVec->push_back(h_VB);
      CALLINE_HistVec->push_back(h_CALLINE);
      THDAC_HistVec->push_back(h_THDAC);

      diePos = "";
      insideAMUX = false;
    }

    if( !insideCOMP_BIAS && str.find("Started Testsuite COMP_BIAS_TESTS") != string::npos ){
      insideCOMP_BIAS = true;
      littleitr = 1;
      stringstream itrss;
      itrss<<bigitr;
      TString itrstr = itrss.str();
      if(diePos != "") itrstr = diePos;
      h_COMP_BIAS = new TH1F("h_COMP_BIAS_"+itrstr,"h_COMP_BIAS_"+itrstr,32,-0.5,31.5);
    }
    if( insideCOMP_BIAS && str.find("Ended Testsuite COMP_BIAS_TESTS")   != string::npos ){
      COMP_BIAS_HistVec->push_back(h_COMP_BIAS);
      insideCOMP_BIAS = false;
    }
    
    
    if(!insideAMUX && !insideCOMP_BIAS) continue;

    if(!inside_TRDAC && str.find("AMUX_TRDAC_0") != string::npos ){
      inside_TRDAC = true;
      littleitr = 1;
    }
    if(inside_TRDAC && str.find("AMUXOUT ") != string::npos){
      float val = 1000*GetVal( str );
      h_TRDAC->SetBinContent( littleitr, val );
      littleitr++;
    }
    if(inside_TRDAC && str.find("Delta") != string::npos) inside_TRDAC = false;

    if(!inside_VRef && str.find("AMUX_VRef_0") != string::npos ){
      inside_VRef = true;
      littleitr = 1;
    }
    if(inside_VRef && str.find("AMUXOUT ") != string::npos){
      float val = 1000*GetVal( str );
      h_VRef->SetBinContent( littleitr, val );
      littleitr++;
    }
    if(inside_VRef && str.find("Delta") != string::npos) inside_VRef = false;

    if(!inside_IRef && str.find("AMUX_IRef_0") != string::npos ){
      inside_IRef = true;
      littleitr = 1;
    }
    if(inside_IRef && str.find("AMUXOUT ") != string::npos){
      float val = 1000*GetVal( str );
      h_IRef->SetBinContent( littleitr, val );
      littleitr++;
    }
    if(inside_IRef && str.find("Delta") != string::npos) inside_IRef = false;

    if(!inside_R8B && str.find("AMUX_R8B_0") != string::npos ){
      inside_R8B = true;
      littleitr = 1;
    }
    if(inside_R8B && str.find("AMUXOUT ") != string::npos){
      float val = 1000*GetVal( str );
      h_R8B->SetBinContent( littleitr, val );
      littleitr++;
    }
    if(inside_R8B && str.find("Delta") != string::npos) inside_R8B = false;

    if(!inside_Ipre && str.find("AMUX_Ipre_0") != string::npos ){
      inside_Ipre = true;
      littleitr = 1;
    }
    if(inside_Ipre && str.find("AMUXOUT ") != string::npos){
      float val = 1000*GetVal( str );
      h_Ipre->SetBinContent( littleitr, val );
      littleitr++;
    }
    if(inside_Ipre && str.find("Delta") != string::npos) inside_Ipre = false;
    
    if(!inside_Ifeed && str.find("AMUX_Ifeed_0") != string::npos ){
      inside_Ifeed = true;
      littleitr = 1;
    }
    if(inside_Ifeed && str.find("AMUXOUT ") != string::npos){
      float val = 1000*GetVal( str );
      h_Ifeed->SetBinContent( littleitr, val );
      littleitr++;
    }
    if(inside_Ifeed && str.find("Delta") != string::npos) inside_Ifeed = false;

    if(!inside_VCS && str.find("AMUX_VCS_0") != string::npos ){
      inside_VCS = true;
      littleitr = 1;
    }
    if(inside_VCS && str.find("AMUXOUT ") != string::npos){
      float val = 1000*GetVal( str );
      h_VCS->SetBinContent( littleitr, val );
      littleitr++;
    }
    if(inside_VCS && str.find("Delta") != string::npos) inside_VCS = false;

    if(!inside_VCD && str.find("AMUX_VCD_0") != string::npos ){
      inside_VCD = true;
      littleitr = 1;
    }
    if(inside_VCD && str.find("AMUXOUT ") != string::npos){
      float val = 1000*GetVal( str );
      h_VCD->SetBinContent( littleitr, val );
      littleitr++;
    }
    if(inside_VCD && str.find("Delta") != string::npos) inside_VCD = false;

    if(!inside_VCSP && str.find("AMUX_VCSP_0") != string::npos ){
      inside_VCSP = true;
      littleitr = 1;
    }
    if(inside_VCSP && str.find("AMUXOUT ") != string::npos){
      float val = 1000*GetVal( str );
      h_VCSP->SetBinContent( littleitr, val );
      littleitr++;
    }
    if(inside_VCSP && str.find("Delta") != string::npos) inside_VCSP = false;

    if(!inside_VBASE && str.find("AMUX_VBASE_0") != string::npos ){
      inside_VBASE = true;
      littleitr = 1;
    }
    if(inside_VBASE && str.find("AMUXOUT ") != string::npos){
      float val = 1000*GetVal( str );
      h_VBASE->SetBinContent( littleitr, val );
      littleitr++;
    }
    if(inside_VBASE && str.find("Delta") != string::npos) inside_VBASE = false;

    if(!inside_VB && str.find("AMUX_VB_0") != string::npos ){
      inside_VB = true;
      littleitr = 1;
    }
    if(inside_VB && str.find("AMUXOUT ") != string::npos){
      float val = 1000*GetVal( str );
      h_VB->SetBinContent( littleitr, val );
      littleitr++;
    }
    if(inside_VB && str.find("Delta") != string::npos) inside_VB = false;

    if(!inside_CALLINE && str.find("AMUX_CALLINE_0") != string::npos ){
      inside_CALLINE = true;
      littleitr = 1;
    }
    if(inside_CALLINE && str.find("AMUXOUT ") != string::npos){
      float val = 1000*GetVal( str );
      h_CALLINE->SetBinContent( littleitr, val );
      littleitr++;
    }
    if(inside_CALLINE && str.find("Delta") != string::npos) inside_CALLINE = false;

    if(!inside_THDAC && str.find("AMUX_THDAC_0") != string::npos ){
      inside_THDAC = true;
      littleitr = 1;
    }
    if(inside_THDAC && str.find("AMUXOUT ") != string::npos){
      float val = 1000*GetVal( str );
      h_THDAC->SetBinContent( littleitr, val );
      littleitr++;
    }
    if(inside_THDAC && str.find("Delta") != string::npos) inside_THDAC = false;


    if(insideCOMP_BIAS && str.find("TESTCOM ") != string::npos && littleitr < 33){
      float val = 1000*GetVal( str );
      h_COMP_BIAS->SetBinContent( littleitr, val );
      littleitr++;
    }

    
    
  } //done looping through file

  
  //Analyze histograms and write to file
  TFile fnew("HistsAMUX_"+(TString)m_file+".root","RECREATE");
  
  for(int i = 0; i < TRDAC_HistVec->size(); i++){

    TRDAC_HistVec->at(i)->Write();
    VRef_HistVec->at(i)->Write();
    IRef_HistVec->at(i)->Write();
    R8B_HistVec->at(i)->Write();
    Ipre_HistVec->at(i)->Write();
    Ifeed_HistVec->at(i)->Write();
    VCS_HistVec->at(i)->Write();
    VCD_HistVec->at(i)->Write();
    VCSP_HistVec->at(i)->Write();
    VBASE_HistVec->at(i)->Write();
    VB_HistVec->at(i)->Write();
    CALLINE_HistVec->at(i)->Write();
    THDAC_HistVec->at(i)->Write();

    if(COMP_BIAS_HistVec->size() > i) COMP_BIAS_HistVec->at(i)->Write();
    
  }

  if( COMP_BIAS_HistVec->size() > TRDAC_HistVec->size()){
    for(int i = TRDAC_HistVec->size(); i < COMP_BIAS_HistVec->size(); i++){
      COMP_BIAS_HistVec->at(i)->Write();
    }
  }
  
}


void WaferTests::AMUXgrade(TH1F* h){

  return;
  
}
