#!/cvmfs/cms.cern.ch/el8_amd64_gcc12/cms/cmssw/CMSSW_14_1_1/external/el8_amd64_gcc12/bin/python3

import FWCore.ParameterSet.Config as cms

import os
import sys
import subprocess
import glob


from Configuration.Eras.Era_Run3_cff import Run3
process = cms.Process("RadiativeAnalysis", Run3)

# MessageLogger & co.
process.load("FWCore.MessageLogger.MessageLogger_cfi")
process.MessageLogger.cerr.FwkReport.reportEvery = cms.untracked.int32(1)
process.MessageLogger.suppressWarning  = cms.untracked.vstring('Geometry','AfterSource','L1T')
process.options = cms.untracked.PSet(wantSummary = cms.untracked.bool(False))
# process.MessageLogger.cerr.threshold = "DEBUG"
# process.MessageLogger.debugModules = ["*"]

files = []
for f in glob.glob('/eos/cms/store/group/phys_bphys/privateMC_ForBsMMGAnalysis/TrackingVertexing/Private_BsToMuMuGamma_MCTunesRun3ECM13p6TeV_09_07_2025/*/*/*/*.root'):
    files.append('file:' + f)

print("Total files found: ", len(files))

# process.source = cms.Source('PoolSource', fileNames =cms.untracked.vstring(files) )
process.source = cms.Source('PoolSource', fileNames =cms.untracked.vstring("file:/eos/user/s/sslawins/CMSSW_14_1_1/src/UserCode/Analysis/test/crab/BsToMuMuGamma_filtered_eb_es_merged.root") )
# process.source = cms.Source('PoolSource', fileNames =cms.untracked.vstring("file:../data/ParkingDoubleMuonLowMass0_Run2022C-10Dec2022-v2_miniaod.root") )
# process.source = cms.Source('PoolSource', fileNames =cms.untracked.vstring("file:../data/Run2022C_ParkingDoubleMuonLowMass0_PromptReco-v1_miniaod.root") )
# process.source = cms.Source("PoolSource", fileNames = cms.untracked.vstring())


process.source.skipEvents = cms.untracked.uint32(0)
process.maxEvents = cms.untracked.PSet( input = cms.untracked.int32(-1))

process.load("TrackingTools/TransientTrack/TransientTrackBuilder_cfi")

process.load('SimGeneral.HepPDTESSource.pythiapdt_cfi')
process.load('Configuration.Geometry.GeometryDB_cff')
process.load('Configuration.StandardSequences.MagneticField_cff')
process.load("Configuration.StandardSequences.Reconstruction_cff")
process.load('Configuration.StandardSequences.EndOfProcess_cff')
process.load('Configuration.StandardSequences.FrontierConditions_GlobalTag_cff')
from Configuration.AlCa.GlobalTag import GlobalTag
process.GlobalTag = GlobalTag(process.GlobalTag, 'auto:run3_mc_FULL', '')
# process.GlobalTag = GlobalTag(process.GlobalTag, 'auto:run3_mc_FULL','')
# process.GlobalTag = GlobalTag(process.GlobalTag, '124X_mcRun3_2022_realistic_v12','')


process.analiza= cms.EDAnalyzer("RadiativeAnalysisAOD",
                                outputFile = cms.untracked.string("ntuple.root"),
                                xgboost_models = cms.vstring(),
                                xgboost_variable_names = cms.vstring(),
                                )

xgboost_models = [
    ('Run2022-20231030-1731-Event0', 'run3muonmva'),
]
for entry in xgboost_models:
    process.analiza.xgboost_models.append(entry[0])
    process.analiza.xgboost_variable_names.append(entry[1])


process.MyPath = cms.Path(process.analiza)
#process.schedule = cms.Schedule(process.MyPath)

#process.outpath = cms.EndPath(process.out)
print("All files set for analysis.")