#include "EASYRunAction.hh"

EASYRunAction::EASYRunAction() : fCount1173(0), fCount1332(0){

	fAnalysisManager = G4AnalysisManager::Instance();

	// 1D Histogram
	 fAnalysisManager->CreateH1("Edep", "Energy deposit", 500, 0., 3000 * keV);

	// NTuple
	//analysisManager->CreateNtuple("Photons", "Photons");
	//analysisManager->CreateNtupleIColumn("iEvent"); // event number
	//analysisManager->CreateNtupleDColumn("fX"); // photon position x
	//analysisManager->CreateNtupleDColumn("fY");
	//analysisManager->CreateNtupleDColumn("fZ");
	//analysisManager->CreateNtupleDColumn("fGlobalTime"); // total time of event
	//analysisManager->CreateNtupleDColumn("fWlen"); // time of event in local coordinates
	//analysisManager->FinishNtuple(0); // finish the first ntuple
}

EASYRunAction::~EASYRunAction(){}

void EASYRunAction::BeginOfRunAction(const G4Run *run){

	fCount1173 = 0; // reset the counter for 1173 keV gamma
	fCount1332 = 0; // reset the counter for 1332 keV gamma

	G4AnalysisManager *analysisManager = G4AnalysisManager::Instance(); // new instance of analysis manager

	G4int runID = run->GetRunID();

	std::stringstream strRunID; // to convert int to string
	strRunID << runID;

	//analysisManager->OpenFile("output" + strRunID.str() + ".root"); // you have a output file for each run
	analysisManager->OpenFile("../rootfile/60Cotest2.root");

}

void EASYRunAction::EndOfRunAction(const G4Run* run){

	G4AnalysisManager *analysisManager = G4AnalysisManager::Instance(); // new instance of analysis manager

	analysisManager->Write();
	analysisManager->CloseFile();

	G4int runID = run->GetRunID();
	G4cout << "Finished run " << runID << G4endl;
	G4cout << "Numero di gamma a 1173 keV: " << fCount1173 << G4endl;
  G4cout << "Numero di gamma a 1332 keV: " << fCount1332 << G4endl;
}
