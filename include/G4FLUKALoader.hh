#ifndef GEANT4_G4FLUKALOADER_HH
#define GEANT4_G4FLUKALOADER_HH

#include "G4String.hh"
#include "G4Types.hh"

#include <array>
#include <cstddef>
#include <vector>
#include <unordered_set>

class G4FLUKALoader
{
public:

  std::unordered_set<std::string> fluka_keywords {
    // Setup / control
    "TITLE", "GLOBAL", "DEFAULTS", "COMMENT", "FREE", "FIXED", "START", "STOP",
    "RANDOMIZ", "GEOBEGIN", "GEOEND", "END",

    // Beam / source
    "BEAM", "BEAMPOS", "BEAMAXES", "SOURCE", "SPECSOUR", "GCR-SPE",

    // Materials / geometry assignment
    "MATERIAL", "COMPOUND", "MAT-PROP", "ASSIGNMA", "LATTICE", "ROT-DEFI",
    "ROTPRBIN", "CORRFACT",

    // Physics
    "PHYSICS", "EMF", "EMFCUT", "EMFFIX", "EMFFLUO", "EMF-BIAS", "PAIRBREM",
    "PHOTONUC", "MUPHOTON", "IONFLUCT", "IONTRANS", "MULSOPT", "DELTARAY",
    "PART-THR", "THRESHOL", "LOW-NEUT", "LOW-PWXS", "LOW-DOWN", "COMPSCAT",
    "TCQUENCH", "MCSTHRES", "STEPSIZE", "TIME-CUT", "RADDECAY", "DCYTIMES",
    "DCYSCORE", "IRRPROFI", "EXPTRANS",

    // Fields
    "MGNFIELD",

    // Biasing
    "BIASING", "LAM-BIAS", "LOW-BIAS", "WW-FACTO", "WW-THRESH", "WW-PROFI",

    // Scoring
    "SCORE", "AUXSCORE", "USRBIN", "USRBDX", "USRTRACK", "USRCOLL", "USRYIELD",
    "RESNUCLE", "DETECT", "EVENTBIN", "EVENTDAT", "TPSSCORE",

    // User routines / I/O / misc
    "USERDUMP", "USRICALL", "USROCALL", "USRGCALL", "USERWEIG", "OPEN",
    "CLOSE", "PRINT", "PLOTGEOM"
  };

  std::unordered_set<std::string> body_keywords {
    // Basic solids
    "ARB",  // arbitrary convex polyhedron (6 to 8 vertices)
    "BOX",  // arbitrarily oriented rectangular parallelepiped
    "RPP",  // rectangular parallelepiped, axis-aligned
    "RAW",  // right angle wedge
    "WED",  // right angle wedge (alias of RAW)
    "SPH",  // sphere
    "ELL",  // ellipsoid of revolution
    "TRC",  // truncated right circular cone
    "RCC",  // right circular cylinder (arbitrary axis)
    "REC",  // right elliptical cylinder (arbitrary axis)

    // Infinite cylinders
    "XCC", "YCC", "ZCC",  // circular, parallel to x/y/z
    "XEC", "YEC", "ZEC",  // elliptical, parallel to x/y/z

    // Infinite half-spaces (planes)
    "XYP", "XZP", "YZP",  // perpendicular to z, y, x
    "PLA",                // arbitrary plane

    // Generic quadric
    "QUA" };

  enum operation {
    inside,
    outside
  };

  struct Zone {
      std::vector<std::pair<operation, G4String>> opAndBody;
  };

  struct Region {
    std::vector<Zone> zones;
    std::size_t lineNumber = 0;
  };

  struct Card
  {
    G4String keyword;
    std::array<G4String, 6> what;
    G4String sDum;
    G4String raw;
    std::size_t lineNumber = 0;

    G4double WhatAsDouble(std::size_t index) const;

    std::vector<G4String> fTransformStack;
  };

  struct FileInfo
  {
    std::size_t nLine = 0;
    std::size_t nCards = 0;
    std::size_t nTransform = 0;
    std::size_t nBodies = 0;
    std::size_t nRegions = 0;
    std::size_t nAssignments = 0;
  };

  void Load(const G4String& filename);
  void LoadText(const G4String& text);

  const std::vector<Card>& Cards() const;
  const std::vector<Region>& Regions() const;
  const std::vector<G4String>& RawLines() const;

private:
  void ParseLine(const G4String& line, std::size_t lineNumber);
  void ParseCard(const G4String& line, std::size_t lineNumber);
  void ParseRegion(const G4String& line, std::size_t lineNumber);
  bool isAllowedCard(std::string card) const;

  FileInfo fFileInfo;
  std::vector<Card> fCards;
  std::vector<Region> fRegions;
  std::vector<G4String> fRawLines;
  std::vector<G4String> fTransformStack;
};

#endif
