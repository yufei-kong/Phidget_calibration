#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <cstring>
#include "TFile.h"
#include "TTree.h"
#include "TVector3.h"

void average(){

    TFile file("xyzflag1106_3.root", "update");
    TTree* tree = (TTree*)file.Get("tree");

    Double_t lx;
    Double_t ly;
    Double_t lz;
    TVector3 *B1=0;
    TVector3 *B2=0;
    TVector3 *B3=0;
    Int_t XYZflag;

    tree->SetBranchAddress("Ix", &lx);
    tree->SetBranchAddress("Iy", &ly);
    tree->SetBranchAddress("Iz", &lz);
    tree->SetBranchAddress("B1", &B1);
    tree->SetBranchAddress("B2", &B2);
    tree->SetBranchAddress("B3", &B3);
    tree->SetBranchAddress("XYZflag", &XYZflag);
//cout<<"ok"<<endl;
    Int_t n_entries = tree->GetEntries();

    TFile *newfile = new TFile("./flipz_ave1106.root", "recreate");
    TTree *newtree = tree->CloneTree(0);
/*
//cout<<"ok"<<endl;
    for(Int_t i=0; i<n_entries; i++){
cout<<"ok1"<<endl;
        tree->GetEntry(i);
cout<<"ok2"<<endl;
	XYZflag=0;
        if(ly==2.90&&lz==4.00) XYZflag = 1;
	if(lx==3.12&&lz==4.00) XYZflag = 2;
	if(ly==2.90&&lx==3.12) XYZflag = 3;
        newtree->Fill();
    }
*/
    Double_t curr=0;
    Double_t aveB1x, aveB1y, aveB1z, aveB2x, aveB2y, aveB2z, aveB3x, aveB3y, aveB3z;
    Double_t Ncurr = 0;

    

    for(Int_t j=0; j<52; j++){
	//curr = 2.70 + j * 0.02; // x; j<41
        //curr = 2.00 + j * 0.02; // y; j<72
        curr = 3.20 + j * 0.02; // z; j<52
        Ncurr = 0;
	aveB1x = 0;
        aveB1y = 0;
        aveB1z = 0;
        aveB2x = 0;
        aveB2y = 0;
        aveB2z = 0;
        aveB3x = 0;
        aveB3y = 0;
        aveB3z = 0;
        cout<<"curr="<<curr<<endl;
	for(Int_t i=0; i<n_entries; i++){
            tree->GetEntry(i);cout<<"lx="<<lx<<endl;
    	    if(XYZflag!=3) continue;
            if(lz>=(curr-0.005)&&lz<=(curr+0.002)){
	        Ncurr = Ncurr + 1;
		aveB1x = aveB1x + B1->X(); cout<<"B1x:"<<aveB1x<<endl;
                aveB2x = aveB2x + B2->X();
                aveB3x = aveB3x + B3->X();
                aveB1y = aveB1y + B1->Y();
                aveB2y = aveB2y + B2->Y();
                aveB3y = aveB3y + B3->Y(); cout<<"B2y:"<<aveB2y<<endl;
                aveB1z = aveB1z + B1->Z();
                aveB2z = aveB2z + B2->Z();
                aveB3z = aveB3z + B3->Z();
            }
	}
	if(Ncurr==0) continue;
	aveB1x = aveB1x / Ncurr;
        aveB2x = aveB2x / Ncurr;
        aveB3x = aveB3x / Ncurr;
        aveB1y = aveB1y / Ncurr;
        aveB2y = aveB2y / Ncurr;
        aveB3y = aveB3y / Ncurr;
        aveB1z = aveB1z / Ncurr;
        aveB2z = aveB2z / Ncurr;
        aveB3z = aveB3z / Ncurr;
        cout<<'('<<aveB1x<<','<<aveB1y<<','<<aveB1z<<')'<<endl<<'('<<aveB2x<<','<<aveB2y<<','<<aveB2z<<')'<<endl<<'('<<aveB3x<<','<<aveB3y<<','<<aveB3z<<')'<<endl<<"---------"<<endl;
	lx = 3.12;
	ly = 2.90;
	lz = curr;
	XYZflag = 3;
	B1->SetXYZ(aveB1x, aveB1y, aveB1z);
        B2->SetXYZ(aveB2x, aveB2y, aveB2z);
        B3->SetXYZ(aveB3x, aveB3y, aveB3z);
	newtree->Fill();
    }

    newtree->Write();
    newfile->Close();
    cout<<"finished!"<<endl;
}
