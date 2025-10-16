//
//  LDOtestAnalyzed.c
//  
//
//  Created by Ezekiel Staats on 2018-03-05.
//
#include "TH1.h"

#include "WaferTests.h"

//  This function takes the .root file created in the
//  LDOtest() and runs some analysis on the histograms.
//  The analyzed histograms are written to a new .root file called
//  "ANALYZED_HistsLDO_<<file name>>.root"
void WaferTests::LDOAnalysis(){
    
    TFile *f = new TFile((TString)"HistsLDO_"+m_file+".root");
    
    //  set up some nice drawing options for plotting the histograms
    gStyle->SetMarkerStyle(8);
    gStyle->SetMarkerSize(0.8);
    gStyle->SetMarkerColor(2);
    gStyle->SetOptFit(0001); //Display fit parameters on plots
    gStyle->SetStatW(0.2);   //Set the width for the stat box
    gStyle->SetStatH(0.1);   //Set the height for the stat box
    gROOT->ForceStyle();
    
    //  Things to initialize before looping over the file
    TH1F *hista;
    TH1F *histd;
    TH1F *hist;
    TCanvas *c1 = new TCanvas();
    TList *keys=f->GetListOfKeys();
    TF1 *fit;    //Funtion to which the histograms are fitted
    
    //  A new .root file to which the analyzed histograms will be written
    TFile* newFile = new TFile((TString)"ANALYZED_LDO_"+m_file+".root","RECREATE");
    
    //Make hists of the settings
    TH1F* h_ldoaSetting = new TH1F("h_ldoaSetting","LDOA setting for 1.2",18,-1.5,16.5);
    TH1F* h_ldodSetting = new TH1F("h_ldodSetting","LDOD setting for 1.2",18,-1.5,16.5);

    
    // Get all the histograms from the file and write to newFile
    for (int i=0; i < keys->GetSize(); i++) {
        hist = (TH1F*)f->Get(keys->At(i)->GetName());
        hist->SetName((TString)keys->At(i)->GetName());
        hist->SetMaximum(1500);
        hist->SetMinimum(1000);
        hist->SetOption("P");
        hist->SetTitle("Die:"+(TString)keys->At(i)->GetName()+";LDO Setting;Voltage (mV)");
        c1->SetName((TString)keys->At(i)->GetName());
        c1->SetTitle((TString)keys->At(i)->GetName());
        fit = new TF1("","[Slope(mV/step)]*TMath::Range(0.0,16.0,x-[TurnPoint])+[y-inter(mV)]",-0.5,16.5);
        fit->SetParameter(0,-30.0);
        fit->SetParLimits(0,-35.0,-25.0);
        fit->SetParLimits(1,0.0,16.0);
        hist->Fit(fit,"R,Q");
        float setting = LDOMarkBinNear(1200,hist,fit);
	//cout<<hist->GetName()<<" has setting "<<setting<<endl;
	if(((TString)hist->GetName()).Contains("W")){
	  if(((TString)hist->GetName()).Contains("ldoa")) h_ldoaSetting->Fill(setting);
	  if(((TString)hist->GetName()).Contains("ldod")) h_ldodSetting->Fill(setting);
	}
        newFile->cd();
        c1->Write();
    }

    newFile->cd();
    h_ldoaSetting->Write();
    h_ldodSetting->Write();
    
    f->Close();
    newFile->Close();
    c1->Close();

    return;
}

//  finds the bin in histogram, "h", closest to "value",
//  puts a TMarker, "m1", at that point, and labels the
//  coordinates of that point with TText, "t1"
// jk add return value
float WaferTests::LDOMarkBinNear(double value, TH1F* h, TF1* f){
    
    // initialize the marker and label
    TMarker *m1 = new TMarker();
    m1->SetMarkerStyle(8);
    m1->SetMarkerSize(1.0);
    m1->SetMarkerColor(4);
    
    TText *t1 = new TText();

    for (int i=1; i<=17; i++){
        //find the bin closest to value
        if (abs(value - h->GetBinContent(i)) < abs(f->GetParameter(0))){
            if (abs(value - h->GetBinContent(i)) < abs(value - h->GetBinContent(i+1))){
                m1->SetX((double)i-1);
                m1->SetY(h->GetBinContent(i));
                t1->SetText(((double)i-1)+0.05,h->GetBinContent(i)+0.01,"("+(TString)to_string(i-1)+","+(TString)to_string((int)h->GetBinContent(i))+")");
            }
            else{
                m1->SetX((double)i);
                m1->SetY(h->GetBinContent(i+1));
                t1->SetText(((double)i)+0.05,h->GetBinContent(i+1)+0.01,"("+(TString)to_string(i)+","+(TString)to_string((int)h->GetBinContent(i+1))+")");
            }
            t1->SetTextSize(0.03);
            t1->SetTextFont(40);
            m1->Draw();
            t1->Draw();
            //break;
	    return m1->GetX();
        }
    }
    return -1.;
}

