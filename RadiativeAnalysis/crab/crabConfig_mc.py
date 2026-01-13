import CRABClient
from CRABClient.UserUtilities import config


config = config()

config.General.requestName = 'BsToMuMuGamma_analysis'
config.General.workArea = 'crab_projects'
config.General.transferOutputs = True

config.JobType.pluginName = 'Analysis'
config.JobType.psetName = '../test/makeTree_aod.py'
config.JobType.outputFiles = ['ntuple.root']
config.JobType.maxMemoryMB = 2500

config.Data.userInputFiles = open("BsToMuMuGammaFileList.txt").readlines()
config.Data.splitting = 'FileBased'
config.Data.unitsPerJob = 100
config.Data.publication = False
config.Data.outputDatasetTag = 'BsToMuMuGamma_analysis'
config.Data.outputPrimaryDataset = 'BsToMuMuGamma_analysis'

config.Site.storageSite = 'T3_CH_CERNBOX'
config.Site.whitelist = ['T2_CH_CERN']
config.Data.outLFNDirBase = '/store/user/sslawins/aod-13-01-26'