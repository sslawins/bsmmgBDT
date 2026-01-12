#ifndef TRAININGVARIABLES_H
#define TRAININGVARIABLES_H

#include "TMath.h"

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


}




#endif