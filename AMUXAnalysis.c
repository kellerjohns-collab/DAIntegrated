//
//  AMUXAnalysis.c
//  
//
//  Created by Ezekiel Staats on 2018-04-13.
//

#include "WaferTests.h"

void WaferTests::AMUXAnalysis(){
  
  TFile *f = new TFile((TString)"HistsAMUX_"+m_file+".root");
  
  //  set up some nice drawing options for plotting the histograms
  gStyle->SetMarkerStyle(8);
  gStyle->SetMarkerSize(0.2);
  gStyle->SetOptFit(0001);
  gStyle->SetOptStat(0001);
  gROOT->ForceStyle();
  
  //Things to initialize before looping over the file
  TH1F *TRDAC;
  TH1F *VRef;
  TH1F *IRef;
  TH1F *R8B;
  TH1F *Ipre;
  TH1F *Ifeed;
  TH1F *VCS;
  TH1F *VCD;
  TH1F *VCSP;
  TH1F *VBASE;
  TH1F *VB;
  TH1F *CALLINE;
  TH1F *THDAC;
  TH1F *COM;
  
  TList *keys = f->GetListOfKeys();
  
  TCanvas *c1 = new TCanvas();
  TCanvas *c2 = new TCanvas();
  TCanvas *c3 = new TCanvas();
  TCanvas *c4 = new TCanvas();
  TCanvas *c5 = new TCanvas();
  TCanvas *c6 = new TCanvas();
  TCanvas *c7 = new TCanvas();
  TCanvas *c8 = new TCanvas();
  TCanvas *c9 = new TCanvas();
  TCanvas *c10 = new TCanvas();
  
  TF1 *fitBlack = new TF1("","[p0]*x^3+[p1]*x^2+[p2]*x+[p3]",0,32);
  TF1 *fitRed = new TF1("","[p0]*x+[p1]",0,32);
  TF1 *fitGreen = new TF1("","[p0]*x+[p1]",0,32);
  TF1 *fitBlue = new TF1("","[p0]*(x^3)+[p1]*(x^2)+[p2]*x+[p3]",0,32);
  TF1 *fitPurple = new TF1("","[p0]*(x^3)+[p1]*(x^2)+[p2]*x+[p3]",0,32);
  
  TString diePos;
  
  // A new .root file to which the analyzed histgrams will be written
  TFile* newFile = new TFile((TString)"ANALYZED_AMUX_"+m_file+".root","RECREATE");
  
  // Get all the histograms from the file and write to newFile after analysis
  for (int i=0; i < keys->GetSize(); i+=14) {
    
    diePos = keys->At(i)->GetName();
    diePos = diePos(8,15);
    
    fitBlack->SetLineColor(1);
    fitRed->SetLineColor(2);
    fitGreen->SetLineColor(3);
    fitBlue->SetLineColor(4);
    fitPurple->SetLineColor(6);
    
    TRDAC = (TH1F*)f->Get(keys->At(i)->GetName());
    VRef = (TH1F*)f->Get(keys->At(i+1)->GetName());
    IRef = (TH1F*)f->Get(keys->At(i+2)->GetName());
    R8B = (TH1F*)f->Get(keys->At(i+3)->GetName());
    Ipre = (TH1F*)f->Get(keys->At(i+4)->GetName());
    Ifeed = (TH1F*)f->Get(keys->At(i+5)->GetName());
    VCS = (TH1F*)f->Get(keys->At(i+6)->GetName());
    VCD = (TH1F*)f->Get(keys->At(i+7)->GetName());
    VCSP = (TH1F*)f->Get(keys->At(i+8)->GetName());
    VBASE = (TH1F*)f->Get(keys->At(i+9)->GetName());
    VB = (TH1F*)f->Get(keys->At(i+10)->GetName());
    CALLINE = (TH1F*)f->Get(keys->At(i+11)->GetName());
    THDAC = (TH1F*)f->Get(keys->At(i+12)->GetName());
    COM = (TH1F*)f->Get(keys->At(i+13)->GetName());
  
    TRDAC->SetMaximum(180);
    VRef->SetMaximum(110);
    IRef->SetMaximum(110);
    R8B->SetMaximum(110);
    Ipre->SetMaximum(110);
    Ifeed->SetMaximum(70);
    VCS->SetMaximum(1100);
    VCD->SetMaximum(1100);
    VCSP->SetMaximum(1100);
    VBASE->SetMaximum(1100);
    VB->SetMaximum(1100);
    CALLINE->SetMaximum(200);
    THDAC->SetMaximum(200);
    COM->SetMaximum(80);
    
    TRDAC->SetMinimum(20);
    VRef->SetMinimum(20);
    IRef->SetMinimum(20);
    R8B->SetMinimum(25);
    Ipre->SetMinimum(0);
    Ifeed->SetMinimum(0);
    VCS->SetMinimum(200);
    VCD->SetMinimum(200);
    VCSP->SetMinimum(200);
    VBASE->SetMinimum(200);
    VB->SetMinimum(200);
    CALLINE->SetMinimum(0);
    THDAC->SetMinimum(0);
    COM->SetMinimum(0);
    
    TRDAC->SetOption("P");
    VRef->SetOption("P");
    IRef->SetOption("P");
    R8B->SetOption("P");
    Ipre->SetOption("P");
    Ifeed->SetOption("P");
    VCS->SetOption("P");
    VCD->SetOption("P");
    VCSP->SetOption("P");
    VBASE->SetOption("P");
    VB->SetOption("P");
    CALLINE->SetOption("P");
    THDAC->SetOption("P");
    COM->SetOption("P");

    TRDAC->SetMarkerSize(1);
    VRef->SetMarkerSize(1);
    IRef->SetMarkerSize(1);
    R8B->SetMarkerSize(1);
    Ipre->SetMarkerSize(1);
    Ifeed->SetMarkerSize(1);
    VCS->SetMarkerSize(1);
    VCD->SetMarkerSize(1);
    VCSP->SetMarkerSize(1);
    VBASE->SetMarkerSize(1);
    VB->SetMarkerSize(1);
    CALLINE->SetMarkerSize(1);
    THDAC->SetMarkerSize(1);
    COM->SetMarkerSize(1);

    TRDAC->SetMarkerColor(2);
    VRef->SetMarkerColor(2);
    IRef->SetMarkerColor(2);
    R8B->SetMarkerColor(2);
    Ipre->SetMarkerColor(2);
    Ifeed->SetMarkerColor(2);
    VCS->SetMarkerColor(1);
    VCD->SetMarkerColor(2);
    VCSP->SetMarkerColor(3);
    VBASE->SetMarkerColor(4);
    VB->SetMarkerColor(5);
    CALLINE->SetMarkerColor(2);
    THDAC->SetMarkerColor(2);
    COM->SetMarkerColor(2);
    
    TRDAC->SetTitle("TRDAC Die:"+diePos+";Variable Setting; Voltage (mV)");
    VRef->SetTitle("VRef Die:"+diePos+";Variable Setting; Voltage (mV)");
    IRef->SetTitle("IRef Die:"+diePos+";Variable Setting; Voltage (mV)");
    R8B->SetTitle("R8B Die:"+diePos+";Variable Setting; Voltage (mV)");
    Ipre->SetTitle("Ipre Die:"+diePos+";Variable Setting; Voltage (mV)");
    Ifeed->SetTitle("Ifeed Die:"+diePos+";Variable Setting; Voltage (mV)");
    VCS->SetTitle("VCS Die:"+diePos+";Variable Setting; Voltage (mV)");
    VCD->SetTitle("VCD Die:"+diePos+";Variable Setting; Voltage (mV)");
    VCSP->SetTitle("VCSP Die:"+diePos+";Variable Setting; Voltage (mV)");
    VBASE->SetTitle("VBASE Die:"+diePos+";Variable Setting; Voltage (mV)");
    VB->SetTitle("VB Die:"+diePos+";Variable Setting; Voltage (mV)");
    CALLINE->SetTitle("CALLINE Die:"+diePos+";Variable Setting; Voltage (mV)");
    THDAC->SetTitle("THDAC Die:"+diePos+";Variable Setting; Voltage (mV)");
    COM->SetTitle("COM Die:"+diePos+";Variable Setting; Voltage (mV)");
    
    c1->SetName("TRDAC Die:"+diePos);
    c2->SetName("VRef Die:"+diePos);
    c3->SetName("IRef Die:"+diePos);
    c4->SetName("R8B Die:"+diePos);
    c5->SetName("Ipre Die:"+diePos);
    c6->SetName("Ifeed Die:"+diePos);
    c7->SetName("VCS Die:"+diePos);
    c8->SetName("CALLINE Die:"+diePos);
    c9->SetName("THDAC Die:"+diePos);
    c10->SetName("COM Die:"+diePos);
    
    c1->cd();
    TRDAC->Fit(fitRed,"Q");
    
    c2->cd();
    VRef->Fit(fitRed,"Q");
    
    c3->cd();
    IRef->Fit(fitRed,"Q");
    
    c4->cd();
    R8B->Fit(fitRed,"Q");
    
    c5->cd();
    Ipre->Fit(fitRed,"Q");
    
    c6->cd();
    Ifeed->Fit(fitRed,"Q");
    
    c7->cd();
    VCS->Fit(fitBlack,"Q");
    VCD->Fit(fitRed,"Q","SAME, P");
    VCSP->Fit(fitGreen,"Q","SAME, P");
    VBASE->Fit(fitBlue,"Q","SAME,P");
    VB->Fit(fitPurple,"Q","SAME,P");
    auto *legend1 = new TLegend(0.75,0.75,0.95,0.95);
    legend1->AddEntry(fitBlack,"VCS","L");
    legend1->AddEntry(fitRed,"VCD","L");
    legend1->AddEntry(fitGreen,"VCSP","L");
    legend1->AddEntry(fitBlue,"VBASE","L");
    legend1->AddEntry(fitPurple,"VB","L");
    legend1->Draw();

    
    
    c8->cd();
    CALLINE->Fit(fitRed,"Q");
    
    c9->cd();
    THDAC->Fit(fitRed,"Q");
    
    c10->cd();
    COM->Fit(fitRed,"Q");
    
    newFile->cd();
    c1->Write();
    c2->Write();
    c3->Write();
    c4->Write();
    c5->Write();
    c6->Write();
    c7->Write();
    c8->Write();
    c9->Write();
    c10->Write();
  }
  
  f->Close();
  newFile->Close();
  c1->Close();
  c2->Close();
  c3->Close();
  c4->Close();
  c5->Close();
  c6->Close();
  c7->Close();
  c8->Close();
  c9->Close();
  c10->Close();
  
  return;
  
}
