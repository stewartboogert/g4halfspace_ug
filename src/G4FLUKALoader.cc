#include "G4FLUKALoader.hh"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

namespace
{
std::string Trim(const std::string& value)
{
  const auto first = std::find_if(
      value.begin(), value.end(),
      [](unsigned char character) { return !std::isspace(character); });
  const auto last = std::find_if(
      value.rbegin(), value.rend(),
      [](unsigned char character) { return !std::isspace(character); })
                        .base();
  return first < last ? std::string(first, last) : std::string();
}

std::string Field(const std::string& line, std::size_t start, std::size_t width)
{
  if (start >= line.size()) {
    return {};
  }
  return Trim(line.substr(start, std::min(width, line.size() - start)));
}

std::string FirstToken(const std::string& line)
{
  const std::size_t start = line.find_first_not_of(" \t");
  if (start == std::string::npos) {
    return {};
  }

  const std::size_t end = line.find_first_of(", \t", start);
  return line.substr(start, end == std::string::npos ? std::string::npos
                                                      : end - start);
}
}  // namespace

void G4FLUKALoader::FileInfo::Print() const
{
  std::cout << "Lines: " << nLine << std::endl;
  std::cout << "Cards: " << nCards << std::endl;
  std::cout << "Transforms: " << nTransform << std::endl;
  std::cout << "Bodies: " << nBodies << std::endl;
  std::cout << "Regions: " << nRegions << std::endl;
  std::cout << "Assignments: " << nAssignments << std::endl;

  std::cout << "ARB: " << nARB << std::endl;
  std::cout << "BOX: " << nBOX << std::endl;
  std::cout << "RPP: " << nRPP << std::endl;
  std::cout << "RAW: " << nRAW << std::endl;
  std::cout << "WED: " << nWED << std::endl;
  std::cout << "SPH: " << nSPH << std::endl;
  std::cout << "ELL: " << nELL << std::endl;
  std::cout << "TRC: " << nTRC << std::endl;
  std::cout << "RCC: " << nRCC << std::endl;
  std::cout << "REC: " << nREC << std::endl;
  std::cout << "XCC: " << nXCC << std::endl;
  std::cout << "YCC: " << nYCC << std::endl;
  std::cout << "ZCC: " << nZCC << std::endl;
  std::cout << "XEC: " << nXEC << std::endl;
  std::cout << "YEC: " << nYEC << std::endl;
  std::cout << "ZEC: " << nZEC << std::endl;
  std::cout << "XYP: " << nXYP << std::endl;
  std::cout << "XZP: " << nXZP << std::endl;
  std::cout << "YZP: " << nYZP << std::endl;
  std::cout << "PLA: " << nPLA << std::endl;
  std::cout << "QUA: " << nQUA << std::endl;
}

G4double G4FLUKALoader::Card::WhatAsDouble(std::size_t index) const
{
  if (index >= what.size()) {
    throw std::out_of_range("FLUKA WHAT field index must be less than 6");
  }
  if (what[index].empty()) {
    return std::nan("");
  }

  std::size_t characters = 0;
  const std::string value = what[index];
  const double result = std::stod(value, &characters);
  if (characters != value.size()) {
    throw std::invalid_argument("Invalid FLUKA WHAT value: " + value);
  }
  return result;
}

void G4FLUKALoader::Load(const G4String& filename)
{
  if (filename.empty()) {
    throw std::invalid_argument("G4FLUKALoader requires a FLUKA filename");
  }

  std::ifstream input(filename.c_str());
  if (!input) {
    throw std::runtime_error("Could not open FLUKA file: " +
                             std::string(filename));
  }

  std::ostringstream contents;
  contents << input.rdbuf();
  LoadText(contents.str());
  Construct();
}

void G4FLUKALoader::LoadText(const G4String& text)
{
  fFileInfo = FileInfo();
  fCards.clear();
  fRegions.clear();
  fRawLines.clear();

  std::istringstream input(text);
  std::string line;
  std::size_t lineNumber = 0;
  std::string logicalLine;
  std::size_t logicalLineNumber = 0;
  bool hasLogicalLine = false;

  const auto parseLogicalLine = [&]() {
    if (!hasLogicalLine) {
      return;
    }
    fRawLines.emplace_back(logicalLine);
    ParseLine(logicalLine, logicalLineNumber);
    logicalLine.clear();
    hasLogicalLine = false;
  };

  while (std::getline(input, line)) {
    ++lineNumber;
    if (!line.empty() && line.back() == '\r') {
      line.pop_back();
    }

    const bool isContinuation =
        line.size() >= 8 &&
        std::all_of(line.begin(), line.begin() + 8,
                    [](unsigned char character) {
                      return std::isspace(character);
                    });
    if (isContinuation && hasLogicalLine && !logicalLine.empty()) {
      logicalLine += line;
      continue;
    }

    parseLogicalLine();
    logicalLine = line;
    logicalLineNumber = lineNumber;
    hasLogicalLine = true;
  }
  parseLogicalLine();
}

const std::vector<G4FLUKALoader::Card>& G4FLUKALoader::Cards() const
{
  return fCards;
}

const std::vector<G4FLUKALoader::Region>& G4FLUKALoader::Regions() const
{
  return fRegions;
}

const std::vector<G4String>& G4FLUKALoader::RawLines() const
{
  return fRawLines;
}

const G4FLUKALoader::FileInfo& G4FLUKALoader::GetFileInfo() const
{
  return fFileInfo;
}

void G4FLUKALoader::ParseLine(const G4String& line, std::size_t lineNumber)
{
  // continue if comment
  const std::string value = line;
  if (value.empty() || value[0] == '*') {
    return;
  }

  // preprocessor directive
  if (value[0] == '#') {
    return;
  }

  // store transform stack
  if (value[0] == '$') {
    if (value.find("$startTransform") != -1) {
      fTransformStack.emplace_back(value);
    }
    else if (value.find("$endTransform") != -1) {
      fTransformStack.pop_back();
    }
    return;
  }

  // no keyword
  const std::string keyword = FirstToken(value);
  if (keyword.empty()) {
    return;
  }

  if (isAllowedCard(keyword)) {
    ParseCard(line, lineNumber);
  }
  else {
    ParseRegion(line, lineNumber);
  }
}

void G4FLUKALoader::ParseCard(const G4String &line, std::size_t lineNumber) {
  Card card;

  const std::string keyword = FirstToken(line);
  card.keyword = keyword;
  card.raw = line;
  card.lineNumber = lineNumber;
  for (std::size_t index = 0; index < card.what.size(); ++index) {
    card.what[index] = Field(line, 10 + index * 10, 10);
  }
  card.sDum = Field(line, 70, 10);
  card.fTransformStack = fTransformStack;

  fCards.push_back(card);
}

void G4FLUKALoader::ParseRegion(const G4String& line, std::size_t lineNumber)
{
  const std::string value = line;
  if (value.size() <= 5) {
    return;
  }

  std::istringstream input(value.substr(10));
  std::string token;

  // WHAT(1) is the number of zones; the remaining fields contain the
  // signed surfaces making up those zones.
  if (!(input >> token)) {
    return;
  }

  Region region;
  Zone zone;

  region.lineNumber = lineNumber;

  while (input >> token) {
    std::size_t termStart = 0;
    while (termStart < token.size()) {
      if (token[termStart] == '|') {
        if (!zone.opAndBody.empty()) {
          region.zones.push_back(std::move(zone));
          zone = Zone{};
        }
        ++termStart;
        continue;
      }

      char sign = token[termStart];
      if (sign != '+' && sign != '-') {
        sign = '+';
      }

      const std::size_t bodyStart = termStart + 1;
      const std::size_t nextTerm = token.find_first_of("+-|", bodyStart);
      const std::string body = token.substr(
          bodyStart, nextTerm == std::string::npos ? std::string::npos
                                                    : nextTerm - bodyStart);
      if (body.empty()) {
        throw std::invalid_argument("Invalid FLUKA region term: " + line + " " + std::to_string(lineNumber));
      }

      zone.opAndBody.emplace_back(
          sign == '+' ? inside : outside, G4String(body));
      termStart = nextTerm == std::string::npos ? token.size() : nextTerm;
    }
  }

  if (!zone.opAndBody.empty()) {
    region.zones.push_back(std::move(zone));
  }
  if (!region.zones.empty()) {
    fRegions.push_back(std::move(region));
  }
}

void G4FLUKALoader::Construct() {
  // loop over cards and construct objects
  for (const auto& card : fCards) {
    if (card.keyword == "ARB") {
      fFileInfo.nARB++;
    }
    else if (card.keyword == "BOX") {
      fFileInfo.nBOX++;
    }
    else if (card.keyword == "RPP") {
      fFileInfo.nRPP++;
    }
    else if (card.keyword == "RAW") {
      fFileInfo.nRAW++;
    }
    else if (card.keyword == "WED") {
      fFileInfo.nWED++;
    }
    else if (card.keyword == "SPH") {
      fFileInfo.nSPH++;
    }
    else if (card.keyword == "ELL") {
      fFileInfo.nELL++;
    }
    else if (card.keyword == "TRC") {
      fFileInfo.nTRC++;
    }
    else if (card.keyword == "RCC") {
      fFileInfo.nRCC++;
    }
    else if (card.keyword == "REC") {
      fFileInfo.nREC++;
    }
    else if (card.keyword == "XCC") {
      fFileInfo.nXCC++;
    }
    else if (card.keyword == "YCC") {
      fFileInfo.nYCC++;
    }
    else if (card.keyword == "ZCC") {
      fFileInfo.nZCC++;
    }
    else if (card.keyword == "XEC") {
      fFileInfo.nXEC++;
    }
    else if (card.keyword == "YEC") {
      fFileInfo.nYEC++;
    }
    else if (card.keyword == "ZEC") {
      fFileInfo.nZEC++;
    }
    else if (card.keyword == "XYP") {
      fFileInfo.nXYP++;
    }
    else if (card.keyword == "XZP") {
      fFileInfo.nXZP++;
    }
    else if (card.keyword == "YZP") {
      fFileInfo.nYZP++;
    }
    else if (card.keyword == "PLA") {
      fFileInfo.nPLA++;
    }
    else if (card.keyword == "QUA") {
      fFileInfo.nQUA++;
    }
  }

  // loop over regions
}

inline bool G4FLUKALoader::isAllowedCard(std::string card) const {
  std::transform(card.begin(), card.end(), card.begin(),
                 [](unsigned char c) { return std::toupper(c); });
  return fluka_keywords.count(card) > 0 || body_keywords.count(card) > 0;
}