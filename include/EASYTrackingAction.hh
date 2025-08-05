#ifndef EASYTrackingAction_hh
#define EASYTrackingAction_hh

#include "G4Gamma.hh"
#include "G4SystemOfUnits.hh"
#include "EASYRunAction.hh"
#include "G4UserTrackingAction.hh"
#include "G4Track.hh"

class EASYTrackingAction : public G4UserTrackingAction {
public:
  EASYTrackingAction(EASYRunAction* runAction);
  virtual void PreUserTrackingAction(const G4Track* track);
private:
  EASYRunAction* fRunAction;
};

#endif
