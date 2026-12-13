#pragma once

#include <windows.h>
#include <string>
#include <chrono>
#include <mutex>
#include <queue>
#include <set>
#include <gdiplus.h>
#include <stdexcept>
#include <sstream>
#include <iostream>
#include "shlwapi.h"
#include "EuroScopePlugIn.h"

#pragma comment(lib, "wininet.lib")
#pragma comment(lib, "gdiplus.lib")
#pragma comment(lib, "msimg32.lib")
#pragma comment(lib, "shlwapi.lib")

using namespace std;
using namespace Gdiplus;
using namespace EuroScopePlugIn;

const string MY_PLUGIN_NAME = "Korean Radar Weather (KRW) Plugin for Euroscope";
const string MY_PLUGIN_VERSION = "1.1.1";
const string MY_PLUGIN_DEVELOPER = "Sung-ho Kim";
const string MY_PLUGIN_COPYRIGHT = "Sung-ho Kim";

class CKRWPlugin: public EuroScopePlugIn::CPlugIn
{
private:
	GdiplusStartupInput gdiplusStartupInput;
	ULONG_PTR gdiplusToken;
	bool isInitialized = false;

	wstring tempImagePath;
	string curlDownloadCommand;

public:
	HBITMAP hImage;

	CKRWPlugin();
	virtual ~CKRWPlugin();

	void OnTimer(int counter) override;
	void OnNewMetarReceived(const char* sStation, const char* sFullMetar) override;


	virtual void DownloadImage(void);
	virtual void ReloadImage(void);
	virtual CRadarScreen *OnRadarScreenCreated(const char * sDisplayName, bool NeedRadarContent, bool GeoReferenced, bool CanBeSaved, bool CanBeCreated);
};

