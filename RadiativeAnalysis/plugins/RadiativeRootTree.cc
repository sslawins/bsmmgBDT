#include "BsToMuMuGammaAnalysis/RadiativeAnalysis/interface/RadiativeRootTree.h"

RadiativeRootTree::RadiativeRootTree()
	{
		resetEntries();
		bmmgTree_ = 0;
		bmmgFile_ = 0;
	}

void RadiativeRootTree::createTree(const std::string filename)
{
  // open root file
  bmmgFile_ = new TFile (filename.c_str(), "RECREATE" );
  int bufsize = 256000;
  // create tree structure
  bmmgTree_ = new TTree("BMMGTree","BMMGTree",bufsize);

  bmmgTree_->Branch("nPhotons",&nPhotons_ ,"nPhotons/I");
  bmmgTree_->Branch("nMuons",&nMuons_ ,"nMuons/I");
  bmmgTree_->Branch("triggerBit", &triggerBit_, "triggerBit/I");

}

RadiativeRootTree::~RadiativeRootTree()
{}

void RadiativeRootTree::writeFile()
{
  bmmgFile_->Write();
  bmmgFile_->Close();

}
void RadiativeRootTree::resetEntries()
{
	int placeholder = -9999999;
	nPhotons_ = placeholder;
  nMuons_ = placeholder;
  triggerBit_ = placeholder;
}



void RadiativeRootTree::fill()
{
  bmmgTree_->Fill();
}
void RadiativeRootTree::readTree(const std::string filename)
{
  bmmgFile_ = new TFile (filename.c_str(), "READ" );
  bmmgTree_ =  (TTree*) bmmgFile_->Get("BMMGTree");
  setBranchAddresses();
}

void RadiativeRootTree::readTree(std::vector<std::string> filenames){
  TChain * myChain = new TChain("BMMGTree");
  for(std::vector<std::string>::iterator it = filenames.begin(); it != filenames.end(); it++){
    myChain->Add( (*it).c_str());
  }
  bmmgTree_ = myChain;
  setBranchAddresses();
}
void RadiativeRootTree::setBranchAddresses(){

  
  bmmgTree_->SetBranchAddress("nPhotons", &nPhotons_);
  bmmgTree_->SetBranchAddress("nMuons", &nMuons_);
  bmmgTree_->SetBranchAddress("triggerBit", &triggerBit_);



}