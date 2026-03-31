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

  bmmgTree_->Branch("pileup",&pileup_ ,"pileup/I");
  bmmgTree_->Branch("nPhotons",&nPhotons_ ,"nPhotons/I");
  bmmgTree_->Branch("nMuons",&nMuons_ ,"nMuons/I");
  bmmgTree_->Branch("nTightMuons",&nTightMuons_ ,"nTightMuons/I");
  bmmgTree_->Branch("triggerBit", &triggerBit_, "triggerBit/I");

  bmmgTree_->Branch("mu1Pt", &mu1Pt_, "mu1Pt/D");
  bmmgTree_->Branch("mu1Eta", &mu1Eta_, "mu1Eta/D");
  bmmgTree_->Branch("mu1Phi", &mu1Phi_, "mu1Phi/D");
  bmmgTree_->Branch("mu1Charge", &mu1Charge_, "mu1Charge/I");
  bmmgTree_->Branch("mu1MVAID", &mu1MVAID_, "mu1MVAID/D");

  bmmgTree_->Branch("mu2Pt", &mu2Pt_, "mu2Pt/D");
  bmmgTree_->Branch("mu2Eta", &mu2Eta_, "mu2Eta/D");
  bmmgTree_->Branch("mu2Phi", &mu2Phi_, "mu2Phi/D");
  bmmgTree_->Branch("mu2Charge", &mu2Charge_, "mu2Charge/I");
  bmmgTree_->Branch("mu2MVAID", &mu2MVAID_, "mu2MVAID/D");

  bmmgTree_->Branch("dimuonPt", &dimuonPt_, "dimuonPt/D");
  bmmgTree_->Branch("dimuonEta", &dimuonEta_, "dimuonEta/D");
  bmmgTree_->Branch("dimuonPhi", &dimuonPhi_, "dimuonPhi/D");
  bmmgTree_->Branch("dimuonMass", &dimuonMass_, "dimuonMass/D");
  
  bmmgTree_->Branch("phoPt", &phoPt_, "phoPt/D");
  bmmgTree_->Branch("phoEta", &phoEta_, "phoEta/D");
  bmmgTree_->Branch("phoPhi", &phoPhi_, "phoPhi/D");
  bmmgTree_->Branch("phoMVAScore", &phoMVAScore_, "phoMVAScore/D");
  bmmgTree_->Branch("phoMVAID", &phoMVAID_, "phoMVAID/I");

  bmmgTree_->Branch("dimuonPhotonDeltaR", &dimuonPhotonDeltaR_, "dimuonPhotonDeltaR/D");

  bmmgTree_->Branch("invMass_p4sum", &invMass_p4sum_, "invMass_p4sum/D");
  bmmgTree_->Branch("pointingAngle_p4sum", &pointingAngle_p4sum_, "pointingAngle_p4sum/D");
  bmmgTree_->Branch("pointingAngleXY_p4sum", &pointingAngleXY_p4sum_, "pointingAngleXY_p4sum/D");
  bmmgTree_->Branch("impactParameter_p4sum", &impactParameter_p4sum_, "impactParameter_p4sum/D");
  bmmgTree_->Branch("flightLength_p4sum", &flightLength_p4sum_, "flightLength_p4sum/D");
  bmmgTree_->Branch("flightLengthError_p4sum", &flightLengthError_p4sum_, "flightLengthError_p4sum/D");
  bmmgTree_->Branch("isolation_p4sum", &isolation_p4sum_, "isolation_p4sum/D");
  bmmgTree_->Branch("mumuChi2", &mumuChi2_, "mumuChi2/D");
  bmmgTree_->Branch("mumuNdof", &mumuNdof_, "mumuNdof/D");
  bmmgTree_->Branch("ct_p4sum", &ct_p4sum_, "ct_p4sum/D");
  bmmgTree_->Branch("ct2D_p4sum", &ct2D_p4sum_, "ct2D_p4sum/D");

  bmmgTree_->Branch("invMass_kinFit", &invMass_kinFit_, "invMass_kinFit/D");
  bmmgTree_->Branch("pointingAngle_kinFit", &pointingAngle_kinFit_, "pointingAngle_kinFit/D");
  bmmgTree_->Branch("pointingAngleXY_kinFit", &pointingAngleXY_kinFit_, "pointingAngleXY_kinFit/D");
  bmmgTree_->Branch("impactParameter_kinFit", &impactParameter_kinFit_, "impactParameter_kinFit/D");
  bmmgTree_->Branch("flightLength_kinFit", &flightLength_kinFit_, "flightLength_kinFit/D");
  bmmgTree_->Branch("flightLengthError_kinFit", &flightLengthError_kinFit_, "flightLengthError_kinFit/D");
  bmmgTree_->Branch("isolation_kinFit", &isolation_kinFit_, "isolation_kinFit/D");
  bmmgTree_->Branch("chi2_kinFit", &chi2_kinFit_, "chi2_kinFit/D");
  bmmgTree_->Branch("ndof_kinFit", &ndof_kinFit_, "ndof_kinFit/D");

  bmmgTree_->Branch("muonMatch", &muonMatch_, "muonMatch/I");
  bmmgTree_->Branch("photonMatch", &photonMatch_, "photonMatch/I");
  bmmgTree_->Branch("pvMatch", &pvMatch_, "pvMatch/I");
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
  pileup_ = -9999999;
	nPhotons_ = -9999999;
  nMuons_ = -9999999;
  nTightMuons_ = -9999999;
  triggerBit_ = -9999999;

  mu1Pt_ = -9999999;
  mu1Eta_ = -9999999;
  mu1Phi_ = -9999999;
  mu1Charge_ = -9999999;
  mu1MVAID_ = -9999999;

  mu2Pt_ = -9999999;
  mu2Eta_ = -9999999;
  mu2Phi_ = -9999999;
  mu2Charge_ = -9999999;
  mu2MVAID_ = -9999999;

  dimuonPt_ = -9999999;
  dimuonEta_ = -9999999;
  dimuonPhi_ = -9999999;
  dimuonMass_ = -9999999;

  phoPt_ = -9999999;
  phoEta_ = -9999999;
  phoPhi_ = -9999999;
  phoMVAScore_ = -9999999;
  phoMVAID_ = -9999999;

  dimuonPhotonDeltaR_ = -9999999;

  invMass_p4sum_ = -9999999;
  pointingAngle_p4sum_ = -9999999;
  pointingAngleXY_p4sum_ = -9999999;
  impactParameter_p4sum_ = -9999999;
  flightLength_p4sum_ = -9999999;
  flightLengthError_p4sum_ = -9999999;
  isolation_p4sum_ = -9999999;
  mumuChi2_ = -9999999;
  mumuNdof_ = -9999999;
  ct_p4sum_ = -9999999;
  ct2D_p4sum_ = -9999999;

  invMass_kinFit_ = -9999999;
  pointingAngle_kinFit_ = -9999999;
  pointingAngleXY_kinFit_ = -9999999;
  impactParameter_kinFit_ = -9999999;
  flightLength_kinFit_ = -9999999;
  flightLengthError_kinFit_ = -9999999;
  isolation_kinFit_ = -9999999;
  chi2_kinFit_ = -9999999;
  ndof_kinFit_ = -9999999;

  muonMatch_ = -9999999;
  photonMatch_ = -9999999;
  pvMatch_ = -9999999;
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

  bmmgTree_->SetBranchAddress("pileup", &pileup_);
  bmmgTree_->SetBranchAddress("nPhotons", &nPhotons_);
  bmmgTree_->SetBranchAddress("nMuons", &nMuons_);
  bmmgTree_->SetBranchAddress("nTightMuons", &nTightMuons_);
  bmmgTree_->SetBranchAddress("triggerBit", &triggerBit_);

  bmmgTree_->SetBranchAddress("mu1Pt", &mu1Pt_);
  bmmgTree_->SetBranchAddress("mu1Eta", &mu1Eta_);
  bmmgTree_->SetBranchAddress("mu1Phi", &mu1Phi_);
  bmmgTree_->SetBranchAddress("mu1Charge", &mu1Charge_);
  bmmgTree_->SetBranchAddress("mu1MVAID", &mu1MVAID_);

  bmmgTree_->SetBranchAddress("mu2Pt", &mu2Pt_);
  bmmgTree_->SetBranchAddress("mu2Eta", &mu2Eta_);
  bmmgTree_->SetBranchAddress("mu2Phi", &mu2Phi_);
  bmmgTree_->SetBranchAddress("mu2Charge", &mu2Charge_);
  bmmgTree_->SetBranchAddress("mu2MVAID", &mu2MVAID_);

  bmmgTree_->SetBranchAddress("dimuonPt", &dimuonPt_);
  bmmgTree_->SetBranchAddress("dimuonEta", &dimuonEta_);
  bmmgTree_->SetBranchAddress("dimuonPhi", &dimuonPhi_);
  bmmgTree_->SetBranchAddress("dimuonMass", &dimuonMass_);

  bmmgTree_->SetBranchAddress("phoPt", &phoPt_);
  bmmgTree_->SetBranchAddress("phoEta", &phoEta_);
  bmmgTree_->SetBranchAddress("phoPhi", &phoPhi_);
  bmmgTree_->SetBranchAddress("phoMVAScore", &phoMVAScore_);
  bmmgTree_->SetBranchAddress("phoMVAID", &phoMVAID_);
  bmmgTree_->SetBranchAddress("dimuonPhotonDeltaR", &dimuonPhotonDeltaR_);

  bmmgTree_->SetBranchAddress("invMass_p4sum", &invMass_p4sum_);
  bmmgTree_->SetBranchAddress("pointingAngle_p4sum", &pointingAngle_p4sum_);
  bmmgTree_->SetBranchAddress("pointingAngleXY_p4sum", &pointingAngleXY_p4sum_);
  bmmgTree_->SetBranchAddress("impactParameter_p4sum", &impactParameter_p4sum_);
  bmmgTree_->SetBranchAddress("flightLength_p4sum", &flightLength_p4sum_);
  bmmgTree_->SetBranchAddress("flightLengthError_p4sum", &flightLengthError_p4sum_);
  bmmgTree_->SetBranchAddress("isolation_p4sum", &isolation_p4sum_);
  bmmgTree_->SetBranchAddress("mumuChi2", &mumuChi2_);
  bmmgTree_->SetBranchAddress("mumuNdof", &mumuNdof_);
  bmmgTree_->SetBranchAddress("ct_p4sum", &ct_p4sum_);
  bmmgTree_->SetBranchAddress("ct2D_p4sum", &ct2D_p4sum_);

  bmmgTree_->SetBranchAddress("invMass_kinFit", &invMass_kinFit_);
  bmmgTree_->SetBranchAddress("pointingAngle_kinFit", &pointingAngle_kinFit_);
  bmmgTree_->SetBranchAddress("pointingAngleXY_kinFit", &pointingAngleXY_kinFit_);
  bmmgTree_->SetBranchAddress("impactParameter_kinFit", &impactParameter_kinFit_);
  bmmgTree_->SetBranchAddress("flightLength_kinFit", &flightLength_kinFit_);
  bmmgTree_->SetBranchAddress("flightLengthError_kinFit", &flightLengthError_kinFit_);
  bmmgTree_->SetBranchAddress("isolation_kinFit", &isolation_kinFit_);
  bmmgTree_->SetBranchAddress("chi2_kinFit", &chi2_kinFit_);
  bmmgTree_->SetBranchAddress("ndof_kinFit", &ndof_kinFit_);

  bmmgTree_->SetBranchAddress("muonMatch", &muonMatch_);
  bmmgTree_->SetBranchAddress("photonMatch", &photonMatch_);
  bmmgTree_->SetBranchAddress("pvMatch", &pvMatch_);

}