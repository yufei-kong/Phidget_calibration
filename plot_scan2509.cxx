// File: plot_ttree_graphs.C
// This macro reads two ROOT files with TTrees, 
// creates a line graph from the first tree and 
// a scatter graph from the second tree, 
// and draws them on the same canvas.

#include "TFile.h"
#include "TTree.h"
#include "TGraph.h"
#include "TCanvas.h"
#include "TLegend.h"
#include "TStyle.h"
#include "TVector3.h"
#include <vector>

void plot_scan2509() {
    gStyle->SetOptStat(0);

    // Open input files
    TFile *f1 = TFile::Open("Zresults_scan.root");
    TFile *f2 = TFile::Open("ave1106Z.root");
    TFile *f3 = TFile::Open("flipz_ave1106.root");
    if (!f1 || !f2 || !f3) {
        printf("Error: cannot open input files\n");
        return;
    }

    // Get trees (assume they are called "tree")
    TTree *t1 = (TTree*)f1->Get("tree");
    TTree *t2 = (TTree*)f2->Get("tree");
    TTree *t3 = (TTree*)f3->Get("tree");
    if (!t1 || !t2 || !t3) {
        printf("Error: tree not found in one of the files\n");
        return;
    }

    // Branch variables
    Float_t i1, i4, i6;
    Double_t Ix1, Iy1, Iz1, Ix2, Iy2, Iz2, Ix3, Iy3, Iz3;
    Float_t Bx1, By1, Bz1, B1;
    TVector3 *B2=0;
    TVector3 *B3=0;

    // --- First tree: line graph ---
    t1->SetBranchAddress("i1", &i1);
    t1->SetBranchAddress("i4", &i4);
    t1->SetBranchAddress("i6", &i6);

    t1->SetBranchAddress("Bx4", &Bx1);
    t1->SetBranchAddress("By5", &By1);
    t1->SetBranchAddress("Bz1", &Bz1);
    t1->SetBranchAddress("B5", &B1);

    // --- Second tree: scatter graph ---

    t2->SetBranchAddress("Ix", &Ix2);
    t2->SetBranchAddress("Iy", &Iy2);
    t2->SetBranchAddress("Iz", &Iz2);

    t2->SetBranchAddress("B1", &B2);

    t3->SetBranchAddress("Ix", &Ix3);
    t3->SetBranchAddress("Iy", &Iy3);
    t3->SetBranchAddress("Iz", &Iz3);

    t3->SetBranchAddress("B1", &B3);

    double *vx = new double[103];
    double *vy = new double[103];

    Int_t ii=0;

    Long64_t n1 = t1->GetEntries();
    for (Int_t i=0; i<n1; i++) {
        t1->GetEntry(i);
        Ix1=-i1/20;
        Iy1=-i4/8;
        Iz1=i6/20;
        Bz1=-Bz1;
        //if(Ix1>3.12||Ix1<3) continue;
        vx[ii] = (double)Iz1;
        vy[ii] = -(double)Bz1;
//        vx[ii] = 1;
//        vy[ii] = 1;
        cout<<'('<<vx[ii]<<','<<vy[ii]<<')'<<endl;
        ii++;
    }
    cout<<ii<<endl;
    ii=0;

    TGraph *gLine = new TGraph(103, vx, vy);//x81,y58,z103
//    TF1 *fit1 = new TF1("fit1", "pol1", 2.65, 3.55);//x
//    TF1 *fit1 = new TF1("fit1", "pol1", 2.00, 3.42);//y
    TF1 *fit1 = new TF1("fit1", "pol1", 3.20, 4.22);
    fit1->SetLineColor(kBlue);
    gLine->Fit(fit1, "R");
    Double_t slope1 = fit1->GetParameter(1);
    Double_t slope_err1 = fit1->GetParError(1);
    Double_t b1 = fit1->GetParameter(0);
//    Double_t slope_err1 = fit1->GetParError(0);
    gLine->SetLineColor(kBlue);
    gLine->SetMarkerColor(kBlue);
    gLine->SetLineWidth(2);
    gLine->SetTitle("Comparison between simulation and measurement (Bz);Iz (A);Bz (mG)");

    double *sx = new double[35];
    double *sy = new double[35];

    Long64_t n2 = t2->GetEntries();
    for (Int_t i=0; i<n2; i++) {
        t2->GetEntry(i);
        //if(Ix2>3.12||Ix2<3) continue;
        sx[ii] = (double)Iz2;
        sy[ii] = -(B2->Z())*1000.;
//        sx[ii] = 2;
//        sy[ii] = 0;
        ii++;
    }
    cout<<ii<<endl;
    ii=0;

    TGraph *gScatter = new TGraph(35, sx, sy);//x40,y35,z35
//    TF1 *fit2 = new TF1("fit2", "pol1", 2.65, 3.55);
//    TF1 *fit2 = new TF1("fit2", "pol1", 2.00, 3.42);
    TF1 *fit2 = new TF1("fit2", "pol1", 3.20, 4.22);
    gScatter->Fit(fit2, "R");
    Double_t slope2 = fit2->GetParameter(1);
    Double_t slope_err2 = fit2->GetParError(1);
    Double_t b2 = fit2->GetParameter(0);
    gScatter->GetYaxis()->SetRangeUser(-55, 55);
    gScatter->SetMarkerStyle(21);
    gScatter->SetMarkerColor(kRed);
    fit2->SetLineColor(kRed);

    double *sx2 = new double[26];
    double *sy2 = new double[26];

    Long64_t n3 = t3->GetEntries();
    for (Int_t i=0; i<n3; i++) {
        t3->GetEntry(i);
        //if(Ix2>3.12||Ix2<3) continue;
        sx2[ii] = (double)Iz3;
        sy2[ii] = (B3->Z())*1000.;
//        sx[ii] = 2;
//        sy[ii] = 0;
        ii++;
    }
    cout<<ii<<endl;

    TGraph *gScatter2 = new TGraph(26, sx2, sy2);//x38,y30,z26
//    TF1 *fit3 = new TF1("fit3", "pol1", 2.65, 3.55);
//    TF1 *fit3 = new TF1("fit3", "pol1", 2.00, 3.42);
    TF1 *fit3 = new TF1("fit3", "pol1", 3.20, 4.22);
    gScatter2->Fit(fit3, "R");
    Double_t slope3 = fit3->GetParameter(1);
    Double_t slope_err3 = fit3->GetParError(1);
    Double_t b3 = fit3->GetParameter(0);
    gScatter2->GetYaxis()->SetRangeUser(-55, 55);
    gScatter2->SetMarkerStyle(21);
    gScatter2->SetMarkerColor(kGreen);
    fit3->SetLineColor(kGreen);

    cout<<"slope1 = "<<slope1<<endl;
    cout<<"slope2 = "<<slope2<<endl;
    cout<<"slope3 = "<<slope3<<endl;

    cout<<"average diff = "<<std::abs(3.1*(slope3-slope2)+(b3-b2))<<endl;

    // --- Draw both on the same canvas ---
    TCanvas *c = new TCanvas("c","c",800,600);
//    gLine->GetYaxis()->SetRangeUser(-55, 55);
    gLine->GetYaxis()->SetRangeUser(-90, 100);
    gLine->Draw("AP");        // A: draw axis, L: line
    gScatter->Draw("P same"); // P: markers, "same": overlay
    fit2->Draw("same");
    gScatter2->Draw("P same");
    fit3->Draw("same");

    // Legend
    TLegend *leg = new TLegend(0.65,0.75,0.88,0.88);
    leg->AddEntry(gLine, "simulated Bz", "l");
    leg->AddEntry(gScatter, "measured Bz", "p");
    leg->AddEntry(gScatter2, "measured Bz(flipped)", "p");
    leg->Draw();

    TLatex *latex = new TLatex();
    latex->SetNDC();
    latex->SetTextSize(0.05);
    latex->SetTextColor(kBlue);
    latex->DrawLatex(0.15, 0.85, Form("Slope_{sim} = %.3f +/- %.3f", slope1, slope_err1));
    latex->SetTextColor(kRed);
    latex->DrawLatex(0.15, 0.78, Form("Slope_{mea} = %.3f +/- %.3f", slope2, slope_err2));
    latex->SetTextColor(kBlack);
    latex->DrawLatex(0.15, 0.71, Form("Scale factor = %.3f", slope1/slope2));
    latex->SetTextColor(kGreen);
    latex->DrawLatex(0.15, 0.64, Form("Average #Delta B_x = %.3f", std::abs(3.71*(slope3-slope2)+(b3-b2))));

    c->SaveAs("combined_graphs.png");
}
