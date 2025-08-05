#include "EASYDetectorConstruction.hh"

EASYDetectorConstruction::EASYDetectorConstruction(){}

EASYDetectorConstruction::~EASYDetectorConstruction(){}

G4VPhysicalVolume *EASYDetectorConstruction::Construct(){

	// World size
	G4double fWorldSize = 3.0 * m; // 1 meter

	// Aluminum external box dimensions
  G4double box_length = 254*mm;
  G4double box_side = 109*mm;
  G4double box_thickness = 1*mm;

  // Aluminum internal box dimensions
  G4double box_inner_length = box_length - 2*box_thickness;
  G4double box_inner_side = box_side - 2*box_thickness;

  // NaI(Tl) crystal dimensions
  G4double crystal_side = 102*mm;
  G4double crystal_length = 203*mm;

  // Support to the base of the crystal dimensions
  G4double support_side = box_inner_side;
  G4double support_length = 3.4*mm - box_thickness;

  // Reflector external dimensions
  G4double reflector_side = box_inner_side;
  G4double reflector_length = crystal_length;

  // Reflector internal dimensions
  G4double reflector_inner_side = reflector_side - 2*(3.4*mm - box_thickness);
  G4double reflector_inner_length = reflector_length;

  // SiPM dimensions
  G4double SiPM_side = 25*mm;
  G4double SiPM_length = 1.35*mm;

  // Quartz window dimensions
  G4double quartz_side = crystal_side;
  G4double quartz_length = 12.5*mm;

  // Lead brick support dimensions
  G4double xLead = 19.8*cm;
	G4double yLead = 8.8*cm;
	G4double zLead = 5.0*cm;

  // Hole in the lead brick
  G4double xHole = 8.0 * cm;
	G4double yHole = 0.1 * cm;
	G4double zHole = 5.0 * cm;

  // Cylindrical collimator in the lead brick
  G4double rCylinder = 4.5 * mm;
	G4double zCylinder = 5.0 * cm;

  /*
  // 60Co disk support
  G4double rCo60 = 1.5*mm;
  G4double Co60_thickness = 1*mm;
  */

  // Check geometry overlaps
	G4bool checkOverlaps = true;

	// For visualization
	G4VisAttributes* invis = new G4VisAttributes();
	invis->SetVisibility(false);

  // Define materials
  G4NistManager* nist = G4NistManager::Instance();

  G4Material* matPb = nist->FindOrBuildMaterial("G4_Pb");
  G4Material* matAl = nist->FindOrBuildMaterial("G4_Al");
  G4Material* matNaI = nist->FindOrBuildMaterial("G4_SODIUM_IODIDE");
  G4Material* matQuartz = nist->FindOrBuildMaterial("G4_SILICON_DIOXIDE");
  G4Material* matMylar = nist->FindOrBuildMaterial("G4_MYLAR"); // Material of the support to the crystal base (?)
  G4Material* matAir = nist->FindOrBuildMaterial("G4_AIR");

  /*
  // Define the 60Co isotope
  G4Isotope* Co60 = new G4Isotope("Co60", 27, 60, 59.9338222*g/mole);
  G4Element* elCo60 = new G4Element("Cobalt60", "Co60", 1);
  elCo60->AddIsotope(Co60, 100.*perCent);
  G4Material* matCo60 = new G4Material("Co60Material", 8.9*g/cm3, 1);
  matCo60->AddElement(elCo60, 1);
  */

  // Color creation for visualization
  G4Colour myGrey(192./255., 192./255., 192./255., 0.3);
  G4Colour myYellow(1.0, 1.0, 0.0, 0.3);
  G4Colour myCyan(0.5, 0.8, 0.9, 0.3);
  G4Colour myViolet(0.294, 0.0, 0.510, 0.3);
  G4Colour myBlack(0.0, 0.0, 0.0, 0.3);
  G4Colour myBrown(165.0/255.0, 42.0/255.0, 42.0/255.0, 0.3);
  G4Colour myLavander(0.902, 0.902, 0.980, 0.3);
  G4Colour myGreen(0.0, 1.0, 0.0, 0.3);

  /*World definition*/
	G4Box *solidWorld = new G4Box("solidWorld", fWorldSize/2, fWorldSize/2, fWorldSize/2);
	G4LogicalVolume *logicWorld = new G4LogicalVolume(solidWorld, matAir, "logicWorld");
	logicWorld->SetVisAttributes(invis);
	G4VPhysicalVolume *physWorld = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.), logicWorld, "physWorld", 0, false, 0, checkOverlaps);

  /*
  // 60Co SOURCE CONSTRUCTION
  G4Tubs* solidSource = new G4Tubs("Co60Disk", 0., rCo60, Co60_thickness/2, 0., 360.*deg);
  G4LogicalVolume* logicSource = new G4LogicalVolume(solidSource, matCo60, "Co60DiskLV");
  G4ThreeVector sourcePosition(0., -104.5*mm, -22.1*mm);
  new G4PVPlacement(nullptr, sourcePosition, logicSource, "Co60DiskPV", logicWorld, false, 0, checkOverlaps);
  */

	// LEAD BRICK CONSTRUCTION
  // Pb brick with a hole and a cylindrical collimator
	G4Box *solidLead = new G4Box("solidLead", xLead/2, yLead/2, zLead/2);
  G4Box *solidHole = new G4Box("solidHole", xHole/2, yHole/2, zHole/2);
  G4SubtractionSolid* subtraction1 = new G4SubtractionSolid("Subtraction1", solidLead, solidHole); // subraction of the hole from the lead brick
  G4Tubs *solidCylinder = new G4Tubs("solidCylinder", 0., 0.5*rCylinder, 0.5*zCylinder, 0., 360. * deg);
  G4SubtractionSolid* subtraction2 = new G4SubtractionSolid("Subtraction2", subtraction1, solidCylinder); // subraction of the cylindrical collimator from the lead brick

  // Create logical volume and physical volume using the subtracted solid volume
  G4LogicalVolume *logicLead = new G4LogicalVolume(subtraction2, matPb, "logicLead");

  // Define the Pb brick position respet to the detector one
  G4double brick_y = (box_side/2) + (zLead/2);
  G4double brick_position = -22.1*mm; // The center of the Pb brick is at the NaI(Tl) crystal

  // Angle definition to rotate the crystal
  G4RotationMatrix* rot = new G4RotationMatrix();
  rot->rotateX(90.*deg);
  rot->rotateZ(180.*deg);

  G4VPhysicalVolume *physLead = new G4PVPlacement(rot, G4ThreeVector(0., -brick_y, brick_position), logicLead, "physLead", logicWorld, false, 0, checkOverlaps);
  G4VisAttributes *leadVisAtt = new G4VisAttributes(myGrey);
  leadVisAtt->SetForceSolid(true);
  logicLead->SetVisAttributes(leadVisAtt);

  // NaI(Tl) CRYSTAL CONSTRUCTION
  // Create detector components
  G4Box* solidExternalAlBox = new G4Box("ExternalAlBox", box_side/2, box_side/2, box_length/2);
  G4Box* solidInnerAlBox = new G4Box("InnerAlBox", box_inner_side/2, box_inner_side/2, box_inner_length/2);
  G4SubtractionSolid* solidAlBox = new G4SubtractionSolid("AlBox", solidExternalAlBox, solidInnerAlBox);
  G4Box* solidExternalReflector = new G4Box("ExternalReflector", reflector_side/2, reflector_side/2, reflector_length/2);
  G4Box* solidInnerReflector = new G4Box("InnerReflector", reflector_inner_side/2, reflector_inner_side/2, reflector_inner_length/2);
  G4SubtractionSolid* solidReflector = new G4SubtractionSolid("Reflector", solidExternalReflector, solidInnerReflector);
  G4Box* solidCrystal = new G4Box("Crystal", crystal_side/2, crystal_side/2, crystal_length/2);
  G4Box* solidQuartz = new G4Box("Quartz", quartz_side/2, quartz_side/2, quartz_length/2);
  G4Box* solidSiPM = new G4Box("SiPM", SiPM_side/2, SiPM_side/2, SiPM_length/2);
  G4Box* solidSupport = new G4Box("Support", support_side/2, support_side/2, support_length/2);

  // Create logical volumes
  G4LogicalVolume* logicAlBox = new G4LogicalVolume(solidAlBox, matPb, "AlBox");
  G4LogicalVolume* logicReflector = new G4LogicalVolume(solidReflector, matMylar, "Reflector");
  logicCrystal = new G4LogicalVolume(solidCrystal, matNaI, "Crystal");
  G4LogicalVolume* logicQuartz = new G4LogicalVolume(solidQuartz, matQuartz, "Quartz");
  G4LogicalVolume* logicSiPM = new G4LogicalVolume(solidSiPM, matAl, "SiPM");
  G4LogicalVolume* logicSupport = new G4LogicalVolume(solidSupport, matAl, "Support");

  // Set visualization attributes
  G4VisAttributes *AlBoxVisAtt = new G4VisAttributes(myGrey);
  AlBoxVisAtt->SetForceSolid(true);
  logicAlBox->SetVisAttributes(AlBoxVisAtt);
  //G4VisAttributes *ReflectorVisAtt = new G4VisAttributes(myYellow);
  //ReflectorVisAtt->SetForceSolid(true);
  //logicReflector->SetVisAttributes(ReflectorVisAtt);
  logicReflector->SetVisAttributes(invis); // invisible reflector
  G4VisAttributes *CrystalVisAtt = new G4VisAttributes(myCyan);
  CrystalVisAtt->SetForceSolid(true);
  logicCrystal->SetVisAttributes(CrystalVisAtt);
  G4VisAttributes *QuartzVisAtt = new G4VisAttributes(myLavander);
  QuartzVisAtt->SetForceSolid(true);
  logicQuartz->SetVisAttributes(QuartzVisAtt);
  G4VisAttributes *SiPMVisAtt = new G4VisAttributes(myBlack);
  SiPMVisAtt->SetForceSolid(true);
  logicSiPM->SetVisAttributes(SiPMVisAtt);
  G4VisAttributes *SupportVisAtt = new G4VisAttributes(myViolet);
  SupportVisAtt->SetForceSolid(true);
  logicSupport->SetVisAttributes(SupportVisAtt);

  // Define detector component positions relative to Al box that is in the center of the world volume
  G4double albox_z = 0.0*mm;
  G4double crystal_z = -22.1*mm;
  G4double reflector_z = crystal_z;
  G4double quartz_z = 79.4*mm + (quartz_length/2);
  G4double SiPM_z = quartz_z + (quartz_length/2) + (SiPM_length/2);
  G4double support_z = 22.1*mm + (crystal_length/2) + (support_length/2);

  // Angle definition to rotate the crystal
  G4RotationMatrix* rotZ = new G4RotationMatrix();
  rotZ->rotateZ(90.*deg);

  // Place detector components
  new G4PVPlacement(rotZ, G4ThreeVector(0, 0, albox_z), logicAlBox, "AlBox", logicWorld, false, 0, true);
  new G4PVPlacement(0, G4ThreeVector(0, 0, reflector_z), logicReflector, "Reflector", logicWorld, false, 0, true);
  new G4PVPlacement(0, G4ThreeVector(0, 0, crystal_z), logicCrystal, "Crystal", logicWorld, false, 0, true);
  new G4PVPlacement(0, G4ThreeVector(0, 0, quartz_z), logicQuartz, "Quartz", logicWorld, false, 0, true);
  new G4PVPlacement(0, G4ThreeVector(0, 0, SiPM_z), logicSiPM, "SiPM", logicWorld, false, 0, true);
  new G4PVPlacement(0, G4ThreeVector(0, 0, -support_z), logicSupport, "Support", logicWorld, false, 0, true);

	return physWorld;
}

void EASYDetectorConstruction::ConstructSDandField(){

  // Create and register the sensitive detector
	EASYSensitiveDetector *sensDet = new EASYSensitiveDetector("SensitiveDetector"); // Define the sensitive detector
	logicCrystal->SetSensitiveDetector(sensDet); // logicCrystal è private memeber of EASYDetectorConstruction.hh and you can connect the sensitive detector to it
	G4SDManager::GetSDMpointer()->AddNewDetector(sensDet);

}
