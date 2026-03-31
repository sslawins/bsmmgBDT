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
for f in glob.glob('/eos/user/s/sslawins/downloaded_dataset/BdTo2MuG_SoftQCD_TuneCP5_13p6TeV_pythia8-evtgen/*/*/*/*.root'):
    files.append('file:' + f)

print("Total files found: ", len(files))

process.source = cms.Source('PoolSource', fileNames =cms.untracked.vstring(files) )
# process.source = cms.Source('PoolSource', fileNames =cms.untracked.vstring("file:/eos/user/s/sslawins/data/BdTo2MuG_miniaod.root") )
# process.source = cms.Source('PoolSource', fileNames =cms.untracked.vstring("file:../data/ParkingDoubleMuonLowMass0_Run2022C-10Dec2022-v2_miniaod.root") )
# process.source = cms.Source('PoolSource', fileNames =cms.untracked.vstring("file:../data/Run2022C_ParkingDoubleMuonLowMass0_PromptReco-v1_miniaod.root") )
# process.source = cms.Source("PoolSource", fileNames = cms.untracked.vstring())


process.source.skipEvents = cms.untracked.uint32(0)
process.maxEvents = cms.untracked.PSet( input = cms.untracked.int32(100000))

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


# photon ID
from PhysicsTools.SelectorUtils.tools.vid_id_tools import *
dataFormat = DataFormat.MiniAOD
switchOnVIDPhotonIdProducer(process, dataFormat)
id_modules = ["RecoEgamma.PhotonIdentification.Identification.mvaPhotonID_Winter22_122X_V1_cff"]
id_modules = ["RecoEgamma.PhotonIdentification.Identification.cutBasedPhotonID_RunIIIWinter22_122X_V1_cff"]
for idmod in id_modules:
    setupAllVIDIdsInModule(process,idmod,setupVIDPhotonSelection)


process.analiza= cms.EDAnalyzer("RadiativeAnalysisAOD",
                                outputFile = cms.untracked.string("ntuple_30-03-26.root"),
                                xgboost_models = cms.vstring(),
                                xgboost_variable_names = cms.vstring(),
                                )

xgboost_models = [
    ('Run2022-20231030-1731-Event0', 'run3muonmva'),
]
for entry in xgboost_models:
    process.analiza.xgboost_models.append(entry[0])
    process.analiza.xgboost_variable_names.append(entry[1])


process.MyPath = cms.Path(process.egmPhotonIDSequence*process.analiza)
#process.schedule = cms.Schedule(process.MyPath)

#process.outpath = cms.EndPath(process.out)
print("All files set for analysis.")