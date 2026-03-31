#include "FWCore/Framework/interface/one/EDAnalyzer.h"
#include "FWCore/Framework/interface/stream/EDAnalyzer.h"

#include "FWCore/Framework/interface/Event.h"
#include "FWCore/Framework/interface/EventSetup.h"
#include "DataFormats/Common/interface/Handle.h"
#include "FWCore/Framework/interface/ESHandle.h"
#include "FWCore/ParameterSet/interface/ParameterSet.h"
#include "FWCore/MessageLogger/interface/MessageLogger.h"
#include "FWCore/Framework/interface/MakerMacros.h"

#include "DataFormats/PatCandidates/interface/Muon.h"
#include "DataFormats/PatCandidates/interface/PackedCandidate.h"
#include "DataFormats/VertexReco/interface/Vertex.h"
#include "DataFormats/ParticleFlowCandidate/interface/PFCandidate.h"

#include "DataFormats/Candidate/interface/Candidate.h"

#include "DataFormats/HepMCCandidate/interface/GenParticle.h"
#include "DataFormats/MuonReco/interface/Muon.h"
#include "DataFormats/EgammaCandidates/interface/Photon.h"
#include "DataFormats/PatCandidates/interface/Photon.h"

#include "DataFormats/Math/interface/deltaR.h"
#include "HLTrigger/HLTcore/interface/HLTConfigProvider.h"
#include "HLTrigger/HLTcore/interface/HLTPrescaleProvider.h"

#include "DataFormats/Common/interface/TriggerResults.h"
#include "FWCore/Common/interface/TriggerNames.h"

#include "MagneticField/Engine/interface/MagneticField.h"
#include "MagneticField/Records/interface/IdealMagneticFieldRecord.h"

#include "RecoEcal/EgammaCoreTools/interface/EcalClusterLazyTools.h"
#include "DataFormats/EcalRecHit/interface/EcalRecHitCollections.h"
#include "FWCore/Framework/interface/ConsumesCollector.h"

#include "TrackingTools/TransientTrack/interface/TransientTrackBuilder.h"
#include "TrackingTools/Records/interface/TransientTrackRecord.h"
#include "RecoVertex/KalmanVertexFit/interface/KalmanVertexFitter.h"
#include "RecoVertex/VertexPrimitives/interface/TransientVertex.h"

#include "RecoVertex/KinematicFitPrimitives/interface/KinematicParticle.h"
#include "RecoVertex/KinematicFitPrimitives/interface/ParticleMass.h"
#include "RecoVertex/KinematicFitPrimitives/interface/KinematicTree.h"
#include "RecoVertex/KinematicFitPrimitives/interface/KinematicVertex.h"
#include "RecoVertex/KinematicFitPrimitives/interface/KinematicParticleFactoryFromTransientTrack.h"
#include "RecoVertex/KinematicFit/interface/KinematicParticleVertexFitter.h"
#include "RecoVertex/KinematicFitPrimitives/interface/RefCountedKinematicTree.h"
#include "RecoVertex/KinematicFitPrimitives/interface/MultiTrackKinematicConstraint.h"
#include "RecoVertex/KinematicFit/interface/MultiTrackPointingKinematicConstraint.h"
#include "RecoVertex/KinematicFit/interface/KinematicConstrainedVertexFitter.h"



#include "TrackingTools/TrajectoryState/interface/FreeTrajectoryState.h"
#include "TrackingTools/TrajectoryParametrization/interface/CartesianTrajectoryError.h"
#include "DataFormats/GeometryVector/interface/GlobalVector.h"
#include "DataFormats/GeometryVector/interface/GlobalPoint.h"

#include "RecoVertex/VertexTools/interface/VertexDistance3D.h"

#include "BsToMuMuGammaAnalysis/run3mvaid/interface/MuonMVAID.h"


#include "TH1D.h"
#include "TH2D.h"
#include "TProfile.h"
#include "TFile.h"
#include "TMath.h"
#include "TLorentzVector.h"

#include <iostream>
#include <sstream>
#include <iomanip> 
#include <utility>
#include <numeric>

#include "BsToMuMuGammaAnalysis/RadiativeAnalysis/interface/RadiativeRootTree.h"
#include "BsToMuMuGammaAnalysis/RadiativeAnalysis/interface/TrainingVariables.h"


using namespace std;


//object definition
class RadiativeAnalysisAOD : public edm::one::EDAnalyzer<> {
public:

  //constructor, function is called when new object is created
  explicit RadiativeAnalysisAOD(const edm::ParameterSet& conf);

  //destructor, function is called when object is destroyed
  ~RadiativeAnalysisAOD();

  //edm filter plugin specific functions
  virtual void beginJob();

  virtual void analyze(const edm::Event&, const edm::EventSetup&);
  virtual void endJob();
  math::XYZPoint pca(math::XYZPoint pv, math::XYZPoint sv, math::XYZVectorD pMuMu);
  bool isSameDecay(const std::vector<int>&, const std::vector<int>&);

private:

  edm::ParameterSet theConfig;
  unsigned int theEventCount;

  edm::EDGetTokenT < vector<reco::GenParticle> > theGenParticleToken;
  edm::EDGetTokenT < vector<pat::Muon> > theMuonToken;
  edm::EDGetTokenT < vector<pat::Photon> > thePhotonToken;
  edm::EDGetTokenT < vector<pat::PackedCandidate> > thePackedCandidateToken;
  edm::EDGetTokenT < vector<reco::Vertex> > theVertexToken;
  edm::EDGetTokenT < edm::TriggerResults > theTriggerResultsToken;

  edm::ESGetToken <TransientTrackBuilder, TransientTrackRecord> theTransientTrackBuilderToken;
  // edm::EDGetTokenT<EcalRecHitCollection> ebRecHitsToken_;
  // edm::EDGetTokenT<EcalRecHitCollection> eeRecHitsToken_;
  edm::ESGetToken<MagneticField, IdealMagneticFieldRecord> m_fieldToken;
  unique_ptr<EcalClusterLazyToolsBase::ESGetTokens> esGetTokens;

  RadiativeRootTree* bmmgRootTree_;
  std::string outputFile_;
  MuonMVAID* muonMVAIDProducer;

  std::vector<int> MuMuG = {22, 13, -13};
};

math::XYZPoint RadiativeAnalysisAOD::pca(math::XYZPoint pv, math::XYZPoint sv, math::XYZVectorD pMuMu){
  //s = (PV - SV) * (pMuMu) / |pMuMu|^2 
  double s = ((pv - sv).Dot(pMuMu)) / pMuMu.Mag2();
  //pca = sv + s*pMuMu
  math::XYZPoint PCA = sv + s*pMuMu;

  return PCA;
}


RadiativeAnalysisAOD::RadiativeAnalysisAOD(const edm::ParameterSet& conf)
  : theConfig(conf), theEventCount(0)
{
  cout <<" CTORXX" << endl;

  theGenParticleToken = consumes< vector<reco::GenParticle>  >( edm::InputTag("prunedGenParticles"));
  theMuonToken = consumes< vector<pat::Muon>  >( edm::InputTag("slimmedMuons"));
  thePhotonToken = consumes< vector<pat::Photon>  >( edm::InputTag("slimmedPhotons"));
  thePackedCandidateToken = consumes< vector<pat::PackedCandidate>  >( edm::InputTag("packedPFCandidates"));
  theVertexToken = consumes< vector<reco::Vertex>  >( edm::InputTag("offlineSlimmedPrimaryVertices"));
  theTriggerResultsToken = consumes<edm::TriggerResults>(edm::InputTag("TriggerResults", "", "HLT"));

  theTransientTrackBuilderToken = esConsumes(edm::ESInputTag("", "TransientTrackBuilder"));
  // ebRecHitsToken_ = consumes<EcalRecHitCollection>(edm::InputTag("reducedEgamma", "reducedEBRecHits", "RECO"));
  // eeRecHitsToken_ = consumes<EcalRecHitCollection>(edm::InputTag("reducedEgamma", "reducedEERecHits", "RECO"));
  m_fieldToken = esConsumes<MagneticField, IdealMagneticFieldRecord>();
  esGetTokens = make_unique<EcalClusterLazyToolsBase::ESGetTokens>(consumesCollector());

  outputFile_ = theConfig.getUntrackedParameter<std::string>("outputFile");
}

RadiativeAnalysisAOD::~RadiativeAnalysisAOD()
{
  cout <<" DTOR" << endl;
}

bool RadiativeAnalysisAOD::isSameDecay(const std::vector<int>& dec1, const std::vector<int>& dec2) {
    
    if (dec1.size() != dec2.size()) {
        return false; 
    }

    std::set<int> dec1Set(dec1.begin(), dec1.end());
    std::set<int> dec2Set(dec2.begin(), dec2.end());

    return dec1Set == dec2Set;
}


void RadiativeAnalysisAOD::beginJob()
{
  cout << "HERE RadiativeAnalysisAOD::beginJob()" << endl;
  bmmgRootTree_ = new RadiativeRootTree();
  bmmgRootTree_->createTree(outputFile_);

  muonMVAIDProducer = new MuonMVAID(theConfig);

}

void RadiativeAnalysisAOD::endJob()
{
  cout << "HERE RadiativeAnalysisAOD::endJob()" << endl;
  bmmgRootTree_->writeFile();
  delete bmmgRootTree_;

  delete muonMVAIDProducer;
}


void RadiativeAnalysisAOD::analyze(
    const edm::Event& ev, const edm::EventSetup& es)
{
  std::cout << " -------------------------------- HERE RadiativeAnalysisAOD::analyze "<< std::endl;
  const std::vector<reco::GenParticle> & genPar = ev.get(theGenParticleToken);
  const std::vector<pat::Muon> & patMuonsFull = ev.get(theMuonToken);
  const std::vector<pat::Photon> & patPhotonsFull = ev.get(thePhotonToken);
  const std::vector<pat::PackedCandidate> & patPackedCandidates = ev.get(thePackedCandidateToken);
  const std::vector<reco::Vertex> & patVertices = ev.get(theVertexToken);

  // vertex fitting
  const TransientTrackBuilder trackBuilder = es.getData(theTransientTrackBuilderToken);
  auto const& field = es.getData(m_fieldToken);
  // EcalClusterLazyTools lazyTools(ev, esGetTokens->get(es), ebRecHitsToken_, eeRecHitsToken_);

  //trigger info
  const edm::TriggerResults & triggerResults = ev.get(theTriggerResultsToken);
  edm::TriggerNames triggerNames = ev.triggerNames(triggerResults);

  ///// reco matching
  GlobalPoint genPV;
  vector<const reco::Candidate*> genMuons;
  vector<const reco::Candidate*> genPhotons;
  for(const auto& genP : genPar)
  {
    if (abs(genP.pdgId()) == 511)
    {
      vector<int> daughters;
      for(unsigned int i=0; i < genP.numberOfDaughters(); i++)
      {
        daughters.push_back(genP.daughter(i)->pdgId());
      }
      if(isSameDecay(daughters, MuMuG))
      {
        for(unsigned int i=0; i < genP.numberOfDaughters(); i++)
        {
          if(abs(genP.daughter(i)->pdgId()) == 13) genMuons.push_back(genP.daughter(i));
          if(abs(genP.daughter(i)->pdgId()) == 22) genPhotons.push_back(genP.daughter(i));
        }

        // find the primary vertex
        const reco::Candidate* mother = genP.mother();
        if(!mother || !mother->mother()) continue;
        while(mother->mother()->pdgId() != 2212)
        {
          if(!mother->mother()) continue;
          mother = mother->mother();
        }
        genPV = GlobalPoint(mother->vx(), mother->vy(), mother->vz());

      }
    }
  }

    // reco muon matching
  vector<pat::Muon> patMuons;
  vector<const reco::Candidate*> genMatchedMuons;
  for (const reco::Candidate* genMu : genMuons)
  {
    float minDR = 10;
    const pat::Muon* bestMatchedMuon;
    bool matched = false;
    for (const auto& recoMu : patMuonsFull)
    {
      float dR = reco::deltaR(recoMu, *genMu);
      if (dR < minDR)
      {
        minDR = dR;
        bestMatchedMuon = &recoMu;
        matched = true;
      }
    }
    if (matched && minDR < 0.01)
    {
      patMuons.push_back(pat::Muon(*bestMatchedMuon));
      genMatchedMuons.push_back(genMu);
    }
  }

    // reco photon matching
  vector<pat::Photon> patPhotons;
  vector<const reco::Candidate*> genMatchedPhotons;
  for (const reco::Candidate* genPh : genPhotons)
  {
    float minDR = 10;
    const pat::Photon* bestMatchedPhoton;
    bool matched = false;
    for (const auto& recoPh : patPhotonsFull)
    {
      float dR = reco::deltaR(recoPh, *genPh);
      if (dR < minDR)
      {
        minDR = dR;
        bestMatchedPhoton = &recoPh;
        matched = true;
      }
    }
    if (matched && minDR < 0.02)
    {
      patPhotons.push_back(pat::Photon(*bestMatchedPhoton));
      genMatchedPhotons.push_back(genPh);
    }
  }
  // PV matching
  double minDistPV = 10;
  GlobalPoint bestMatchedPV;
  std::vector<GlobalPoint> recoPV;
  for (const auto& pv : patVertices)
  {
    double distPV = sqrt(pow(pv.position().x() - genPV.x(), 2) + pow(pv.position().y() - genPV.y(), 2) + pow(pv.position().z() - genPV.z(), 2));
    if (distPV < minDistPV)
    {
      minDistPV = distPV;
      bestMatchedPV = GlobalPoint(pv.position().x(), pv.position().y(), pv.position().z());
    }
  }
  if(minDistPV < 0.01) recoPV.push_back(bestMatchedPV);

  if(patMuons.size() < 2 || patPhotons.size() < 1 || recoPV.size() < 1)
  {
    return;
  }
  /////
  /////

  bmmgRootTree_->resetEntries();


  bool trigger_bit = false;

  for (unsigned int i = 0; i < triggerResults.size(); i++)
  {
    TString name = triggerNames.triggerName(i);
    if(name.Contains("HLT_DoubleMu4_3_LowMass_v"))
      trigger_bit = triggerResults.accept(i);
  }

  bmmgRootTree_->triggerBit_ = trigger_bit;
  bmmgRootTree_->nPhotons_ = patPhotonsFull.size();
  bmmgRootTree_->nMuons_ = patMuonsFull.size();
  bmmgRootTree_->pileup_ = patVertices.size();

  vector<float> muonMVAIDs = muonMVAIDProducer->produce(patMuonsFull);
  int nTightMuons = 0;
  for (auto mvaID : muonMVAIDs) {
    if (mvaID > 0.83) nTightMuons++;
  }
  bmmgRootTree_->nTightMuons_ = nTightMuons;



  vector<size_t> muonIndicesSortedByMVAID(patMuonsFull.size());
  iota(muonIndicesSortedByMVAID.begin(), muonIndicesSortedByMVAID.end(), 0);
  sort(muonIndicesSortedByMVAID.begin(), muonIndicesSortedByMVAID.end(),
       [&muonMVAIDs](size_t i1, size_t i2) { return muonMVAIDs[i1] > muonMVAIDs[i2]; });

  // select 2 muons with the highest id, that have opposite charge
  pat::Muon mu1;
  pat::Muon mu2;
  
  mu1 = patMuonsFull[muonIndicesSortedByMVAID[0]];
  bmmgRootTree_->mu1MVAID_ = muonMVAIDs[muonIndicesSortedByMVAID[0]];
  for (size_t i = 1; i < muonIndicesSortedByMVAID.size(); ++i) {
    mu2 = patMuonsFull[muonIndicesSortedByMVAID[i]];
    if (mu1.charge()* mu2.charge() == -1) {
      bmmgRootTree_->mu2MVAID_ = muonMVAIDs[muonIndicesSortedByMVAID[i]];
      break;
    }
    else if( i == muonIndicesSortedByMVAID.size() - 1 ) {
      // no opposite charge muon found, skip event
      return;
    }
  }

    bmmgRootTree_->mu1Pt_ = mu1.pt();
    bmmgRootTree_->mu1Eta_ = mu1.eta();
    bmmgRootTree_->mu1Phi_ = mu1.phi();
    bmmgRootTree_->mu1Charge_ = mu1.charge();

    bmmgRootTree_->mu2Pt_ = mu2.pt();
    bmmgRootTree_->mu2Eta_ = mu2.eta();
    bmmgRootTree_->mu2Phi_ = mu2.phi();
    bmmgRootTree_->mu2Charge_ = mu2.charge();

    // dimuon variables
    reco::Candidate::LorentzVector dimuonP4 = mu1.p4() + mu2.p4();
    bmmgRootTree_->dimuonPt_ = dimuonP4.Pt();
    bmmgRootTree_->dimuonEta_ = dimuonP4.Eta();
    bmmgRootTree_->dimuonPhi_ = dimuonP4.Phi();
    bmmgRootTree_->dimuonMass_ = dimuonP4.M();

  // select the photon

  // compute distance from deltaR peak between dimuon and photons
  float deltaRpeak = 0.25;
  vector<float> dimuonPhotonDeltaRs;
  for (auto pho : patPhotonsFull)
  {
    float dR = deltaR(dimuonP4.Eta(), dimuonP4.Phi(), pho.eta(), pho.phi());
    dimuonPhotonDeltaRs.push_back(abs(dR - deltaRpeak));
  }

  // choose photon with the most likely deltaR to the dimuon system
  vector<size_t> photonIndicesSortedByDeltaR(patPhotonsFull.size());
  iota(photonIndicesSortedByDeltaR.begin(), photonIndicesSortedByDeltaR.end(), 0);
  sort(photonIndicesSortedByDeltaR.begin(), photonIndicesSortedByDeltaR.end(),
       [&dimuonPhotonDeltaRs](size_t i1, size_t i2) { return dimuonPhotonDeltaRs[i1] < dimuonPhotonDeltaRs[i2]; });



  pat::Photon pho;

  pho = patPhotonsFull[photonIndicesSortedByDeltaR[0]];
  bmmgRootTree_->phoPt_ = pho.pt();
  bmmgRootTree_->phoEta_ = pho.eta();
  bmmgRootTree_->phoPhi_ = pho.phi();
  bmmgRootTree_->phoMVAScore_ = pho.userFloat("PhotonMVAEstimatorRunIIIWinter22v1Values");
  bmmgRootTree_->phoMVAID_ = pho.photonID("mvaPhoID-RunIIIWinter22-v1-wp90");

  bmmgRootTree_->dimuonPhotonDeltaR_ = deltaR(dimuonP4.Eta(), dimuonP4.Phi(), pho.eta(), pho.phi());

  // primary vertex selection
  //

  reco::TrackRef mu1Ref = mu1.track();
  if (!mu1Ref) return;
  reco::TrackRef mu2Ref = mu2.track();
  if (!mu2Ref) return;

  std::vector<reco::TransientTrack> muonTTs;
      
  muonTTs.push_back(trackBuilder.build(mu1Ref));
  muonTTs.push_back(trackBuilder.build(mu2Ref));
  KalmanVertexFitter kvf(true);

  reco::Vertex SVmm(TransientVertex(kvf.vertex(muonTTs)));

  // kinematic variables with a 4 momenta sum
  //
  reco::Candidate::LorentzVector p4sum = mu1.p4() + mu2.p4() + pho.p4();
  math::XYZVectorD p3sum(p4sum.px(), p4sum.py(), p4sum.pz());

  // compute pca distances for every primary vertex
  vector<float> pcaDist;
  for (auto pv : patVertices)
  {
    math::XYZPoint pca = RadiativeAnalysisAOD::pca(pv.position(), SVmm.position(), p3sum);
    pcaDist.push_back((pca - pv.position()).R());
  }

  // sort pv indeces by pca distance
  vector<size_t> pvIndicesSortedByPCADist(patVertices.size());
  iota(pvIndicesSortedByPCADist.begin(), pvIndicesSortedByPCADist.end(), 0);
  sort(pvIndicesSortedByPCADist.begin(), pvIndicesSortedByPCADist.end(),
       [&pcaDist](size_t i1, size_t i2) { return pcaDist[i1] < pcaDist[i2]; });

  // select the primary vertex with the closest pca
  reco::Vertex PV = patVertices[pvIndicesSortedByPCADist[0]];


  // check selected vs gen matched objects
  double dR_mu11 = reco::deltaR(mu1, patMuons[0]);
  double dR_mu12 = reco::deltaR(mu1, patMuons[1]);
  double dR_mu21 = reco::deltaR(mu2, patMuons[0]);
  double dR_mu22 = reco::deltaR(mu2, patMuons[1]);
  double dR_pho = reco::deltaR(pho, patPhotons[0]);
  double distPV = sqrt(pow(PV.position().x() - recoPV[0].x(), 2) + pow(PV.position().y() - recoPV[0].y(), 2) + pow(PV.position().z() - recoPV[0].z(), 2));

  if( (dR_mu11 < 1e-6 && dR_mu22 < 1e-6) || (dR_mu12 < 1e-6 && dR_mu21 < 1e-6) )
  {
    bmmgRootTree_->muonMatch_ = 1;
  }
  else
  {
    bmmgRootTree_->muonMatch_ = 0;
  }

  if(dR_pho < 1e-6)
  {
    bmmgRootTree_->photonMatch_ = 1;
  }
  else
  {
    bmmgRootTree_->photonMatch_ = 0;
  }

  if(distPV < 1e-6)
  {
    bmmgRootTree_->pvMatch_ = 1;
  }
  else
  {
    bmmgRootTree_->pvMatch_ = 0;
  }



  math::XYZVectorD pv2sv = SVmm.position() - PV.position();

  bmmgRootTree_->invMass_p4sum_ = p4sum.mass();

  // pointing angle
  bmmgRootTree_->pointingAngle_p4sum_ = TrainingVariables::pointingAngle(pv2sv, p3sum);
  bmmgRootTree_->pointingAngleXY_p4sum_ = TrainingVariables::pointingAngle(pv2sv, p3sum, true);

  // impact parameter
  bmmgRootTree_->impactParameter_p4sum_ = TrainingVariables::impactParameter(PV.position(), SVmm.position(), p3sum);

  // flight length
  VertexDistance3D distance3D;
  auto flightDistance = distance3D.distance(PV, SVmm);
  bmmgRootTree_->flightLength_p4sum_ = flightDistance.value();
  bmmgRootTree_->flightLengthError_p4sum_ = flightDistance.error();

  // isolation
  bmmgRootTree_->isolation_p4sum_ = TrainingVariables::isolation(p4sum, mu1, mu2, patPackedCandidates, pvIndicesSortedByPCADist[0], 0.7, 0.95);

  bmmgRootTree_->mumuChi2_ = SVmm.chi2();
  bmmgRootTree_->mumuNdof_ = SVmm.ndof();

  // ct variables
  double Bdmass = 5.279;
  double dx = SVmm.position().x() - PV.position().x();
  double dy = SVmm.position().y() - PV.position().y();
  double dz = SVmm.position().z() - PV.position().z();
  double l3D = sqrt(dx*dx + dy*dy + dz*dz);
  double ct_p4sum = (l3D * Bdmass) / p4sum.P();
  bmmgRootTree_->ct_p4sum_ = ct_p4sum;
  double l2D = sqrt(dx*dx + dy*dy);
  double ct2D_p4sum = (l2D * Bdmass) / p4sum.Pt();
  bmmgRootTree_->ct2D_p4sum_ = ct2D_p4sum;


  ////////////////
  //
  // kinematc fit of 2 muons and the photon
  //

  // create muon kinematic particles
  //
  vector<pat::Muon> muons;
  muons.push_back(mu1);
  muons.push_back(mu2);
  vector<RefCountedKinematicParticle> muonKinematicParticles;
  for(pat::Muon mu : muons)
  {
    reco::TrackRef muTrack = mu.track();
    if(!muTrack) continue;
    reco::TransientTrack muonTT = reco::TransientTrack(muTrack, &field);

    const ParticleMass muon_mass(0.105658);
    float muon_sigma = 1E-6;

    KinematicParticleFactoryFromTransientTrack pFactory;
    muonKinematicParticles.push_back(pFactory.particle(muonTT, muon_mass, float(0), float(0), muon_sigma));
  }

  // create photon kinematic particle
  //
  RefCountedKinematicParticle photonKinematicParticle;
  reco::Photon recoPho = reco::Photon(pho);
  reco::Photon* recoPhoPtr = new reco::Photon(recoPho);
  GlobalPoint vtx(PV.position().x(), PV.position().y(), PV.position().z());
  GlobalVector p3(pho.px(), pho.py(), pho.pz());
  TrackCharge ch = 0;

  const ParticleMass photon_mass(0.);
  float photon_sigma = 1E-6;

  FreeTrajectoryState fts(vtx, p3, ch, &field);

  // TMatrixD cov(lazyTools.covariancesXYZ(*pho.superCluster()));
  TMatrixD cov(4,4);

  for(int i = 0; i < cov.GetNrows(); i++)
  {
    for(int j = 0; j < cov.GetNcols(); j++)
    {
      if (i != j) cov(i, j) = 0; // off-diagonal elements are set to zero
    }
  }
  cov(0,0) = 1; // E
  cov(1,1) = 4;
  cov(2,2) = 4;
  cov(3,3) = 4;

  TMatrixD* covPtr(new TMatrixD(cov));
  
  AlgebraicSymMatrix66 photonCov{ROOT::Math::SMatrixIdentity()};
  AlgebraicVector6 diagonal(1e6, 1e6, 1e6, 1e6, 1e6, 1e6);
  photonCov.SetDiagonal(diagonal);

  CartesianTrajectoryError photonErr(photonCov);
  fts.setCartesianError(photonErr);

  reco::TransientTrack phoTT = trackBuilder.build(fts);
  KinematicParticleFactoryFromTransientTrack pFactory;
  photonKinematicParticle = pFactory.particle(phoTT, photon_mass, float(0), float(0), photon_sigma, recoPhoPtr, covPtr);

  // do the kinematic fit
  //

  for(int i = 0; i < 1; i++) // just to allow 'continue' statements
  {
    if(muonKinematicParticles.size() < 2) continue;

    RefCountedKinematicParticle mu1KP = muonKinematicParticles.at(0);
    RefCountedKinematicParticle mu2KP = muonKinematicParticles.at(1);
    RefCountedKinematicParticle phoKP = photonKinematicParticle;

    std::vector<RefCountedKinematicParticle> allParticles;
    allParticles.push_back(mu1KP);
    allParticles.push_back(mu2KP);
    allParticles.push_back(phoKP);


    KinematicParticleVertexFitter fitter;
    cout << "Fitting" << endl;
    RefCountedKinematicTree vertexFitTree = fitter.fit(allParticles);

    if (!vertexFitTree->isValid()) continue;
    // get the fitted particle and vertex
    vertexFitTree->movePointerToTheTop();
    RefCountedKinematicParticle fitParticle = vertexFitTree->currentParticle();
    RefCountedKinematicVertex fitVertex = vertexFitTree->currentDecayVertex();
    if (!fitVertex->vertexIsValid()) continue;


    /////////////////////
    // try global fit
    /////////////////////
    vector<RefCountedKinematicParticle> allParticlesGlobal;
    vertexFitTree->movePointerToTheTop();
    vertexFitTree->movePointerToTheFirstChild();
    RefCountedKinematicParticle mu1Global = vertexFitTree->currentParticle();
    FreeTrajectoryState fts0(mu1Global->currentState().globalPosition(), mu1Global->currentState().globalMomentum(), mu1Global->currentState().particleCharge(), &field);
    AlgebraicSymMatrix66 muonCov;
    AlgebraicSymMatrix77 muonCov77 = mu1Global->currentState().kinematicParametersError().matrix();
    for (int i = 0; i < 6; i++)
    {
      for (int j = 0; j < 6; j++)
      {
        muonCov(i, j) = muonCov77(i, j);
      }
    }
    CartesianTrajectoryError muonErr(muonCov);
    fts0.setCartesianError(muonErr);
    reco::TransientTrack muonTTGlobal = trackBuilder.build(fts0);
    float sigma = 0.001;
    mu1Global = pFactory.particle(muonTTGlobal, mu1Global->currentState().mass(), float(0), float(0), sigma);
    allParticlesGlobal.push_back(mu1Global);

    vertexFitTree->movePointerToTheNextChild();
    RefCountedKinematicParticle mu2Global = vertexFitTree->currentParticle();
    FreeTrajectoryState fts2(mu2Global->currentState().globalPosition(), mu2Global->currentState().globalMomentum(), mu2Global->currentState().particleCharge(), &field);
    AlgebraicSymMatrix66 muonCov2;
    AlgebraicSymMatrix77 muonCov77_2 = mu2Global->currentState().kinematicParametersError().matrix();
    for (int i = 0; i < 6; i++)
    {
      for (int j = 0; j < 6; j++)
      {
        muonCov2(i, j) = muonCov77_2(i, j);
      }
    }
    CartesianTrajectoryError muonErr2(muonCov2);
    fts2.setCartesianError(muonErr2);
    reco::TransientTrack muonTTGlobal2 = trackBuilder.build(fts2);
    mu2Global = pFactory.particle(muonTTGlobal2, mu2Global->currentState().mass(), float(0), float(0), sigma);
    allParticlesGlobal.push_back(mu2Global);

    vertexFitTree->movePointerToTheNextChild();
    RefCountedKinematicParticle phoGlobal = vertexFitTree->currentParticle();
    FreeTrajectoryState fts3(phoGlobal->currentState().globalPosition(), phoGlobal->currentState().globalMomentum(), phoGlobal->currentState().particleCharge(), &field);
    AlgebraicSymMatrix77 photonCov77 = phoGlobal->currentState().kinematicParametersError().matrix();
    for (int i = 0; i < 6; i++)
    {
      for (int j = 0; j < 6; j++)
      {
        photonCov(i, j) = photonCov77(i, j);
      }
    }
    photonErr = CartesianTrajectoryError(photonCov);
    fts3.setCartesianError(photonErr);
    reco::TransientTrack phoTTGlobal = trackBuilder.build(fts3);
    float sigma3 = 0.001;
    phoGlobal = pFactory.particle(phoTTGlobal, phoGlobal->currentState().mass(), float(0), float(0), sigma3);

    allParticlesGlobal.push_back(phoGlobal);

    vertexFitTree->movePointerToTheTop();

    // create the constraint
    
    MultiTrackKinematicConstraint* multiPointingConstraint = new MultiTrackPointingKinematicConstraint(vtx);
    KinematicConstrainedVertexFitter constrainedFitter;
    RefCountedKinematicTree vertexFitTreeGlobal = constrainedFitter.fit(allParticlesGlobal, multiPointingConstraint);
    if (!vertexFitTreeGlobal->isValid()) continue;
    // get the fitted particle and vertex
    vertexFitTreeGlobal->movePointerToTheTop();
    RefCountedKinematicParticle fitParticleGlobal = vertexFitTreeGlobal->currentParticle();
    RefCountedKinematicVertex fitVertexGlobal = vertexFitTreeGlobal->currentDecayVertex();
    if (!fitVertexGlobal->vertexIsValid()) continue;

    // fill the variables
    //
    // invariant mass
    bmmgRootTree_->invMass_kinFit_ = fitParticleGlobal->currentState().mass();

    // pointing angle
    math::XYZVectorD p3KinFit(fitParticleGlobal->currentState().globalMomentum().x(),
                           fitParticleGlobal->currentState().globalMomentum().y(),
                           fitParticleGlobal->currentState().globalMomentum().z());
    math::XYZPoint svKinFit(fitVertexGlobal->position().x(),
                              fitVertexGlobal->position().y(),
                              fitVertexGlobal->position().z());
    math::XYZVectorD pv2svKinFit = svKinFit - PV.position();
    bmmgRootTree_->pointingAngle_kinFit_ = TrainingVariables::pointingAngle(pv2svKinFit, p3KinFit);
    bmmgRootTree_->pointingAngleXY_kinFit_ = TrainingVariables::pointingAngle(pv2svKinFit, p3KinFit, true);

    // impact parameter
    bmmgRootTree_->impactParameter_kinFit_ = TrainingVariables::impactParameter(PV.position(), svKinFit, p3KinFit);

    // flight length
    VertexDistance3D distance3DKinFit;
    auto flightDistanceKinFit = distance3DKinFit.distance(PV, fitVertexGlobal->vertexState());
    bmmgRootTree_->flightLength_kinFit_ = flightDistanceKinFit.value();
    bmmgRootTree_->flightLengthError_kinFit_ = flightDistanceKinFit.error();

    // isolation
    reco::Candidate::LorentzVector p4KinFit(fitParticleGlobal->currentState().globalMomentum().x(),
                                        fitParticleGlobal->currentState().globalMomentum().y(),
                                        fitParticleGlobal->currentState().globalMomentum().z(),
                                        fitParticleGlobal->currentState().kinematicParameters().energy());
    bmmgRootTree_->isolation_kinFit_ = TrainingVariables::isolation(p4KinFit, mu1, mu2, patPackedCandidates, pvIndicesSortedByPCADist[0], 0.7, 0.95);

    // chi2 and ndof
    bmmgRootTree_->chi2_kinFit_ = fitVertexGlobal->chiSquared();
    bmmgRootTree_->ndof_kinFit_ = fitVertexGlobal->degreesOfFreedom();

    delete multiPointingConstraint;
    delete recoPhoPtr;
    delete covPtr;


  }  // end of the kinematic fit


  bmmgRootTree_->fill();
  cout <<"*** Analyze event: " << ev.id() <<" analysed event count:" << ++theEventCount << endl;
}

DEFINE_FWK_MODULE(RadiativeAnalysisAOD);

