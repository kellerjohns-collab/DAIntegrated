#include "TH1.h"
#include <vector>

#include "WaferTests.h"


void WaferTests::LDOtest(){

  vector<TH1F*>* DigHistVec = new vector<TH1F*>();
  vector<TH1F*>* AnaHistVec = new vector<TH1F*>();

  TH1F* dhist;
  TH1F* ahist;
  
  ifstream ifs1(m_file.c_str());  
  string str;
  TString diePos = "";

  int linecount = 0;

  bool insideLDO = false;

  int digitr = 0;
  int anaitr = 0;
  int sweepitr = 0;
    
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

    //take only lines in the middle of an LDO sweep
    if( !insideLDO && str.find("Started Testsuite LDO_SWEEP") != string::npos ){
      insideLDO = true;

      //things to initialize for a sweep
      sweepitr++;
      stringstream itrss;
      itrss<<sweepitr;
      TString itrstr = itrss.str();
      if(diePos != "") itrstr = diePos;
      dhist = new TH1F(itrstr+"_ldod","Die_"+itrstr+"_digital",17,-0.5,16.5);
      ahist = new TH1F(itrstr+"_ldoa","Die_"+itrstr+"_analogue",17,-0.5,16.5);
      digitr = 0;
      anaitr = 0;
    }
    if(  insideLDO && str.find("Ended Testsuite LDO_SWEEP")   != string::npos ){
      DigHistVec->push_back(dhist);
      AnaHistVec->push_back(ahist);
      diePos = "";
      insideLDO = false;
    }
    
    if(!insideLDO) continue;

    //line with results for digital
    if( str.find("VDDD ") != string::npos){
      if(digitr > 16) continue; //there are 17 in the sweep, then range, tune, and chk things we don't want

      float val = 1000*GetVal( str );
      dhist->SetBinContent( dhist->FindBin(digitr), val );

      digitr++;
    }

    //line with results for analog
    if( str.find("VDDA ") != string::npos){
      if(anaitr > 16) continue;

      float val = 1000*GetVal( str );
      ahist->SetBinContent( ahist->FindBin(anaitr), val );
      anaitr++;
    }
    //Printf("%i",linecount);
  } //done looping through file

  
  //Analyze histograms for pass/fail, and write to file
  TFile fnew("HistsLDO_"+(TString)m_file+".root","RECREATE");
  
  for(unsigned int d = 0; d < DigHistVec->size(); d++){
    cout<<"VDDD "<<d;
    LDOgrade( DigHistVec->at(d) );
    DigHistVec->at(d)->Write();
  }
  for(unsigned int a = 0; a < AnaHistVec->size(); a++){
    cout<<"VDDA "<<a;
    LDOgrade( AnaHistVec->at(a) );
    AnaHistVec->at(a)->Write();
  }

}


void WaferTests::LDOgrade(TH1F* h){

  float maximum = h->GetMaximum();
  float minimum = h->GetMinimum();
  if(maximum > 1200 && minimum < 1200) cout<<" PASSES ";
  else cout<<" FAILS ";
  cout<<" with Max: "<<maximum<<" and Min: "<<minimum<<endl;

  return;
  
}


