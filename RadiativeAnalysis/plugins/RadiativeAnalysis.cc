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

#include "DataFormats/Candidate/interface/Candidate.h"

#include "DataFormats/HepMCCandidate/interface/GenParticle.h"
#include "DataFormats/MuonReco/interface/Muon.h"
#include "DataFormats/EgammaCandidates/interface/Photon.h"
#include "DataFormats/PatCandidates/interface/Photon.h"
#include "DataFormats/EgammaCandidates/interface/Photon.h"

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
class RadiativeAnalysis : public edm::one::EDAnalyzer<> {
public:

  //constructor, function is called when new object is created
  explicit RadiativeAnalysis(const edm::ParameterSet& conf);

  //destructor, function is called when object is destroyed
  ~RadiativeAnalysis();

  //edm filter plugin specific functions
  virtual void beginJob();

  virtual void analyze(const edm::Event&, const edm::EventSetup&);
  virtual void endJob();
  math::XYZPoint pca(math::XYZPoint pv, math::XYZPoint sv, math::XYZVectorD pMuMu);


private:

  edm::ParameterSet theConfig;
  unsigned int theEventCount;

  edm::EDGetTokenT < vector<pat::Muon> > theMuonToken;
  edm::EDGetTokenT < vector<pat::Photon> > thePhotonToken;
  edm::EDGetTokenT < vector<pat::PackedCandidate> > thePackedCandidateToken;
  edm::EDGetTokenT < vector<reco::Vertex> > theVertexToken;
  edm::EDGetTokenT < edm::TriggerResults > theTriggerResultsToken;

  edm::ESGetToken <TransientTrackBuilder, TransientTrackRecord> theTransientTrackBuilderToken;
  edm::EDGetTokenT<EcalRecHitCollection> ebRecHitsToken_;
  edm::EDGetTokenT<EcalRecHitCollection> eeRecHitsToken_;
  edm::ESGetToken<MagneticField, IdealMagneticFieldRecord> m_fieldToken;
  unique_ptr<EcalClusterLazyToolsBase::ESGetTokens> esGetTokens;

  RadiativeRootTree* bmmgRootTree_;
  std::string outputFile_;
};

math::XYZPoint RadiativeAnalysis::pca(math::XYZPoint pv, math::XYZPoint sv, math::XYZVectorD pMuMu){
  //s = (PV - SV) * (pMuMu) / |pMuMu|^2 
  double s = ((pv - sv).Dot(pMuMu)) / pMuMu.Mag2();
  //pca = sv + s*pMuMu
  math::XYZPoint PCA = sv + s*pMuMu;

  return PCA;
}


RadiativeAnalysis::RadiativeAnalysis(const edm::ParameterSet& conf)
  : theConfig(conf), theEventCount(0)
{
  cout <<" CTORXX" << endl;

  theMuonToken = consumes< vector<pat::Muon>  >( edm::InputTag("slimmedMuons"));
  thePhotonToken = consumes< vector<pat::Photon>  >( edm::InputTag("slimmedPhotons"));
  thePackedCandidateToken = consumes< vector<pat::PackedCandidate>  >( edm::InputTag("packedPFCandidates"));
  theVertexToken = consumes< vector<reco::Vertex>  >( edm::InputTag("offlineSlimmedPrimaryVertices"));
  theTriggerResultsToken = consumes<edm::TriggerResults>(edm::InputTag("TriggerResults", "", "HLT"));

  theTransientTrackBuilderToken = esConsumes(edm::ESInputTag("", "TransientTrackBuilder"));
  ebRecHitsToken_ = consumes<EcalRecHitCollection>(edm::InputTag("reducedEgamma", "reducedEBRecHits", "RECO"));
  eeRecHitsToken_ = consumes<EcalRecHitCollection>(edm::InputTag("reducedEgamma", "reducedEERecHits", "RECO"));
  m_fieldToken = esConsumes<MagneticField, IdealMagneticFieldRecord>();
  esGetTokens = make_unique<EcalClusterLazyToolsBase::ESGetTokens>(consumesCollector());

  outputFile_ = theConfig.getUntrackedParameter<std::string>("outputFile");
}

RadiativeAnalysis::~RadiativeAnalysis()
{
  cout <<" DTOR" << endl;
}


void RadiativeAnalysis::beginJob()
{
  cout << "HERE RadiativeAnalysis::beginJob()" << endl;
  bmmgRootTree_ = new RadiativeRootTree();
  bmmgRootTree_->createTree(outputFile_);
}

void RadiativeAnalysis::endJob()
{
  cout << "HERE RadiativeAnalysis::endJob()" << endl;
  bmmgRootTree_->writeFile();
  delete bmmgRootTree_;
}


void RadiativeAnalysis::analyze(
    const edm::Event& ev, const edm::EventSetup& es)
{
  std::cout << " -------------------------------- HERE RadiativeAnalysis::analyze "<< std::endl;

  const std::vector<pat::Muon> & patMuons = ev.get(theMuonToken);
  const std::vector<pat::Photon> & patPhotons = ev.get(thePhotonToken);
  const std::vector<pat::PackedCandidate> & patPackedCandidates = ev.get(thePackedCandidateToken);
  const std::vector<reco::Vertex> & patVertices = ev.get(theVertexToken);

  // vertex fitting
  const TransientTrackBuilder trackBuilder = es.getData(theTransientTrackBuilderToken);
  auto const& field = es.getData(m_fieldToken);
  EcalClusterLazyTools lazyTools(ev, esGetTokens->get(es), ebRecHitsToken_, eeRecHitsToken_);

  //trigger info
  const edm::TriggerResults & triggerResults = ev.get(theTriggerResultsToken);
  edm::TriggerNames triggerNames = ev.triggerNames(triggerResults);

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
  bmmgRootTree_->nPhotons_ = patPhotons.size();
  bmmgRootTree_->nMuons_ = patMuons.size();
  bmmgRootTree_->pileup_ = patVertices.size();

  MuonMVAID muonMVAIDProducer(theConfig);
  vector<float> muonMVAIDs = muonMVAIDProducer.produce(patMuons);
  int nTightMuons = 0;
  for (auto mvaID : muonMVAIDs) {
    if (mvaID > 0.83) nTightMuons++;
  }
  bmmgRootTree_->nTightMuons_ = nTightMuons;

  // sort muon indices by their MVA ID
  // skip events with less than 2 muons
  if (patMuons.size() < 2) return;

  vector<size_t> muonIndicesSortedByMVAID(patMuons.size());
  iota(muonIndicesSortedByMVAID.begin(), muonIndicesSortedByMVAID.end(), 0);
  sort(muonIndicesSortedByMVAID.begin(), muonIndicesSortedByMVAID.end(),
       [&muonMVAIDs](size_t i1, size_t i2) { return muonMVAIDs[i1] > muonMVAIDs[i2]; });

  // select 2 muons with the highest id, that have opposite charge
  pat::Muon mu1;
  pat::Muon mu2;
  
  mu1 = patMuons[muonIndicesSortedByMVAID[0]];
  bmmgRootTree_->mu1MVAID_ = muonMVAIDs[muonIndicesSortedByMVAID[0]];
  for (size_t i = 1; i < muonIndicesSortedByMVAID.size(); ++i) {
    mu2 = patMuons[muonIndicesSortedByMVAID[i]];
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

  // select the photon
  pat::Photon pho;
  if(patPhotons.size() >=1)
  {
    pho = patPhotons[0];
    bmmgRootTree_->phoPt_ = pho.pt();
    bmmgRootTree_->phoEta_ = pho.eta();
    bmmgRootTree_->phoPhi_ = pho.phi();
  }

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

  // compute pca distances for every primary vertex
  vector<float> pcaDist;
  for (auto pv : patVertices)
  {
    math::XYZPoint pca = RadiativeAnalysis::pca(pv.position(), SVmm.position(), (mu1.momentum() + mu2.momentum()));
    pcaDist.push_back((pca - pv.position()).R());
  }

  // sort pv indeces by pca distance
  vector<size_t> pvIndicesSortedByPCADist(patVertices.size());
  iota(pvIndicesSortedByPCADist.begin(), pvIndicesSortedByPCADist.end(), 0);
  sort(pvIndicesSortedByPCADist.begin(), pvIndicesSortedByPCADist.end(),
       [&pcaDist](size_t i1, size_t i2) { return pcaDist[i1] < pcaDist[i2]; });

  // select the primary vertex with the closest pca
  reco::Vertex PV = patVertices[pvIndicesSortedByPCADist[0]];

  if( patPhotons.size() < 1 ) return;

  // kinematic variables with a 4 momenta sum
  //
  reco::Candidate::LorentzVector p4sum = mu1.p4() + mu2.p4() + pho.p4();
  math::XYZVectorD p3sum(p4sum.px(), p4sum.py(), p4sum.pz());
  math::XYZVectorD pv2sv = PV.position() - SVmm.position();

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

/*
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

  if (!vertexFitTree->isValid()) return;
  // get the fitted particle and vertex
  vertexFitTree->movePointerToTheTop();
  RefCountedKinematicParticle fitParticle = vertexFitTree->currentParticle();
  RefCountedKinematicVertex fitVertex = vertexFitTree->currentDecayVertex();
  if (!fitVertex->vertexIsValid()) return;
*/

  bmmgRootTree_->fill();
  cout <<"*** Analyze event: " << ev.id() <<" analysed event count:" << ++theEventCount << endl;
}

DEFINE_FWK_MODULE(RadiativeAnalysis);

