#ifndef TRAININGVARIABLES_H
#define TRAININGVARIABLES_H

#include "TMath.h"
#include "DataFormats/Math/interface/deltaR.h"

namespace TrainingVariables {

double pointingAngle(math::XYZVectorD v1, math::XYZVectorD v2, bool transverse=false)
{
    if(transverse) {
        v1.SetZ(0);
        v2.SetZ(0);
    }
    double dot = v1.Dot(v2);
    double mag1 = v1.R();
    double mag2 = v2.R();
    if(mag1 == 0 || mag2 == 0) return -1;
    double cosAngle = dot / (mag1 * mag2);
    if(cosAngle > 1.0) cosAngle = 1.0;
    if(cosAngle < -1.0) cosAngle = -1.0;
    return TMath::ACos(cosAngle);
}

double impactParameter(math::XYZPoint pv, math::XYZPoint sv, math::XYZVectorD p3sum)
{
  //s = (PV - SV) * (pMuMu) / |pMuMu|^2 
  double s = ((pv - sv).Dot(p3sum)) / p3sum.Mag2();
  //pca = sv + s*pMuMu
  math::XYZPoint PCA = sv + s*p3sum;
  double ip = (PCA - pv).R();
  return ip;
}

double isolation(const reco::Candidate::LorentzVector& candidateP4,
                 const pat::Muon& mu1,
                 const pat::Muon& mu2,
                 const std::vector<pat::PackedCandidate>& packedCandidates,
                 int pvIndex,
                 double drMax, double ptMin)
{
    double sumPt = 0.0;
    for (const auto& pfc : packedCandidates) {
        double dR = reco::deltaR(candidateP4, pfc.p4());
        double mu1dR = reco::deltaR(mu1.p4(), pfc.p4());
        double mu2dR = reco::deltaR(mu2.p4(), pfc.p4());
        // exclude muon tracks
        if (pfc.fromPV(pvIndex) < 2) continue;
        if (pfc.charge() == 0) continue;
        if (not pfc.hasTrackDetails()) continue;
        if (pfc.pt() < ptMin) continue;
        if (mu1dR < 0.01 || mu2dR < 0.01) continue;
        if (dR > drMax) continue;
        sumPt += pfc.pt();
        
    }
    return candidateP4.pt() / (candidateP4.pt() + sumPt);
}

double isolation(const reco::Candidate::LorentzVector& candidateP4,
                 const reco::Muon& mu1,
                 const reco::Muon& mu2,
                 const std::vector<reco::PFCandidate>& packedCandidates,
                 int pvIndex,
                 double drMax, double ptMin)
{
    double sumPt = 0.0;
    for (const auto& pfc : packedCandidates) {
        double dR = reco::deltaR(candidateP4, pfc.p4());
        double mu1dR = reco::deltaR(mu1.p4(), pfc.p4());
        double mu2dR = reco::deltaR(mu2.p4(), pfc.p4());
        // exclude muon tracks
        if (pfc.charge() == 0) continue;
        if (pfc.pt() < ptMin) continue;
        if (mu1dR < 0.01 || mu2dR < 0.01) continue;
        if (dR > drMax) continue;
        sumPt += pfc.pt();
        
    }
    return candidateP4.pt() / (candidateP4.pt() + sumPt);
}


}




#endif