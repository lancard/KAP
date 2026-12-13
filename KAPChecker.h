#pragma once
#define PROGRAM_VERSION "4.2.0"
#include <atomic>
#include <condition_variable>
#include <deque>
#include <thread>
#include <unordered_set>
#include "KAPGlobals.h"

class CKAPRadarScreen;

enum class HttpRequestType
{
	TransceiverData,
	ControllerData,
	WeatherRadarImage
};

struct HttpRequest
{
	HttpRequestType Type;
	std::string Key;
	std::string Url;
};

struct HttpResult
{
	HttpRequestType Type;
	std::string Key;
	std::string Text;
};

class CKAPChecker : public EuroScopePlugIn::CPlugIn
{
private:
	std::unordered_set<CKAPRadarScreen *> m_radarScreens;

	std::mutex m_approachRunwayMutex;
	std::unordered_map<std::string, std::string> m_approachRunwayMap;

	std::atomic<bool> m_terminateSignal{false};
	std::thread m_workerThread;
	std::condition_variable m_workerWakeCondition;

	std::mutex m_httpQueueMutex;
	std::deque<HttpRequest> m_pendingHttpRequests;
	std::deque<HttpResult> m_completedHttpResults;
	std::unordered_set<std::string> m_activeHttpRequests;
	std::string m_weatherRadarImageData;

public:
	CKAPChecker();
	~CKAPChecker();

	const int TAG_ITEM_KAP_RKRR = 7527;
	const int TAG_ITEM_KAP_STATUS = 7528;
	const int TAG_ITEM_KAP_APP_ADVISORY = 7529;
	const int TAG_ITEM_KAP_FREQUENCY = 7530;
	const int TAG_ITEM_KAP_DESTINATION_AIRPORT = 7531;

	bool OnCompileCommand(const char *sCommand);
	void OnGetTagItem(EuroScopePlugIn::CFlightPlan FlightPlan, EuroScopePlugIn::CRadarTarget RadarTarget,
					  int ItemCode,
					  int TagData,
					  char sItemString[16],
					  int *pColorCode,
					  COLORREF *pRGB,
					  double *pFontSize);

	void SetTag(char *target, int *targetColorCode, COLORREF *targetColor, int colorCode, COLORREF color, const char *format, ...);

	void ClearApproachRunwayMap();
	void SetCallsignApproachRunwayMap(const std::string& callsign, const std::string& runway);
	void GetApproachRunwayMapCopy(std::unordered_map<std::string, std::string>& outputMap);

	EuroScopePlugIn::CRadarScreen *OnRadarScreenCreated(const char *sDisplayName,
									   bool NeedRadarContent,
									   bool GeoReferenced,
									   bool CanBeSaved,
									   bool CanBeCreated);

	void OnTimer(int Counter);

	void RunWorkerThread();
	void QueueHttpRequest(HttpRequestType type, const std::string &key, const std::string &url);
	void ProcessTransceiverData(const std::string &text);
	void ProcessControllerData(const std::string &callsign, const std::string &text);
	void ProcessWeatherRadarImage(const std::string &imageData);

	int GetMyFrequencyKHz();
	void RequestControllerInfo(const std::string &callsign);
	void RegisterRadarScreen(CKAPRadarScreen *screen);
	void UnregisterRadarScreen(CKAPRadarScreen *screen);
};
