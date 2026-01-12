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


}




#endif