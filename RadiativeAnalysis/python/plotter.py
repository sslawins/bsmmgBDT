import numpy as np
import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns
import uproot as up

signalPath = "../test/ntuple.root"
output = "plots"
# Limit to first N entries for testing
nEntries = 10000

sFile = up.open(signalPath)

sTree = sFile["BMMGTree"]

sDf = sTree.arrays(library="pd")

branches = sDf.columns

print("Available branches:", branches)

def plot_variable(signal_df, variable, bins=50, range=None, output_dir="plots"):
    print(f"Plotting variable: {variable}")
    plt.figure(figsize=(10, 6))
    sns.histplot(signal_df, x=variable, stat="probability", binrange=range, bins=bins, label='Signal')
    plt.xlabel(variable)
    plt.ylabel('Density')
    plt.title(f'{variable}')
    plt.legend()
    plt.grid(True)
    plt.savefig(f"{output_dir}/{variable}.png")
    plt.close()

for branch in branches:
    plot_variable(sDf.head(nEntries), branch, bins=50, output_dir=output)

# define specific plots with custom ranges if needed
plots = {
    "mu1Pt": [0, 30],
    "mu2Pt": [0, 30],
    "phoPt": [0, 30],
}

for variable, range_vals in plots.items():
    plot_variable(sDf.head(nEntries), variable, bins=50, range=range_vals, output_dir=output)