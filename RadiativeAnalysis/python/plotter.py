import numpy as np
import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns
import uproot as up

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

# sDf = sDf.head(nEntries)
# bDf = bDf.head(nEntries)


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
    "invMass_kinFit": [4, 7],
    "flightLength_p4sum": [0, 1],
    "impactParameter_p4sum": [0, 0.1],
    "pointingAngle_p4sum": [0, 0.2],
    "isolation_p4sum": [0, 1]
}

for variable, range_vals in plots.items():
    plot_variable(sDf, bDf, variable, bins=50, range=range_vals, output_dir=output)

for variable in branches:
    if variable in plots.keys():
        continue
    else:
        plot_variable(sDf, bDf, variable, bins=50, output_dir=output)