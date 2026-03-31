#ifndef BsToMuMuGammaAnalysis_RadiativeAnalysis_RadiativeRootTree
#define BsToMuMuGammaAnalysis_RadiativeAnalysis_RadiativeRootTree

#include <string>
#include <TROOT.h>
#include <TTree.h>
#include <TFile.h>
#include <TChain.h>
#include <vector>

class RadiativeRootTree {
public:
	RadiativeRootTree();
	~RadiativeRootTree();
	void resetEntries();
	void writeFile();
	void createTree(const std::string filename);
	void readTree(const std::string filename);
	void readTree(std::vector<std::string> filenames);
	void getAngles(const double aa, const double bb, const double cc, const double dd);
	void getVtx(const double aa, const double bb, const double cc, const double dd, const double ee, const double ff, const double gg, const double hh, const double ii);
	void getDeDx(const double f1, const double f2, const int f3);
	void fill();
	void setBranchAddresses();

public:
	int pileup_;
	int nPhotons_;
	int nMuons_;
	int nTightMuons_;
    int triggerBit_;

	double mu1Pt_;
	double mu1Eta_;
	double mu1Phi_;
	int mu1Charge_;
	double mu1MVAID_;

	double mu2Pt_;
	double mu2Eta_;
	double mu2Phi_;
	int mu2Charge_;
	double mu2MVAID_;

	double dimuonPt_;
	double dimuonEta_;
	double dimuonPhi_;
	double dimuonMass_;
	
	double phoPt_;
	double phoEta_;
	double phoPhi_;
	double phoMVAScore_;
	int phoMVAID_;

	double dimuonPhotonDeltaR_;

	// variables computed from p4 sum
	double invMass_p4sum_;
	double pointingAngle_p4sum_;
	double pointingAngleXY_p4sum_;
	double impactParameter_p4sum_;
	double flightLength_p4sum_;
	double flightLengthError_p4sum_;
	double isolation_p4sum_;
	double mumuChi2_;
	double mumuNdof_;
	double ct_p4sum_;
	double ct2D_p4sum_;

	// variables from the kinematic fit
	double invMass_kinFit_;
	double pointingAngle_kinFit_;
	double pointingAngleXY_kinFit_;
	double impactParameter_kinFit_;
	double flightLength_kinFit_;
	double flightLengthError_kinFit_;
	double isolation_kinFit_;
	double chi2_kinFit_;
	double ndof_kinFit_;

	// efficiency variables
	int muonMatch_;
	int photonMatch_;
	int pvMatch_;


	// arrays
	TFile* bmmgFile_;
	TTree* bmmgTree_;
};

#endif