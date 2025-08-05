#ifndef EASYPHYSICSLIST_HH
#define EASYPHYSICSLIST_HH

#include "G4VModularPhysicsList.hh"
#include "G4EmStandardPhysics.hh"
#include "G4RadioactiveDecayPhysics.hh"
#include "G4DecayPhysics.hh"
#include "G4IonPhysics.hh"
#include "G4EmLivermorePhysics.hh"


class EASYPhysicsList : public G4VModularPhysicsList{
	public:
		EASYPhysicsList();
		~EASYPhysicsList();
};

#endif
