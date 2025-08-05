#include "EASYTrackingAction.hh"

EASYTrackingAction::EASYTrackingAction(EASYRunAction* runAction) : fRunAction(runAction) {}

void EASYTrackingAction::PreUserTrackingAction(const G4Track* track) {
  if (track->GetDefinition() == G4Gamma::Gamma()) {
    G4double energy = track->GetKineticEnergy();
		G4int parentID = track->GetParentID();

    G4cout << "Gamma trovato! E = " << energy << " keV, ParentID = " << parentID << G4endl;
    if (std::abs(energy - 1173 * keV) <= 0.5 * keV) {
      fRunAction->Count1173();
    } else if (std::abs(energy - 1332 * keV) <= 0.5 * keV) {
      fRunAction->Count1332();
    }
  }
}
