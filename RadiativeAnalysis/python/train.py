import numpy as np
import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns
import uproot as up
import xgboost as xgb
import sklearn
from sklearn.metrics import roc_curve, auc, accuracy_score
from datetime import datetime
from scipy.stats import chi2


plt.rcParams.update({'font.size': 16})


signalPath = "../test/ntuple.root"
backgroundPath = "/eos/user/s/sslawins/mini-13-01-26/ParkingDoubleMuonLowMass0/E2/260115_150740/0000/ntuple_E2.root"
output = "training_plots"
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
# bDf = bDf.query("(invMass_p4sum > 4.6 and invMass_p4sum < 5.1) or (invMass_p4sum > 5.5 and invMass_p4sum < 5.9)")
bDf = bDf.query("invMass_p4sum > 5.1 and invMass_p4sum < 5.5")
sDf = sDf.query("invMass_p4sum > 5.1 and invMass_p4sum < 5.5")


# add chi2 probability
sDf["chi2Prob_p4sum"] = 1 - chi2.cdf(sDf["mumuChi2"], sDf["mumuNdof"])
bDf["chi2Prob_p4sum"] = 1 - chi2.cdf(bDf["mumuChi2"], bDf["mumuNdof"])
sDf["chi2Prob_kinFit"] = 1 - chi2.cdf(sDf["chi2_kinFit"], sDf["ndof_kinFit"])
bDf["chi2Prob_kinFit"] = 1 - chi2.cdf(bDf["chi2_kinFit"], bDf["ndof_kinFit"])

# chi2 probability cut
sDf = sDf.query("chi2Prob_p4sum > 0.1")
bDf = bDf.query("chi2Prob_p4sum > 0.1")

# add flight length significance and chi2/ndof

sDf["flightLengthSig_p4sum"] = sDf["flightLength_p4sum"]/sDf["flightLengthError_p4sum"]
bDf["flightLengthSig_p4sum"] = bDf["flightLength_p4sum"]/bDf["flightLengthError_p4sum"]
sDf["flightLengthSig_kinFit"] = sDf["flightLength_kinFit"]/sDf["flightLengthError_kinFit"]
bDf["flightLengthSig_kinFit"] = bDf["flightLength_kinFit"]/bDf["flightLengthError_kinFit"]

sDf["chi2byNdof_p4sum"] = sDf["mumuChi2"]/sDf["mumuNdof"]
bDf["chi2byNdof_p4sum"] = bDf["mumuChi2"]/bDf["mumuNdof"]
sDf["chi2byNdof_kinFit"] = sDf["chi2_kinFit"]/sDf["ndof_kinFit"]
bDf["chi2byNdof_kinFit"] = bDf["chi2_kinFit"]/bDf["ndof_kinFit"]

cuts = {
    "flightLength_p4sum": [0, 20],
    "flightLengthSig_p4sum": [0, 100],
    "impactParameter_p4sum": [0, 10],
    "pointingAngle_p4sum": [0, 3.14],
    "pointingAngleXY_p4sum": [0, 3.14],
    "isolation_p4sum": [0, 1],
    "chi2byNdof_p4sum": [0, 100],
}

for var, (low, high) in cuts.items():
    sDf = sDf.query(f"{var} >= {low} and {var} <= {high}")
    bDf = bDf.query(f"{var} >= {low} and {var} <= {high}")

# balance signal and background for training
min_size = min(sDf.shape[0], bDf.shape[0])
sDf = sDf.sample(n=min_size, random_state=42)
bDf = bDf.sample(n=min_size, random_state=42)

print("signal examples: ", sDf.shape[0])
print("background examples: ", bDf.shape[0])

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

fit = '_p4sum'
columns = [col + fit for col in columns]
print(columns)

# merge signal and background dataframes
df_mc = pd.concat([sDf, bDf], ignore_index=True)

# train test split
df_train, df_test, y_train, y_test = sklearn.model_selection.train_test_split(df_mc[columns], df_mc['label'], 
                                                                            train_size=0.7, random_state=datetime.now().microsecond)

# Model training and application

#common configuration parameters
xgb_params = {'objective': 'binary:logistic', 
              'tree_method': 'hist',
              'n_jobs': 3,
              'random_state': datetime.now().microsecond}

#Simple model
#hyperparams = {'max_depth': 2,
 #              'learning_rate': 0.01,
  #             'n_estimators': 25,
   #            'subsample': 0.7,
    #           'colsample_bytree': 0.6}

#optimized
hyperparams = {'max_depth': 5,
               'learning_rate': 0.1,
               'n_estimators': 500,
               'min_child_weight': 3,
               'subsample': 0.8,
               'colsample_bytree': 0.8,
               'lambda': 10.0,
               'early_stopping_rounds': 5,
               'eval_metric': ['error', 'auc', 'logloss']}

#Overtrained
#hyperparams = {'max_depth': 13,
  #              'learning_rate': 0.0982,
   #            'n_estimators': 181,
    #           'gamma': 0.4467,
     #          'min_child_weight': 5.75,
      #         'subsample': 0.74,
       #        'colsample_bytree': 0.57}

mmparams = {
    'colsample_bytree': 1.0,
    'eval_metric': 'auc',
    # 'scale_pos_weight': 0.894066298970071,
    'min_child_weight': 1e-5,
    'subsample': 0.6,
    'eta': 0.6,
    'objective': 'binary:logistic',
    'alpha': 8.0,
    'max_depth': 10,
    'gamma': 2.0,
    'lambda': 1.0
}


params = {**xgb_params, **hyperparams}
# params = {**mmparams}

# max_depth = Maximum depth of a tree
# learning_rate = Shrinks the feature weights to make the boosting process more conservative
# min_child_weight = minimum sample size in a node
# gamma = Minimum loss reduction required to make a further partition on a leaf node of the tree


#initialize a the model
simple_model = xgb.XGBClassifier(**params)

#train the model
simple_model.fit(df_train[columns], y_train, eval_set=[(df_train[columns], y_train), (df_test[columns], y_test)], verbose=10)

history = simple_model.evals_result()



def plot_history(history, metric, output_dir=output):
    train_history = history['validation_0']
    test_history = history['validation_1']
    fig, axes = plt.subplots(1, 2, figsize=(10, 5))

    axes[0].plot(train_history[metric], label='train')
    axes[0].plot(test_history[metric], label='test')
    axes[0].set_title(metric)
    axes[0].legend()

    axes[1].plot(train_history[metric], label='train')
    axes[1].plot(test_history[metric], label='test')
    axes[1].set_title(metric)
    axes[1].legend()
    axes[1].set_yscale('log')

    fig.tight_layout()
    plt.savefig(f'{output_dir}/history.png')

plot_history(history, 'logloss', output_dir=output)



#apply the model on the test set
y_test_pred = simple_model.predict(df_test[columns], output_margin=True)
y_test_pred_proba = simple_model.predict_proba(df_test[columns])

y_train_pred = simple_model.predict(df_train[columns], output_margin=True)

#print("Score: \n", y_test_pred, "\n")
print("Probability [Bkg, Sig]: \n", np.around(y_test_pred_proba,3))
print("Expected: \n",  y_test)

# feature importance plotting
def plot_feature_imp(model, imp_type=None):
 
    # Booster is the model of xgboost that contains low level routines for training, prediction and evaluation
    # https://xgboost.readthedocs.io/en/stable/python/python_api.html
    feat_imp = pd.Series(model.get_booster().get_score(importance_type=imp_type))
    #print(feat_imp)
    feat_imp = feat_imp * 1. / feat_imp.sum()
        
    plt.subplots(figsize=(10, 6))
    plt.ylabel(f'Relative {imp_type}', fontsize=16)
    feat_imp.plot(kind='bar', fontsize=16)
    plt.tight_layout()
    plt.savefig(f'{output}/feature_importance_{imp_type}.png')

# plot bdt scores

def plot_output_train_test(model, X_train, y_train, X_test, y_test, features, density=True, alpha=0.5):
    y_train_pred = model.predict_proba(X_train)[:, 1]
    y_test_pred = model.predict_proba(X_test)[:, 1]

    plt.figure(figsize=(10, 6))
    plt.hist(y_train_pred[y_train == 1], bins=50, density=density, alpha=alpha, label='Signal Train', color='b', histtype='stepfilled')
    plt.hist(y_train_pred[y_train == 0], bins=50, density=density, alpha=alpha, label='Background Train', color='r', histtype='stepfilled')
    hist, bins = np.histogram(y_test_pred[y_test == 1], bins=50, density=density)
    plt.scatter(0.5 * (bins[1:] + bins[:-1]), hist, color='b', marker='o', label='Signal Test', s=20)
    hist, bins = np.histogram(y_test_pred[y_test == 0], bins=50, density=density)
    plt.scatter(0.5 * (bins[1:] + bins[:-1]), hist, color='r', marker='o', label='Background Test', s=20)
    plt.xlabel('BDT Output Score')
    plt.ylabel('Density' if density else 'Counts')
    plt.title('BDT Output Score Distribution')
    plt.legend()
    plt.grid(True)
    plt.savefig(f'{output}/bdt_output_train_test.png')
    plt.close()
            
plot_output_train_test(simple_model, df_train, y_train, df_test, y_test, columns, density=True, alpha=0.5)

# ROC curve plotting
def plot_roc_curve(model, df_train, y_train, df_test, y_test, output_path):
    y_train_pred = model.predict_proba(df_train)[:, 1]
    y_test_pred = model.predict_proba(df_test)[:, 1]

    fpr_train, tpr_train, _ = roc_curve(y_train, y_train_pred)
    fpr_test, tpr_test, _ = roc_curve(y_test, y_test_pred)

    auc_train = auc(fpr_train, tpr_train)
    auc_test = auc(fpr_test, tpr_test)

    plt.figure(figsize=(10, 6))
    plt.plot(fpr_train, tpr_train, label=f'Train ROC curve (AUC = {auc_train:.3f})', color='blue')
    plt.plot(fpr_test, tpr_test, label=f'Test ROC curve (AUC = {auc_test:.3f})', color='orange')
    plt.xlim([0.0, 1.0])
    plt.ylim([0.0, 1.05])
    plt.xlabel('False Positive Rate')
    plt.ylabel('True Positive Rate')
    plt.title('Receiver Operating Characteristic (ROC) Curve')
    plt.legend(loc='lower right')
    plt.grid(True)
    plt.savefig(output_path)
    plt.close()

plot_roc_curve(simple_model, df_train, y_train, df_test, y_test, f'{output}/roc_curve.png')
   

plot_feature_imp(simple_model, imp_type='gain')