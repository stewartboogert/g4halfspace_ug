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

  std::unordered_set<std::string> fluka_keywords{    // Setup / control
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
    "CLOSE", "PRINT", "PLOTGEOM"};

  enum operation {
    inside,
    outside
  };

  struct Zone {
      std::vector<std::pair<operation, G4String>> opAndBody;
  };

  struct Region {
    std::vector<Zone> zones;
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

  void Load(const G4String& filename);
  void LoadText(const G4String& text);

  const std::vector<Card>& Cards() const;
  const std::vector<G4String>& RawLines() const;

private:
  void ParseLine(const G4String& line, std::size_t lineNumber);
  bool isAllowedCard(std::string card) const;

  std::vector<Card> fCards;
  std::vector<Region> fRegions;
  std::vector<G4String> fRawLines;
  std::vector<G4String> fTransformStack;
};

#endif
