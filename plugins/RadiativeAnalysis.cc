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

#include "TH1D.h"
#include "TH2D.h"
#include "TProfile.h"
#include "TFile.h"
#include "TMath.h"
#include "TLorentzVector.h"

#include <sstream>
#include <iomanip> 
#include <utility>
#include <numeric>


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


};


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
  ebRecHitsToken_ = consumes<EcalRecHitCollection>(edm::InputTag("reducedEBRecHits"));
  eeRecHitsToken_ = consumes<EcalRecHitCollection>(edm::InputTag("reducedEERecHits"));
  esGetTokens = make_unique<EcalClusterLazyToolsBase::ESGetTokens>(consumesCollector());
}

RadiativeAnalysis::~RadiativeAnalysis()
{
  cout <<" DTOR" << endl;
}


void RadiativeAnalysis::beginJob()
{
  cout << "HERE RadiativeAnalysis::beginJob()" << endl;
}

void RadiativeAnalysis::endJob()
{
  cout << "HERE RadiativeAnalysis::endJob()" << endl;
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
  const TransientTrackBuilder* theB = &es.getData(theTransientTrackBuilderToken);
  auto const& field = es.getData(m_fieldToken);
  EcalClusterLazyTools lazyTools(ev, esGetTokens->get(es), ebRecHitsToken_, eeRecHitsToken_);

  //trigger info
  const edm::TriggerResults & triggerResults = ev.get(theTriggerResultsToken);
  edm::TriggerNames triggerNames = ev.triggerNames(triggerResults);

  bool trigger_bit = false;

  for (unsigned int i = 0; i < triggerResults.size(); i++)
  {
    TString name = triggerNames.triggerName(i);
    if(name.Contains("HLT_DoubleMu4_3_LowMass_v"))
      trigger_bit = triggerResults.accept(i);
  }



  cout <<"*** Analyze event: " << ev.id() <<" analysed event count:" << ++theEventCount << endl;
}

DEFINE_FWK_MODULE(RadiativeAnalysis);

