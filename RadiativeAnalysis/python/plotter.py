import numpy as np
import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns
import uproot as up

# convert (pt, eta, phi) to (x, y, z)
def ptetaphi2xyz(pt, eta, phi):
    px = pt * np.cos(phi)
    py = pt * np.sin(phi)
    pz = pt * np.sinh(eta)
    return [px, py, pz]
def xyz2ptetaphi(x, y, z):
    pt = np.sqrt(x**2 + y**2)
    phi = np.arctan2(y, x)
    eta = 0.5 * np.log((np.sqrt(x**2 + y**2 + z**2) + z) / (np.sqrt(x**2 + y**2 + z**2) - z))
    return [pt, eta, phi]

def deltaR(eta1, phi1, eta2, phi2):
    dphi = np.abs(phi1 - phi2)
    deta = eta1 - eta2
    dphi = np.where(dphi > np.pi, 2 * np.pi - dphi, dphi)
    return np.sqrt(deta**2 + dphi**2)

# set large font size for plots
plt.rcParams.update({'font.size': 16})

signalPath = "../test/ntuple.root"
backgroundPath = "/eos/user/s/sslawins/mini-13-01-26/ParkingDoubleMuonLowMass0/E2/260115_150740/0000/ntuple_E2.root"
output = "plots"
# Limit to first N entries for testing
nEntries = 100000

sFile = up.open(signalPath)
bFile = up.open(backgroundPath)

sTree = sFile["BMMGTree"]
bTree = bFile["BMMGTree"]

sDf = sTree.arrays(library="pd")
bDf = bTree.arrays(library="pd")

print("Bd inv mass mean: ", sDf["invMass_p4sum"].mean())

# apply trigger requirement
# sDf = sDf.query("triggerBit == 1")
# bDf = bDf.query("triggerBit == 1")

# # apply mass window
# bDf = bDf.query("(invMass_p4sum > 4.6 and invMass_p4sum < 5.1) or (invMass_p4sum > 5.5 and invMass_p4sum < 5.9)")
# sDf = sDf.query("invMass_p4sum > 5.1 and invMass_p4sum < 5.5")

bDf = bDf.query("invMass_p4sum > 5.1 and invMass_p4sum < 5.5")
sDf = sDf.query("invMass_p4sum > 5.1 and invMass_p4sum < 5.5")



sDf = sDf.head(nEntries)
bDf = bDf.head(nEntries)

# add flight length significance and chi2/ndof

sDf["flightLengthSig_p4sum"] = sDf["flightLength_p4sum"]/sDf["flightLengthError_p4sum"]
bDf["flightLengthSig_p4sum"] = bDf["flightLength_p4sum"]/bDf["flightLengthError_p4sum"]
sDf["flightLengthSig_kinFit"] = sDf["flightLength_kinFit"]/sDf["flightLengthError_kinFit"]
bDf["flightLengthSig_kinFit"] = bDf["flightLength_kinFit"]/bDf["flightLengthError_kinFit"]

sDf["chi2byNdof_p4sum"] = sDf["mumuChi2"]/sDf["mumuNdof"]
bDf["chi2byNdof_p4sum"] = bDf["mumuChi2"]/bDf["mumuNdof"]
sDf["chi2byNdof_kinFit"] = sDf["chi2_kinFit"]/sDf["ndof_kinFit"]
bDf["chi2byNdof_kinFit"] = bDf["chi2_kinFit"]/bDf["ndof_kinFit"]

# reject events in background where the deltaR between photon and dimuon is larger than 1.0
# for df in [sDf, bDf]:
#     df["mu1Px"], df["mu1Py"], df["mu1Pz"] = ptetaphi2xyz(df["mu1Pt"], df["mu1Eta"], df["mu1Phi"])
#     df["mu2Px"], df["mu2Py"], df["mu2Pz"] = ptetaphi2xyz(df["mu2Pt"], df["mu2Eta"], df["mu2Phi"])
#     df["mumuPx"] = df["mu1Px"] + df["mu2Px"]
#     df["mumuPy"] = df["mu1Py"] + df["mu2Py"]
#     df["mumuPz"] = df["mu1Pz"] + df["mu2Pz"]
#     df["mumuPt"], df["mumuEta"], df["mumuPhi"] = xyz2ptetaphi(df["mumuPx"], df["mumuPy"], df["mumuPz"])
#     df["deltaR_mumu_pho"] = deltaR(df["mumuEta"], df["mumuPhi"], df["phoEta"], df["phoPhi"])

# bDf = bDf.query("deltaR_mumu_pho < 0.6")

print("signal examples: ", sDf.shape[0])
print("background examples: ", bDf.shape[0])

branches = sDf.columns

print("Available branches:", branches)

def plot_variable(sig_df, bkg_df, variable, bins=50, range=None, output_dir="plots"):
    print(f"Plotting variable: {variable}")
    plt.figure(figsize=(10, 6))
    sns.histplot(sig_df, x=variable, stat="probability", binrange=range, bins=bins, label='signal')
    sns.histplot(bkg_df, x=variable, stat="probability", binrange=range, bins=bins, label='background')
    plt.xlabel(variable)
    plt.ylabel('Density')
    plt.title(f'{variable}')
    plt.legend()
    plt.grid(True)
    plt.savefig(f"{output_dir}/{variable}.png")
    plt.close()

# for variable in branches:
#     plot_variable(sDf, bDf, variable, bins=50, output_dir=output)

# define specific plots with custom ranges if needed
plots = {
    "mu1Pt": [0, 30],
    "mu2Pt": [0, 30],
    "phoPt": [0, 30],
    "invMass_p4sum": [4, 7],
    "flightLength_p4sum": [0, 2],
    "flightLengthSig_p4sum": [0, 20],
    "impactParameter_p4sum": [0, 0.1],
    "pointingAngle_p4sum": [0, 3.14],
    "pointingAngleXY_p4sum": [0, 3.14],
    "isolation_p4sum": [0, 1],
    "chi2byNdof_p4sum": [0, 20],
    
    "invMass_kinFit": [4, 7],
    "flightLength_kinFit": [0, 2],
    "flightLengthSig_kinFit": [0, 20],
    "impactParameter_kinFit": [0, 0.01],
    "pointingAngle_kinFit": [0, 3.14],
    "pointingAngleXY_kinFit": [0, 3.14],
    "isolation_kinFit": [0, 1],
    "chi2byNdof_kinFit": [0, 20],
}

for variable, range_vals in plots.items():
    plot_variable(sDf, bDf, variable, bins=50, range=range_vals, output_dir=output)

for variable in branches:
    if variable == "phoMVAScore" or variable == "phoMVAID":
        plot_variable(sDf, sDf, variable, bins=50, output_dir=output)
    elif variable in plots.keys():
        continue
    else:
        plot_variable(sDf, bDf, variable, bins=50, output_dir=output)