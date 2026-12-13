#pragma once

#include <SDKDDKVer.h>
#include <afxwin.h>
#include <algorithm>
#include <cmath>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include "EuroScopePlugIn.h"

extern std::unordered_map<std::string, EuroScopePlugIn::CPosition> gFirBoundaryFixMap;
extern std::unordered_map<std::string, EuroScopePlugIn::CPosition> gFixMap;
extern std::unordered_map<std::string, EuroScopePlugIn::CPosition> gAirportMap;
extern std::unordered_map<std::string, EuroScopePlugIn::CPosition> gRunwayMap;

extern std::unordered_map<std::string, std::vector<int>> gCallsignFrequencyMap; // kHz
extern std::mutex gCallsignFrequencyMapMutex;

int ConvertHzToKHz(int hz);
std::string FormatKHzAsString(int khz);
std::string GetHttpText(const std::string &url);
std::string ToUpper(std::string value);
std::string Trim(const std::string &value);
EuroScopePlugIn::CPosition ParsePositionFromStrings(const std::string &latitude, const std::string &longitude);
std::vector<std::string> SplitString(const std::string &value, const std::string &delimiter);
COLORREF ConvertHsvToColorRef(double h, double s, double v);
COLORREF GetDestinationAirportColor(const char *airport);
