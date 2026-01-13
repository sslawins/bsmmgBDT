import CRABClient
from CRABClient.UserUtilities import config
from CRABAPI.RawCommand import crabCommand


config = config()

config.General.requestName = 'BsToMuMuGamma_analysis'
config.General.workArea = 'crab_projects'
config.General.transferOutputs = True

config.JobType.pluginName = 'Analysis'
config.JobType.psetName = '../test/makeTree_miniaod.py'
config.JobType.outputFiles = ['ntuple.root']
config.JobType.maxMemoryMB = 2500

# config.Data.userInputFiles = open("fileList.txt").readlines()
config.Data.inputDataset = '/ParkingDoubleMuonLowMass0/Run2022C-10Dec2022-v2/MINIAOD'
config.Data.splitting = 'Automatic'
# config.Data.unitsPerJob = 50
config.Data.publication = False
config.Data.outputDatasetTag = 'ParkingDoubleMuonLowMass0_Run2022C-10Dec2022-v2'
# config.Data.outputPrimaryDataset = 'BsToMuMuGamma_analysis'
config.Data.partialDataset = True
config.Data.lumiMask = '/eos/user/c/cmsdqm/www/CAF/certification/Collisions22/Cert_Collisions2022_eraC_355862_357482_Golden.json'


config.Site.storageSite = 'T3_CH_CERNBOX'
# config.Site.whitelist = ['T2_FI_HIP']
config.Data.outLFNDirBase = '/store/user/sslawins/mini-13-01-26'

datasets = [
    '/ParkingDoubleMuonLowMass0/Run2022C-PromptReco-v1/MINIAOD',
    '/ParkingDoubleMuonLowMass0/Run2022D-PromptReco-v1/MINIAOD',
    '/ParkingDoubleMuonLowMass0/Run2022E-PromptReco-v1/MINIAOD',
    '/ParkingDoubleMuonLowMass0/Run2022F-PromptReco-v1/MINIAOD',
    '/ParkingDoubleMuonLowMass0/Run2022G-PromptReco-v1/MINIAOD'
]

sites = [
    'T2_US_UCSD',
    'T1_DE_KIT',
    'T2_US_Vanderbilt',
    'T2_US_Nebraska',
    'T2_US_Nebraska'
]

for i in range(len(datasets)):
    shortname = datasets[i].split('/')[2] + '_' + datasets[i].split('/')[1]
    config.Data.inputDataset = datasets[i]
    config.Site.whitelist = [sites[i]]
    config.General.requestName = shortname + '_bsmmg'
    config.Data.outputDatasetTag = shortname
    try:
        crabCommand('submit', config = config)
    except Exception as e:
        print('Failed to submit CRAB job for dataset %s' % (datasets[i]))
        print(e)
