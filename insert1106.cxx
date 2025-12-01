#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <cstring>
#include "TFile.h"
#include "TTree.h"
#include "TVector3.h"

void insert1106() {
    // open csv file
    const char* csvFile="./log1106_3.csv";
    std::ifstream file(csvFile);
    if (!file.is_open()) {
        std::cerr << "Fail to open" << csvFile << std::endl;
        return;
    }

    // create branch

    TTree *tree = new TTree("tree","tree");

    Int_t Npos;
//    Long_t ASCseri;
//    string Nseri;
    Double_t lx;
    Double_t ly;
    Double_t lz;
    TVector3 B1;
    TVector3 B2;
    TVector3 B3;
//    TVector3 B3;
//    TVector3 B4;
//    TVector3 B5;
//    TVector3 B6;

    Int_t Cflag;
    Int_t XYZflag;

    tree->Branch("Npos", &Npos);
//    tree->Branch("Nseri", &Nseri);
//    tree->Branch("ASCseri", &ASCseri);
    tree->Branch("Ix", &lx); // location
    tree->Branch("Iy", &ly);
    tree->Branch("Iz", &lz);
    tree->Branch("B1", &B1); //B-field
    tree->Branch("B2", &B2);
    tree->Branch("B3", &B3);
//    tree->Branch("B3", &B3);
//    tree->Branch("B4", &B4);
//    tree->Branch("B5", &B5);
//    tree->Branch("B6", &B6);
//    tree->Branch("Cflag", &Cflag);
    tree->Branch("XYZflag", &XYZflag);
//    tree->Branch("qe_pre", &qe_pre); // QE in precalibration
//    tree->Branch("dynode", &dynode); //dynode angle, == -1 if no data

    // create root
    TFile *newfile = new TFile("./log1106_3.root", "recreate");
    //TTree *newtree = tree.CloneTree(0);

    // insert data
    std::string line;  
    std::getline(file, line);
    

    for(Int_t i=0; i<195; i++){
        std::getline(file, line);
	std::istringstream row(line);
        std::string value;

	for(Int_t j=0; j<12; j++){
            std::getline(row, value, ',');
            if(j==0) lx = std::stod(value);
            if(j==1) ly = std::stod(value);
	    if(j==2) lz = std::stod(value);
	    if(j==3) B1.SetX(std::stod(value));
            if(j==4) B1.SetY(std::stod(value));
            if(j==5) B1.SetZ(std::stod(value));
//            if(j==0) Npos = std::stoi(value);
//            if(j==7) Cflag = std::stoi(value);
//            if(j==8) XYZflag = std::stoi(value);
/*            if(j==9) B4.SetX(std::stod(value));
            if(j==10) B4.SetY(std::stod(value));
            if(j==11) B4.SetZ(std::stod(value));
*/            if(j==6) B2.SetX(std::stod(value));
            if(j==7) B2.SetY(std::stod(value));
            if(j==8) B2.SetZ(std::stod(value));
            if(j==9) B3.SetX(std::stod(value));
            if(j==10) B3.SetY(std::stod(value));
            if(j==11) B3.SetZ(std::stod(value));
//cout<<lz<<endl;
    	}
//    dynode = -1;
//    ASCseri = (static_cast<int>(Nseri[0])-65) * 260000 + (static_cast<int>(Nseri[1])-65) * 10000 + std::stoi(Nseri.substr(2,4)); cout<<Nseri<<','<<ASCseri<<endl;
    tree->Fill();
    }

    tree->Write();
    newfile->Close();
    std::cout << "finished!" << std::endl;
}

