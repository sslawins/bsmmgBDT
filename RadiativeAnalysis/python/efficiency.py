import numpy as np
import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns
import uproot as up



# set large font size for plots
plt.rcParams.update({'font.size': 16})

signalPath = "../test/ntuple_30-03-26.root"
output = "efficiency"
# Limit to first N entries for testing
nEntries = 100000

sFile = up.open(signalPath)

sTree = sFile["BMMGTree"]

sDf = sTree.arrays(library="pd")



sDf = sDf.head(nEntries)




print("signal examples: ", sDf.shape[0])

branches = sDf.columns

print("Available branches:", branches)

def plot_variable(sig_df, variable, bins=50, range=None, output_dir="plots"):
    print(f"Plotting variable: {variable}")
    plt.figure(figsize=(10, 6))
    sns.histplot(sig_df, x=variable, stat="probability", binrange=range, bins=bins, label='signal')
    plt.xlabel(variable)
    plt.ylabel('Density')
    plt.title(f'{variable}')
    plt.legend()
    plt.grid(True)
    plt.savefig(f"{output_dir}/{variable}.png")
    plt.close()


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

for variable in branches:
    plot_variable(sDf, variable, bins=50, output_dir=output)

