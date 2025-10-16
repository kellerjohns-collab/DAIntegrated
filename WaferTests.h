#ifndef WaferTests_h
#define WaferTests_h

#include <cstdio>
#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <sstream>
#include "TFile.h"
#include <vector>

using namespace std;

class WaferTests {

 public:
  WaferTests(string file);
  virtual ~WaferTests();

  float GetVal(string str);
  
  //LDO test function & helpers
  void LDOtest();
  void LDOgrade(TH1F* h);
  void LDOAnalysis();
  static float LDOMarkBinNear(double value, TH1F* h, TF1* f);

  //SLVS test function & helpers
  void SLVStest();
  void SLVSgrade(TH1F* h);
  void SLVSAnalysis();
    
    
  //AMUX test function & helpers
  void AMUXtest();
  void AMUXgrade(TH1F* h);
  void AMUXAnalysis();
    

  //SHUNT control test
  void SHUNTtest();
  
 private:

  string m_file;
  
};

WaferTests::~WaferTests(){};

//constructor
WaferTests::WaferTests(string file){
  m_file = file;
}

//return the float from a line with only 1 number
float WaferTests::GetVal(string str){

  size_t s1 = str.find_first_of("-0123456789");
  size_t s2 = str.find_first_not_of("-0123456789.");
  TString tstr = str.substr(s1, s2-s1);
  float val = atof(tstr);
  return val;
  
}


#endif
