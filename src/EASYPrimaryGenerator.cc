#include "EASYPrimaryGenerator.hh"

EASYPrimaryGenerator::EASYPrimaryGenerator(){

	// One particle generates for an event
	fParticleGun = new G4ParticleGun(1);

	// Particle positions
	G4double x = 0.0 * mm;
	G4double y = -104.5 * mm;
	G4double z = -22.1 * mm;

	G4ThreeVector pos(x, y, z);

	// Particle specific direction
	G4double px = 0.;
	G4double py = 1.;
	G4double pz = 0.;

	G4ThreeVector mom(px, py, pz);

	// Isotropic direction
	//G4ThreeVector isotropicDirection = G4RandomDirection();

	// Generate gamma in the semisphere
	G4double cosTheta = G4UniformRand();        // da 0 a 1 --> angolo θ ∈ [0, π/2]
	G4double sinTheta = std::sqrt(1. - cosTheta * cosTheta);
	G4double phi = 2 * CLHEP::pi * G4UniformRand();  // angolo φ ∈ [0, 2π]

	G4double xdir = sinTheta * std::cos(phi);
	G4double ydir = cosTheta;                      // direzione lungo +Y
	G4double zdir = sinTheta * std::sin(phi);

	G4ThreeVector semiSphereDirection(xdir, ydir, zdir);

	// Particle type
	//G4ParticleTable *particleTable = G4ParticleTable::GetParticleTable();
	//G4ParticleDefinition *particle = particleTable->FindParticle("gamma");

	fParticleGun->SetParticlePosition(pos);
	fParticleGun->SetParticleMomentumDirection(semiSphereDirection);
	//fParticleGun->SetParticleEnergy(1.0 * MeV);
	//fParticleGun->SetParticleDefinition(particle);
}

EASYPrimaryGenerator::~EASYPrimaryGenerator(){
	delete fParticleGun;
}

void EASYPrimaryGenerator::GeneratePrimaries(G4Event *anEvent){

	// Fluorine18
	//G4int Z = 9;
	//G4int A = 18;
	//G4double charge = 0.0 * eplus;
	//G4double energy = 0.0 * keV;


	// Cobalt60
	G4int Z = 27;
	G4int A = 60;
	G4double charge = 0.0 * eplus;
	G4double energy = 0.0 * keV;

	G4ParticleDefinition *ion = G4IonTable::GetIonTable()->GetIon(Z, A, energy);
	fParticleGun->SetParticleDefinition(ion);
	fParticleGun->SetParticleCharge(charge);
	fParticleGun->SetParticleEnergy(energy);


	/*
	// Single gamma emission
	G4ParticleDefinition *gamma = G4ParticleTable::GetParticleTable()->FindParticle("gamma");
	fParticleGun->SetParticleDefinition(gamma);
	fParticleGun->SetParticleCharge(0.0 * eplus); // Set charge to 0
	fParticleGun->SetParticleEnergy(1173 * keV); // Set energy to 1173 keV
	*/

	fParticleGun->GeneratePrimaryVertex(anEvent);
}
