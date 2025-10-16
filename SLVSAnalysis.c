//
//  SLVSAnalysis.c
//  
//
//  Created by Ezekiel Staats on 2018-03-19.
//
#include "TH1.h"

#include "WaferTests.h"

void WaferTests::SLVSAnalysis(){
    
    TFile *f = new TFile((TString)"HistsSLVS_"+m_file+".root");
    
    //  set up some nice drawing options for plotting the histograms
    gStyle->SetMarkerStyle(8);
    gStyle->SetMarkerSize(0.3);
    gStyle->SetOptFit(0000);
    gStyle->SetOptStat(0000);
    gROOT->ForceStyle();
    
    //  Things to initialize before looping over the file
    TH1F *d0_DATL_L;
    TH1F *d0_DATL_R;
    TH1F *d0_DATR_L;
    TH1F *d0_DATR_R;
    TH1F *d0_XOFFL_L;
    TH1F *d0_XOFFL_R;
    TH1F *d0_XOFFR_L;
    TH1F *d0_XOFFR_R;
    TH1F *d1_DATL_L;
    TH1F *d1_DATL_R;
    TH1F *d1_DATR_L;
    TH1F *d1_DATR_R;
    TH1F *d1_XOFFL_L;
    TH1F *d1_XOFFL_R;
    TH1F *d1_XOFFR_L;
    TH1F *d1_XOFFR_R;
    
    TList *keys=f->GetListOfKeys();
    
    TCanvas *c1 = new TCanvas();
    TCanvas *c2 = new TCanvas();
    TCanvas *c3 = new TCanvas();
    TCanvas *c4 = new TCanvas();
    
    TF1 *fitBlack = new TF1("","[p0]*x+[p1]",0,8);
    TF1 *fitRed = new TF1("","[p0]*x+[p1]",0,8);
    TF1 *fitGreen = new TF1("","[p0]*x+[p1]",0,8);
    TF1 *fitBlue = new TF1("","[p0]*x+[p1]",0,8);
  
    TString diePos;
    
    //  A new .root file to which the analyzed histograms will be written
    TFile* newFile = new TFile((TString)"ANALYZED_SLVS_"+m_file+".root","RECREATE");
  
    
    //  Get all the histograms from the file and write to newFile after analysis
    for (int i=0; i < keys->GetSize(); i+=16) {
      
        diePos = keys->At(i)->GetName();
        diePos = diePos(20,28);
        
        fitBlack->SetLineColor(1);
        fitRed->SetLineColor(2);
        fitGreen->SetLineColor(3);
        fitBlue->SetLineColor(4);
        
        d0_DATL_L = (TH1F*)f->Get(keys->At(i)->GetName());
        d0_DATL_R = (TH1F*)f->Get(keys->At(i+1)->GetName());
        d0_DATR_L = (TH1F*)f->Get(keys->At(i+2)->GetName());
        d0_DATR_R = (TH1F*)f->Get(keys->At(i+3)->GetName());
        d0_XOFFL_L = (TH1F*)f->Get(keys->At(i+4)->GetName());
        d0_XOFFL_R = (TH1F*)f->Get(keys->At(i+5)->GetName());
        d0_XOFFR_L = (TH1F*)f->Get(keys->At(i+6)->GetName());
        d0_XOFFR_R = (TH1F*)f->Get(keys->At(i+7)->GetName());
        d1_DATL_L = (TH1F*)f->Get(keys->At(i+8)->GetName());
        d1_DATL_R = (TH1F*)f->Get(keys->At(i+9)->GetName());
        d1_DATR_L = (TH1F*)f->Get(keys->At(i+10)->GetName());
        d1_DATR_R = (TH1F*)f->Get(keys->At(i+11)->GetName());
        d1_XOFFL_L = (TH1F*)f->Get(keys->At(i+12)->GetName());
        d1_XOFFL_R = (TH1F*)f->Get(keys->At(i+13)->GetName());
        d1_XOFFR_L = (TH1F*)f->Get(keys->At(i+14)->GetName());
        d1_XOFFR_R = (TH1F*)f->Get(keys->At(i+15)->GetName());
      

	//Set maxima
	float maxd0L = d0_DATL_L->GetMaximum();
	if(d0_DATR_L->GetMaximum() > maxd0L) maxd0L = d0_DATR_L->GetMaximum();
	if(d0_XOFFL_L->GetMaximum() > maxd0L) maxd0L = d0_XOFFL_L->GetMaximum();
	if(d0_XOFFR_L->GetMaximum() > maxd0L) maxd0L = d0_XOFFR_L->GetMaximum();

	float maxd0R = d0_DATL_R->GetMaximum();
	if(d0_DATR_R->GetMaximum() > maxd0R) maxd0R = d0_DATR_R->GetMaximum();
	if(d0_XOFFL_R->GetMaximum() > maxd0R) maxd0R = d0_XOFFL_R->GetMaximum();
	if(d0_XOFFR_R->GetMaximum() > maxd0R) maxd0R = d0_XOFFR_R->GetMaximum();

	float maxd1L = d0_DATL_L->GetMaximum();
	if(d0_DATR_L->GetMaximum() > maxd1L) maxd1L = d0_DATR_L->GetMaximum();
	if(d0_XOFFL_L->GetMaximum() > maxd1L) maxd1L = d0_XOFFL_L->GetMaximum();
	if(d0_XOFFR_L->GetMaximum() > maxd1L) maxd1L = d0_XOFFR_L->GetMaximum();

	float maxd1R = d0_DATL_R->GetMaximum();
	if(d0_DATR_R->GetMaximum() > maxd1R) maxd1R = d0_DATR_R->GetMaximum();
	if(d0_XOFFL_R->GetMaximum() > maxd1R) maxd1R = d0_XOFFL_R->GetMaximum();
	if(d0_XOFFR_R->GetMaximum() > maxd1R) maxd1R = d0_XOFFR_R->GetMaximum(); 
	
	
        d0_DATL_L->SetMaximum(maxd0L);
        d0_DATL_R->SetMaximum(maxd0R);
        d0_DATR_L->SetMaximum(maxd0L);
        d0_DATR_R->SetMaximum(maxd0R);
        d0_XOFFL_L->SetMaximum(maxd0L);
        d0_XOFFL_R->SetMaximum(maxd0R);
        d0_XOFFR_L->SetMaximum(maxd0L);
        d0_XOFFR_R->SetMaximum(maxd0R);
        d1_DATL_L->SetMaximum(maxd1L);
        d1_DATL_R->SetMaximum(maxd1R);
        d1_DATR_L->SetMaximum(maxd1L);
        d1_DATR_R->SetMaximum(maxd1R);
        d1_XOFFL_L->SetMaximum(maxd1L);
        d1_XOFFL_R->SetMaximum(maxd1R);
        d1_XOFFR_L->SetMaximum(maxd1L);
        d1_XOFFR_R->SetMaximum(maxd1R);
        
        d0_DATL_L->SetMinimum(0);
        d0_DATL_R->SetMinimum(0);
        d0_DATR_L->SetMinimum(0);
        d0_DATR_R->SetMinimum(0);
        d0_XOFFL_L->SetMinimum(0);
        d0_XOFFL_R->SetMinimum(0);
        d0_XOFFR_L->SetMinimum(0);
        d0_XOFFR_R->SetMinimum(0);
        d1_DATL_L->SetMinimum(0);
        d1_DATL_R->SetMinimum(0);
        d1_DATR_L->SetMinimum(0);
        d1_DATR_R->SetMinimum(0);
        d1_XOFFL_L->SetMinimum(0);
        d1_XOFFL_R->SetMinimum(0);
        d1_XOFFR_L->SetMinimum(0);
        d1_XOFFR_R->SetMinimum(0);
        
        d0_DATL_L->SetOption("P");
        d0_DATL_R->SetOption("P");
        d0_DATR_L->SetOption("P");
        d0_DATR_R->SetOption("P");
        d0_XOFFL_L->SetOption("P");
        d0_XOFFL_R->SetOption("P");
        d0_XOFFR_L->SetOption("P");
        d0_XOFFR_R->SetOption("P");
        d1_DATL_L->SetOption("P");
        d1_DATL_R->SetOption("P");
        d1_DATR_L->SetOption("P");
        d1_DATR_R->SetOption("P");
        d1_XOFFL_L->SetOption("P");
        d1_XOFFL_R->SetOption("P");
        d1_XOFFR_L->SetOption("P");
        d1_XOFFR_R->SetOption("P");

        d0_DATL_L->SetMarkerSize(0.9);
        d0_DATL_R->SetMarkerSize(0.9);
        d0_DATR_L->SetMarkerSize(0.9);
        d0_DATR_R->SetMarkerSize(0.9);
        d0_XOFFL_L->SetMarkerSize(0.9);
        d0_XOFFL_R->SetMarkerSize(0.9);
        d0_XOFFR_L->SetMarkerSize(0.9);
        d0_XOFFR_R->SetMarkerSize(0.9);
        d1_DATL_L->SetMarkerSize(0.9);
        d1_DATL_R->SetMarkerSize(0.9);
        d1_DATR_L->SetMarkerSize(0.9);
        d1_DATR_R->SetMarkerSize(0.9);
        d1_XOFFL_L->SetMarkerSize(0.9);
        d1_XOFFL_R->SetMarkerSize(0.9);
        d1_XOFFR_L->SetMarkerSize(0.9);
        d1_XOFFR_R->SetMarkerSize(0.9);

        d0_DATL_L->SetMarkerColor(1);
        d0_DATL_R->SetMarkerColor(1);
        d0_DATR_L->SetMarkerColor(3);
        d0_DATR_R->SetMarkerColor(3);
        d0_XOFFL_L->SetMarkerColor(2);
        d0_XOFFL_R->SetMarkerColor(2);
        d0_XOFFR_L->SetMarkerColor(4);
        d0_XOFFR_R->SetMarkerColor(4);
        d1_DATL_L->SetMarkerColor(1);
        d1_DATL_R->SetMarkerColor(1);
        d1_DATR_L->SetMarkerColor(3);
        d1_DATR_R->SetMarkerColor(3);
        d1_XOFFL_L->SetMarkerColor(2);
        d1_XOFFL_R->SetMarkerColor(2);
        d1_XOFFR_L->SetMarkerColor(4);
        d1_XOFFR_R->SetMarkerColor(4);

	
        d0_DATL_L->SetTitle("Direction 0 change drive right Die:"+diePos+";Current Drive; Voltage (mV)");
        d0_DATL_R->SetTitle("Direction 0 change drive left Die:"+diePos+";Current Drive; Voltage (mV)");
        d0_DATR_L->SetTitle("Direction 0 change drive right Die:"+diePos+";Current Drive; Voltage (mV)");
        d0_DATR_R->SetTitle("Direction 0 change drive left Die:"+diePos+";Current Drive; Voltage (mV)");
        d0_XOFFL_L->SetTitle("Direction 0 change drive right Die:"+diePos+";Current Drive; Voltage (mV)");
        d0_XOFFL_R->SetTitle("Direction 0 change drive left Die:"+diePos+";Current Drive; Voltage (mV)");
        d0_XOFFR_L->SetTitle("Direction 0 change drive right Die:"+diePos+";Current Drive; Voltage (mV)");
        d0_XOFFR_R->SetTitle("Direction 0 change drive left Die:"+diePos+";Current Drive; Voltage (mV)");
        d1_DATL_L->SetTitle("Direction 1 change drive right Die:"+diePos+";Current Drive; Voltage (mV)");
        d1_DATL_R->SetTitle("Direction 1 change drive left Die:"+diePos+";Current Drive; Voltage (mV)");
        d1_DATR_L->SetTitle("Direction 1 change drive right Die:"+diePos+";Current Drive; Voltage (mV)");
        d1_DATR_R->SetTitle("Direction 1 change drive left Die:"+diePos+";Current Drive; Voltage (mV)");
        d1_XOFFL_L->SetTitle("Direction 1 change drive right Die:"+diePos+";Current Drive; Voltage (mV)");
        d1_XOFFL_R->SetTitle("Direction 1 change drive left Die:"+diePos+";Current Drive; Voltage (mV)");
        d1_XOFFR_L->SetTitle("Direction 1 change drive right Die:"+diePos+";Current Drive; Voltage (mV)");
        d1_XOFFR_R->SetTitle("Direction 1 change drive left Die:"+diePos+";Current Drive; Voltage (mV)");
        
        c1->SetName("Direction 0 change drive right Die:"+diePos);
        c2->SetName("Direction 0 change drive left Die:"+diePos);
        c3->SetName("Direction 1 change drive right Die:"+diePos);
        c4->SetName("Direction 1 change drive left Die:"+diePos);
        
        c1->cd();
        d0_DATL_L->Fit(fitBlack,"Q");
        d0_DATR_L->Fit(fitGreen,"Q","Same,P");
        d0_XOFFL_L->Fit(fitRed,"Q","Same,P");
        d0_XOFFR_L->Fit(fitBlue,"Q","Same,P");
        auto *legend1 = new TLegend(0.75,0.75,0.95,0.95);
        legend1->AddEntry(fitBlack,"DATL","L");
        legend1->AddEntry(fitGreen,"DATR","L");
        legend1->AddEntry(fitRed,"XOFFL","L");
        legend1->AddEntry(fitBlue,"XOFFR","L");
        legend1->Draw();
        
        c2->cd();
        d0_DATL_R->Fit(fitBlack,"Q");
        d0_DATR_R->Fit(fitGreen,"Q","Same,P");
        d0_XOFFL_R->Fit(fitRed,"Q","Same,P");
        d0_XOFFR_R->Fit(fitBlue,"Q","Same,P");
        auto *legend2 = new TLegend(0.75,0.75,0.95,0.95);
        legend2->AddEntry(fitBlack,"DATL","L");
        legend2->AddEntry(fitGreen,"DATR","L");
        legend2->AddEntry(fitRed,"XOFFL","L");
        legend2->AddEntry(fitBlue,"XOFFR","L");
        legend2->Draw();
        
        c3->cd();
        d1_DATL_L->Fit(fitBlack,"Q");
        d1_DATR_L->Fit(fitGreen,"Q","Same,P");
        d1_XOFFL_L->Fit(fitRed,"Q","Same,P");
        d1_XOFFR_L->Fit(fitBlue,"Q","Same,P");
        auto *legend3 = new TLegend(0.75,0.75,0.95,0.95);
        legend3->AddEntry(fitBlack,"DATL","L");
        legend3->AddEntry(fitGreen,"DATR","L");
        legend3->AddEntry(fitRed,"XOFFL","L");
        legend3->AddEntry(fitBlue,"XOFFR","L");
        legend3->Draw();
        
        
        c4->cd();
        d1_DATL_R->Fit(fitBlack,"Q");
        d1_DATR_R->Fit(fitGreen,"Q","Same,P");
        d1_XOFFL_R->Fit(fitRed,"Q","Same,P");
        d1_XOFFR_R->Fit(fitBlue,"Q","Same,P");
        auto *legend4 = new TLegend(0.75,0.75,0.95,0.95);
        legend4->AddEntry(fitBlack,"DATL","L");
        legend4->AddEntry(fitGreen,"DATR","L");
        legend4->AddEntry(fitRed,"XOFFL","L");
        legend4->AddEntry(fitBlue,"XOFFR","L");
        legend4->Draw();
        
        newFile->cd();
        c1->Write();
        c2->Write();
        c3->Write();
        c4->Write();
    }
    
    f->Close();
    newFile->Close();
    c1->Close();
    c2->Close();
    c3->Close();
    c4->Close();

    return;
    
}
