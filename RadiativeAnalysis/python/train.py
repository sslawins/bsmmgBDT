import numpy as np
import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns
import uproot as up
import xgboost as xgb

signalPath = "../test/ntuple_sig.root"
backgroundPath = "/eos/user/s/sslawins/mini-13-01-26/ParkingDoubleMuonLowMass0/E/260113_033344/0000/ntupleE.root"
output = "plots"
# Limit to first N entries for testing
nEntries = 1000

sFile = up.open(signalPath)
bFile = up.open(backgroundPath)

sTree = sFile["BMMGTree"]
bTree = bFile["BMMGTree"]

sDf = sTree.arrays(library="pd")
bDf = bTree.arrays(library="pd")

# apply trigger requirement
sDf = sDf.query("triggerBit == 1")
bDf = bDf.query("triggerBit == 1")

# apply mass window
bDf = bDf.query("(invMass_p4sum > 4.8 and invMass_p4sum < 5.2) or (invMass_p4sum > 5.7 and invMass_p4sum < 6.1)")

print("signal examples: ", sDf.shape[0])
print("background examples: ", bDf.shape[0])

# add flight length significance and chi2/ndof

sDf["flightLengthSig_p4sum"] = sDf["flightLength_p4sum"]/sDf["flightLengthError_p4sum"]
bDf["flightLengthSig_p4sum"] = bDf["flightLength_p4sum"]/bDf["flightLengthError_p4sum"]
sDf["flightLengthSig_kinFit"] = sDf["flightLength_kinFit"]/sDf["flightLengthError_kinFit"]
bDf["flightLengthSig_kinFit"] = bDf["flightLength_kinFit"]/bDf["flightLengthError_kinFit"]

sDf["chi2byNdof_p4sum"] = sDf["mumuChi2"]/sDf["mumuNdof"]
bDf["chi2byNdof_p4sum"] = bDf["mumuChi2"]/bDf["mumuNdof"]
sDf["chi2byNdof_kinFit"] = sDf["chi2_kinFit"]/sDf["ndof_kinFit"]
bDf["chi2byNdof_kinFit"] = bDf["chi2_kinFit"]/bDf["ndof_kinFit"]

# add labels
sDf["label"] = 1
bDf["label"] = 0

#define the training variables
columns = [
    "pointingAngle",
    "pointingAngleXY",
    "impactParameter",
    "isolation",
    "flightLengthSig",
    "chi2byNdof"
]