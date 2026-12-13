#include "KAPChecker.h"
#include "KAPGlobals.h"
#include "KAPInfo.h"
#include "KAPFixes.h"
#include "KAPRadarScreen.h"
#include "KAPWeatherRadar.h"
#include "json.hpp"

using namespace std;
using namespace EuroScopePlugIn;

#define RGB_RED RGB(255, 0, 0)
#define RGB_GREEN RGB(0, 255, 0)
#define RGB_BLUE RGB(0, 0, 255)
#define RGB_YELLOW RGB(255, 255, 0)
#define HANDOFF_DISTANCE_NM 23.0
#define FLIGHT_LEVEL_CHANGE_DISTANCE_NM 50.0

string GetApproachAdvisory(CKAPInfo &kapinfo)
{
	if (kapinfo.DestinationAirport == "RKSI")
	{
		if (kapinfo.DestinationRunway == "15L" || kapinfo.DestinationRunway == "15R")
		{
			if (kapinfo.Star.find("BITIM") != string::npos)
			{
				return "BITIM30";
			}

			return "MUNAN30";
		}
		if (kapinfo.DestinationRunway == "16L" || kapinfo.DestinationRunway == "16R")
		{
			if (kapinfo.Star.find("BITIM") != string::npos)
			{
				return "BITIM30";
			}

			return "MUNAN20";
		}
		if (kapinfo.DestinationRunway == "33L" || kapinfo.DestinationRunway == "33R")
		{
			if (kapinfo.Star.find("PAMBI") != string::npos)
			{
				return "PAMBI36";
			}

			return "ENPIL70";
		}
		if (kapinfo.DestinationRunway == "34L" || kapinfo.DestinationRunway == "34R")
		{
			if (kapinfo.Star.find("PAMBI") != string::npos)
			{
				return "PAMBI26";
			}

			return "ENPIL70";
		}
	}

	if (kapinfo.DestinationAirport == "RKSS")
	{
		if (kapinfo.DestinationRunway == "14L" || kapinfo.DestinationRunway == "14R")
		{
			return "DOKDO40";
		}
		if (kapinfo.DestinationRunway == "32L" || kapinfo.DestinationRunway == "32R")
		{
			return "WONKO40";
		}
	}

	if (kapinfo.DestinationAirport == "RKPC")
	{
		if (kapinfo.DestinationRunway == "07")
		{
			return "YUMIN40";
		}
		if (kapinfo.DestinationRunway == "25")
		{
			return "DUKAL40";
		}
	}

	if (kapinfo.DestinationAirport == "RKPK")
	{
		if (kapinfo.DestinationRunway == "36L")
		{
			return "AKEVI33";
		}
		if (kapinfo.DestinationRunway == "36R")
		{
			return "BOSPI33";
		}
		if (kapinfo.DestinationRunway == "18L" || kapinfo.DestinationRunway == "18R")
		{
			return "OVLIN40";
		}
	}

	if (kapinfo.DestinationAirport == "RKTU")
	{
		if (kapinfo.DestinationRunway == "06L")
		{
			return "BAKJO44";
		}
		if (kapinfo.DestinationRunway == "24L")
		{
			return "IKAPO70";
		}
		if (kapinfo.DestinationRunway == "24R")
		{
			return "HYEIN60";
		}
	}

	if (kapinfo.DestinationAirport == "RKNY")
	{
		if (kapinfo.DestinationRunway == "33")
		{
			return "DUBUN60";
		}
	}

	if (kapinfo.DestinationAirport == "RKTN")
	{
		if (kapinfo.DestinationRunway == "13R")
		{
			return "YAWAN60";
		}
		if (kapinfo.DestinationRunway == "31L" || kapinfo.DestinationRunway == "31R")
		{
			return "UKBAT60";
		}
	}

	if (kapinfo.DestinationAirport == "RKJB")
	{
		if (kapinfo.DestinationRunway == "01")
		{
			if (kapinfo.Star.find("OVGEN") != string::npos)
			{
				return "OVGEN50";
			}
			if (kapinfo.Star.find("PEGRO") != string::npos)
			{
				return "PEGRO50";
			}
			return "OLBES60";
		}
		if (kapinfo.DestinationRunway == "19")
		{
			if (kapinfo.Star.find("DOWAN") != string::npos)
			{
				return "DOWAN50";
			}
			return "AYEON50";
		}
	}

	if (kapinfo.DestinationAirport == "RKJJ")
	{
		if (kapinfo.DestinationRunway == "04R")
		{
			return "KOTTY40";
		}
		if (kapinfo.DestinationRunway == "22L")
		{
			return "JADOO70";
		}
	}

	if (kapinfo.DestinationAirport == "RKJK")
	{
		if (kapinfo.DestinationRunway == "18")
		{
			return "BLAZZ30";
		}
		if (kapinfo.DestinationRunway == "36")
		{
			return "VIPIR30";
		}
	}

	if (kapinfo.DestinationAirport == "RKJY")
	{
		if (kapinfo.DestinationRunway == "17")
		{
			if (kapinfo.Star.find("YEONA") != string::npos)
			{
				return "YEONA50";
			}
			return "SKOTA50";
		}
		if (kapinfo.DestinationRunway == "35")
		{
			return "SOONA40";
		}
	}

	if (kapinfo.DestinationAirport == "RKNW")
	{
		if (kapinfo.DestinationRunway == "21")
		{
			return "VEMPU60";
		}
		if (kapinfo.DestinationRunway == "03")
		{
			return "ORINU50";
		}
	}

	if (kapinfo.DestinationAirport == "RKPS")
	{
		if (kapinfo.DestinationRunway == "06L" || kapinfo.DestinationRunway == "06R")
		{
			return "SOLYI60";
		}
		if (kapinfo.DestinationRunway == "24R" || kapinfo.DestinationRunway == "24L")
		{
			return "KABVO50";
		}
	}

	if (kapinfo.DestinationAirport == "RKPU")
	{
		if (kapinfo.DestinationRunway == "18")
		{
			return "MAKKY50";
		}
		if (kapinfo.DestinationRunway == "36")
		{
			return "HAEGU50";
		}
	}

	if (kapinfo.DestinationAirport == "RKSM")
	{
		if (kapinfo.DestinationRunway == "19" || kapinfo.DestinationRunway == "20")
		{
			return "Z-NITEX70/Y-BAVIX70";
		}
		if (kapinfo.DestinationRunway == "01")
		{
			return "UNTOM32";
		}
		if (kapinfo.DestinationRunway == "02")
		{
			return "SANIB32";
		}
	}

	if (kapinfo.DestinationAirport == "RKTH")
	{
		if (kapinfo.DestinationRunway == "10")
		{
			return "POSCO50";
		}
		if (kapinfo.DestinationRunway == "28")
		{
			return "SABUM30";
		}
	}

	if (kapinfo.DestinationAirport == "RKTL")
	{
		if (kapinfo.DestinationRunway == "17")
		{
			return "ALDON60";
		}
		if (kapinfo.DestinationRunway == "35")
		{
			return "BANYA60";
		}
	}

	if (kapinfo.DestinationAirport == "RKPD")
	{
		if (kapinfo.DestinationRunway == "01")
		{
			return "BIGTU38";
		}
	}

	if (kapinfo.DestinationAirport == "RKTA")
	{
		if (kapinfo.DestinationRunway == "15")
		{
			return "BACKA40";
		}
		if (kapinfo.DestinationRunway == "33")
		{
			return "KWANG40";
		}
	}

	if (kapinfo.DestinationAirport == "ZKPY")
	{
		if (kapinfo.DestinationRunway == "35")
		{
			return "PY42330";
		}
		if (kapinfo.DestinationRunway == "17")
		{
			return "PY43224";
		}
	}

	if (kapinfo.DestinationAirport == "ZKWS")
	{
		if (kapinfo.DestinationRunway == "15L")
		{
			return "KM41426";
		}
		if (kapinfo.DestinationRunway == "31L" || kapinfo.DestinationRunway == "31R")
		{
			return "KM50430";
		}
	}
	return "";
}

void InitializeFixes()
{
	for (const char *f : gFixList)
	{
		string fix = f;

		vector<string> fixParts = SplitString(fix, ":");
		if (fixParts.size() < 4)
			continue;

		string fixType = fixParts[0];
		string fixName = fixParts[1];
		string fixLatitude = fixParts[2];
		string fixLongitude = fixParts[3];

		if (fixType == "FIR_BOUNDARY")
		{
			gFirBoundaryFixMap[fixName] = ParsePositionFromStrings(fixLatitude, fixLongitude);
			continue;
		}
		if (fixType == "FIX")
		{
			gFixMap[fixName] = ParsePositionFromStrings(fixLatitude, fixLongitude);
			continue;
		}
		if (fixType == "AIRPORT")
		{
			gAirportMap[fixName] = ParsePositionFromStrings(fixLatitude, fixLongitude);
			continue;
		}
		if (fixType == "RUNWAY")
		{
			gRunwayMap[fixName] = ParsePositionFromStrings(fixLatitude, fixLongitude);
			gRunwayMap[fixName + "-OPPOSITE"] = ParsePositionFromStrings(fixParts[4], fixParts[5]);
			continue;
		}
	}
}

CKAPChecker::CKAPChecker(void) : CPlugIn(EuroScopePlugIn::COMPATIBILITY_CODE,
										 "KAP",
										 PROGRAM_VERSION,
										 "Sung-ho Kim",
										 "Sung-ho Kim")
{
	InitializeFixes();

	RegisterTagItemType("Checker", TAG_ITEM_KAP_RKRR);
	RegisterTagItemType("Flight Status", TAG_ITEM_KAP_STATUS);
	RegisterTagItemType("Approach Advisory", TAG_ITEM_KAP_APP_ADVISORY);
	RegisterTagItemType("Pilot Frequency", TAG_ITEM_KAP_FREQUENCY);
	RegisterTagItemType("Destination Airport", TAG_ITEM_KAP_DESTINATION_AIRPORT);
	m_workerThread = thread(&CKAPChecker::RunWorkerThread, this);
	QueueHttpRequest(
		HttpRequestType::WeatherRadarImage,
		"",
		CKAPWeatherRadar::ImageUrl);

	DisplayUserMessage("Message", "KAP", string("KAP Loaded. Please allow 'Standard ES radar screen' drawing in 'plug-ins' menu.").c_str(), false, false, false, false, false);
}

CKAPChecker::~CKAPChecker(void)
{
	m_terminateSignal = true;
	m_workerWakeCondition.notify_all();
	// join the thread
	if (m_workerThread.joinable())
	{
		m_workerThread.join();
	}
	DisplayUserMessage("Message", "KAP", string("KAP Unloaded.").c_str(), false, false, false, false, false);
}

bool CKAPChecker::OnCompileCommand(const char *sCommand)
{
	string message(sCommand);

	// check starts with .atclistfontsize
	if (message.rfind(".atclistfontsize ", 0) == 0)
	{
		// extract logon code
		string fontsize = message.substr(17); // skip ".atclistfontsize "

		// save to settings
		for (CKAPRadarScreen *screen : m_radarScreens)
			screen->SetFontPixelSize(atoi(fontsize.c_str()));

		// send confirmation message
		DisplayUserMessage("SYSTEM", "SYSTEM", "ATC List Font Size changed and saved successfully.", true, true, false, false, false);
		return true;
	}

	return false;
}

void CKAPChecker::RunWorkerThread()
{
	while (!m_terminateSignal.load())
	{
		HttpRequest request;
		{
			std::unique_lock<std::mutex> lock(m_httpQueueMutex);
			m_workerWakeCondition.wait(
				lock,
				[this]
				{
					return m_terminateSignal.load() || !m_pendingHttpRequests.empty();
				});

			if (m_terminateSignal.load())
				break;

			request = std::move(m_pendingHttpRequests.front());
			m_pendingHttpRequests.pop_front();
		}

		HttpResult result{request.Type, request.Key, GetHttpText(request.Url)};
		{
			std::lock_guard<std::mutex> lock(m_httpQueueMutex);
			m_completedHttpResults.push_back(std::move(result));
		}
	}
}

void CKAPChecker::QueueHttpRequest(HttpRequestType type, const std::string &key, const std::string &url)
{
	{
		std::lock_guard<std::mutex> lock(m_httpQueueMutex);
		const std::string requestKey = std::to_string(static_cast<int>(type)) + ":" + key;
		if (!m_activeHttpRequests.insert(requestKey).second)
			return;

		m_pendingHttpRequests.push_back({type, key, url});
	}
	m_workerWakeCondition.notify_one();
}

void CKAPChecker::ProcessTransceiverData(const std::string &text)
{
	try
	{
		nlohmann::json list = nlohmann::json::parse(text);
		unordered_map<string, vector<int>> tempAll;

		for (const auto &item : list)
		{
			if (!item.contains("callsign") || !item.contains("transceivers") ||
				!item["transceivers"].is_array() || item["transceivers"].empty())
				continue;

			vector<int> freqs;
			for (const auto &t : item["transceivers"])
			{
				if (!t.contains("frequency") || !t["frequency"].is_number())
					continue;

				int khz = ConvertHzToKHz(t["frequency"].get<int>());
				if (khz <= 0)
					continue;

				if (std::find(freqs.begin(), freqs.end(), khz) == freqs.end())
					freqs.push_back(khz);
			}

			if (!freqs.empty())
				tempAll[item["callsign"].get<string>()] = std::move(freqs);
		}

		lock_guard<mutex> lock(gCallsignFrequencyMapMutex);
		gCallsignFrequencyMap.swap(tempAll);
	}
	catch (...)
	{
	}
}

void CKAPChecker::ProcessControllerData(const std::string &callsign, const std::string &text)
{
	std::string message;

	try
	{
		const nlohmann::json data = nlohmann::json::parse(text);
		const nlohmann::json *controller = nullptr;
		bool isAtis = false;

		for (const char *collection : {"controllers", "atis"})
		{
			if (!data.contains(collection) || !data[collection].is_array())
				continue;

			for (const nlohmann::json &item : data[collection])
			{
				if (item.contains("callsign") && item["callsign"].is_string() &&
					item["callsign"].get<std::string>() == callsign)
				{
					controller = &item;
					isAtis = std::string(collection) == "atis";
					break;
				}
			}

			if (controller)
				break;
		}

		if (controller)
		{
			message = callsign;

			if (controller->contains("frequency") && (*controller)["frequency"].is_string())
				message += " | FREQ " + (*controller)["frequency"].get<std::string>();
			if (controller->contains("name") && (*controller)["name"].is_string())
				message += " | NAME " + (*controller)["name"].get<std::string>();
			if (controller->contains("rating") && (*controller)["rating"].is_number_integer())
				message += " | RATING " + std::to_string((*controller)["rating"].get<int>());
			if (controller->contains("server") && (*controller)["server"].is_string())
				message += " | SERVER " + (*controller)["server"].get<std::string>();
			if (isAtis && controller->contains("atis_code") && (*controller)["atis_code"].is_string())
				message += " | INFO " + (*controller)["atis_code"].get<std::string>();

			std::string controllerText;
			if (controller->contains("text_atis") && (*controller)["text_atis"].is_array())
			{
				for (const nlohmann::json &line : (*controller)["text_atis"])
				{
					if (!line.is_string())
						continue;
					if (!controllerText.empty())
						controllerText += " ";
					controllerText += line.get<std::string>();
				}
			}

			if (!controllerText.empty())
			{
				message += " | ";
				message += controllerText;
			}
		}
	}
	catch (const std::exception &ex)
	{
		message = std::string("Unable to load controller info: ") + ex.what();
	}

	if (message.empty())
		message = "Controller information is not currently available.";

	DisplayUserMessage(callsign.c_str(), "CONTROLLER", message.c_str(),
					   true, true, false, false, false);
}

void CKAPChecker::RequestControllerInfo(const std::string &callsign)
{
	QueueHttpRequest(
		HttpRequestType::ControllerData,
		callsign,
		"https://data.vatsim.net/v3/vatsim-data.json");
}

void CKAPChecker::ProcessWeatherRadarImage(const std::string &imageData)
{
	if (!imageData.empty())
		m_weatherRadarImageData = imageData;

	for (CKAPRadarScreen *screen : m_radarScreens)
		screen->SetWeatherImageData(imageData);
}

void CKAPChecker::OnTimer(int Counter)
{
	if (Counter % 30 == 0)
	{
		QueueHttpRequest(
			HttpRequestType::TransceiverData,
			"",
			"https://data.vatsim.net/v3/transceivers-data.json");
	}

	if (Counter % 180 == 0)
	{
		QueueHttpRequest(
			HttpRequestType::WeatherRadarImage,
			"",
			CKAPWeatherRadar::ImageUrl);
	}

	if (Counter % 60 == 0)
	{
		ClearApproachRunwayMap();
	}

	std::deque<HttpResult> completedResults;
	{
		std::lock_guard<std::mutex> lock(m_httpQueueMutex);
		completedResults.swap(m_completedHttpResults);
	}

	for (const HttpResult &result : completedResults)
	{
		if (result.Text.empty())
		{
			if (result.Type == HttpRequestType::TransceiverData)
			{
				DisplayUserMessage("SYSTEM", "HTTP", "Failed to load transceiver data.", true, true, false, false, false);
			}
			else if (result.Type == HttpRequestType::ControllerData)
			{
				DisplayUserMessage(result.Key.c_str(), "CONTROLLER",
								   "Unable to load controller info: HTTP request failed.",
								   true, true, false, false, false);
			}
			else if (result.Type == HttpRequestType::WeatherRadarImage)
			{
				DisplayUserMessage("SYSTEM", "HTTP", "Failed to load weather radar image.", true, true, false, false, false);
			}
		}
		else if (result.Type == HttpRequestType::TransceiverData)
		{
			ProcessTransceiverData(result.Text);
		}
		else if (result.Type == HttpRequestType::ControllerData)
		{
			ProcessControllerData(result.Key, result.Text);
		}
		else if (result.Type == HttpRequestType::WeatherRadarImage)
		{
			ProcessWeatherRadarImage(result.Text);
		}

		std::lock_guard<std::mutex> lock(m_httpQueueMutex);
		m_activeHttpRequests.erase(
			std::to_string(static_cast<int>(result.Type)) + ":" + result.Key);
	}
}

CRadarScreen *CKAPChecker::OnRadarScreenCreated(const char *sDisplayName,
												bool NeedRadarContent,
												bool GeoReferenced,
												bool CanBeSaved,
												bool CanBeCreated)
{
	return new CKAPRadarScreen(this);
}

void CKAPChecker::RegisterRadarScreen(CKAPRadarScreen *screen)
{
	m_radarScreens.insert(screen);
	if (!m_weatherRadarImageData.empty())
		screen->SetWeatherImageData(m_weatherRadarImageData);
}

void CKAPChecker::UnregisterRadarScreen(CKAPRadarScreen *screen)
{
	m_radarScreens.erase(screen);
}

void CKAPChecker::ClearApproachRunwayMap()
{
	lock_guard<mutex> lock(m_approachRunwayMutex);
	m_approachRunwayMap.clear();
}

void CKAPChecker::SetCallsignApproachRunwayMap(const string &callsign, const string &runway)
{
	lock_guard<mutex> lock(m_approachRunwayMutex);
	m_approachRunwayMap[callsign] = runway;
}

void CKAPChecker::GetApproachRunwayMapCopy(unordered_map<string, string> &outputMap)
{
	lock_guard<mutex> lock(m_approachRunwayMutex);
	outputMap = m_approachRunwayMap;
}

void CKAPChecker::SetTag(char *target, int *targetColorCode, COLORREF *targetColor, int colorCode, COLORREF color, const char *format, ...)
{
	if (colorCode != TAG_COLOR_DEFAULT)
	{
		*targetColorCode = colorCode;
		*targetColor = color;
	}

	va_list args;
	va_start(args, format);

	_vsnprintf_s(target, 16, 15, format, args);

	va_end(args);
}

// 내 주파수 (kHz). 관제 중이 아니거나 값이 이상하면 0
int CKAPChecker::GetMyFrequencyKHz()
{
	auto me = ControllerMyself();
	if (!me.IsValid() || !me.IsController())
		return 0;

	int khz = static_cast<int>(std::lround(me.GetPrimaryFrequency() * 1000.0));
	return (khz >= 100000) ? khz : 0; // 기존의 "6자리 미만이면 UNKNOWN"과 동일한 기준
}

void CKAPChecker::OnGetTagItem(CFlightPlan FlightPlan, CRadarTarget RadarTarget, int ItemCode, int TagData,
							   char sItemString[16], int *pColorCode, COLORREF *pRGB, double *pFontSize)
{
	if (!FlightPlan.IsValid())
		return;

	if (ItemCode == TAG_ITEM_KAP_DESTINATION_AIRPORT)
	{
		const char *destinationAirport = FlightPlan.GetFlightPlanData().GetDestination();
		SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, GetDestinationAirportColor(destinationAirport), "%s", destinationAirport);
		return;
	}

	if (!RadarTarget.IsValid())
		return;

	// set all info
	CKAPInfo kapinfo;
	kapinfo.Callsign = RadarTarget.GetCallsign();
	kapinfo.Latitude = RadarTarget.GetPosition().GetPosition().m_Latitude;
	kapinfo.Longitude = RadarTarget.GetPosition().GetPosition().m_Longitude;
	kapinfo.Altitude = RadarTarget.GetPosition().GetPressureAltitude();
	kapinfo.TempAltitude = FlightPlan.GetControllerAssignedData().GetClearedAltitude();
	kapinfo.FinalAltitude = FlightPlan.GetFlightPlanData().GetFinalAltitude();
	kapinfo.Heading = RadarTarget.GetTrackHeading();
	kapinfo.GroundSpeed = RadarTarget.GetGS();
	kapinfo.VerticalSpeed = RadarTarget.GetVerticalSpeed();
	kapinfo.DepartureAirport = FlightPlan.GetFlightPlanData().GetOrigin();
	kapinfo.DepartureRunway = FlightPlan.GetFlightPlanData().GetDepartureRwy();
	kapinfo.Sid = FlightPlan.GetFlightPlanData().GetSidName();
	kapinfo.DestinationAirport = FlightPlan.GetFlightPlanData().GetDestination();
	kapinfo.DestinationRunway = FlightPlan.GetFlightPlanData().GetArrivalRwy();
	kapinfo.Star = FlightPlan.GetFlightPlanData().GetStarName();
	kapinfo.Route = FlightPlan.GetFlightPlanData().GetRoute();
	kapinfo.isVFR = (FlightPlan.GetFlightPlanData().GetPlanType()[0] == 'V');
	kapinfo.PlanSquawk = FlightPlan.GetControllerAssignedData().GetSquawk();
	kapinfo.CurrentSquawk = RadarTarget.GetPosition().GetSquawk();
	kapinfo.isSquawkModeC = RadarTarget.GetPosition().GetTransponderC();
	kapinfo.ScratchPadString = FlightPlan.GetControllerAssignedData().GetScratchPadString();
	{
		lock_guard<mutex> lock(gCallsignFrequencyMapMutex);
		auto it = gCallsignFrequencyMap.find(kapinfo.Callsign);
		if (it != gCallsignFrequencyMap.end() && !it->second.empty())
		{
			kapinfo.listenFrequency = FormatKHzAsString(it->second[0]);
			kapinfo.isHearingMyFrequency = std::find(it->second.begin(), it->second.end(), GetMyFrequencyKHz()) != it->second.end();
		}
		else
		{
			kapinfo.listenFrequency = "UNKNOWN";
			kapinfo.isHearingMyFrequency = false;
		}
	}
	int flightType = kapinfo.GetTypeOfFlight();

	if (ItemCode == TAG_ITEM_KAP_STATUS)
	{
		string flightTypeString = kapinfo.GetTypeOfFlightString();
		SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_BLUE, "%s", flightTypeString.c_str());
		return;
	}

	if (ItemCode == TAG_ITEM_KAP_FREQUENCY)
	{
		if (kapinfo.isHearingMyFrequency)
		{
			SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_DEFAULT, 0, "%s", "MY_FREQ");
		}
		else
		{
			SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_DEFAULT, 0, "%s", kapinfo.listenFrequency.c_str());
		}
		return;
	}

	if (ItemCode == TAG_ITEM_KAP_APP_ADVISORY)
	{
		if (flightType == CRUISING || flightType == ARRIVAL || flightType == APPROACHING)
		{
			if (!kapinfo.isCloserToDepartureThanArrival() && !kapinfo.IsClearedApproach() && !kapinfo.IsClearedVisualApproach())
			{
				string advisory = GetApproachAdvisory(kapinfo);
				SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_DEFAULT, 0, "%s", advisory.c_str());
			}
		}
		return;
	}

	if (ItemCode != TAG_ITEM_KAP_RKRR)
		return;

	// for runway incursion warning system ------------------------------------------------
	string incursionRunway = "";
	if (kapinfo.IsOnDepartureRunway() && !kapinfo.IsAirborne())
	{
		incursionRunway = kapinfo.DepartureAirport + "-" + kapinfo.DepartureRunway;
	}
	if (kapinfo.IsOnDestinationRunway() || flightType == LANDING_ROLLING)
	{
		incursionRunway = kapinfo.DestinationAirport + "-" + kapinfo.DestinationRunway;
	}
	if (flightType == APPROACHING && kapinfo.GetDistanceFromApproachRunwayInNm() < 6.0)
	{
		incursionRunway = kapinfo.DestinationAirport + "-" + kapinfo.DestinationRunway;
	}
	SetCallsignApproachRunwayMap(kapinfo.Callsign, incursionRunway);

	// ignore depature == arrival airport
	if (kapinfo.DepartureAirport == kapinfo.DestinationAirport)
	{
		return;
	}

	// check all! -----------------------------------------------------------------------------

	// meter metric conversion check, etc
	if (FlightPlan.GetTrackingControllerIsMe())
	{
		if (!kapinfo.IsInRKRR() && !kapinfo.IsDestinationRKRR())
		{
			SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "OUT_OF_FIR");
			return;
		}

		// near AGAVO
		if (kapinfo.CalculateDistanceInNm(gFirBoundaryFixMap["AGAVO"]) < FLIGHT_LEVEL_CHANGE_DISTANCE_NM && kapinfo.IsWestBoundFlying())
		{
			// RVSM(ft)
			if (kapinfo.FinalAltitude == 21700 || kapinfo.FinalAltitude == 23600 || kapinfo.FinalAltitude == 25600 || kapinfo.FinalAltitude == 27600 || kapinfo.FinalAltitude == 30100 || kapinfo.FinalAltitude == 32100 || kapinfo.FinalAltitude == 34100 || kapinfo.FinalAltitude == 36100 || kapinfo.FinalAltitude == 38100 || kapinfo.FinalAltitude == 40100)
			{
				// this is correct.
			}
			else
			{
				if (kapinfo.DestinationAirport == "ZSWH" || kapinfo.DestinationAirport == "ZSYT")
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL217/6600m");
					return;
				}
				if (kapinfo.FinalAltitude == 22000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL217/6600m");
					return;
				}
				if (kapinfo.FinalAltitude == 24000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL236/7200m");
					return;
				}
				if (kapinfo.FinalAltitude == 26000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL256/7800m");
					return;
				}
				if (kapinfo.FinalAltitude == 28000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL276/8400m");
					return;
				}
				if (kapinfo.FinalAltitude == 30000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL301/9200m");
					return;
				}
				if (kapinfo.FinalAltitude == 32000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL321/9800m");
					return;
				}
				if (kapinfo.FinalAltitude == 34000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL341/10400m");
					return;
				}
				if (kapinfo.FinalAltitude == 36000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL361/11000m");
					return;
				}
				if (kapinfo.FinalAltitude == 38000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL381/11600m");
					return;
				}
				if (kapinfo.FinalAltitude == 40000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL401/12200m");
					return;
				}
			}
		}

		// near GOLOT
		if (kapinfo.CalculateDistanceInNm(gFirBoundaryFixMap["GOLOT"]) < FLIGHT_LEVEL_CHANGE_DISTANCE_NM && kapinfo.IsWestBoundFlying())
		{
			// RVSM(ft)
			if (kapinfo.FinalAltitude == 21700 || kapinfo.FinalAltitude == 23600 || kapinfo.FinalAltitude == 25600 || kapinfo.FinalAltitude == 27600 || kapinfo.FinalAltitude == 30100 || kapinfo.FinalAltitude == 32100 || kapinfo.FinalAltitude == 34100 || kapinfo.FinalAltitude == 36100 || kapinfo.FinalAltitude == 38100 || kapinfo.FinalAltitude == 40100)
			{
				// this is correct.
			}
			else
			{
				if (kapinfo.DestinationAirport == "ZYTX")
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL217/6600m");
					return;
				}
				if (kapinfo.FinalAltitude == 22000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL217/6600m");
					return;
				}
				if (kapinfo.FinalAltitude == 24000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL236/7200m");
					return;
				}
				if (kapinfo.FinalAltitude == 26000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL256/7800m");
					return;
				}
				if (kapinfo.FinalAltitude == 28000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL276/8400m");
					return;
				}
				if (kapinfo.FinalAltitude == 30000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL301/9200m");
					return;
				}
				if (kapinfo.FinalAltitude == 32000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL321/9800m");
					return;
				}
				if (kapinfo.FinalAltitude == 34000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL341/10400m");
					return;
				}
				if (kapinfo.FinalAltitude == 36000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL361/11000m");
					return;
				}
				if (kapinfo.FinalAltitude == 38000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL381/11600m");
					return;
				}
				if (kapinfo.FinalAltitude == 40000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL401/12200m");
					return;
				}
			}
		}

		// near TOMUK
		if (kapinfo.CalculateDistanceInNm(gFirBoundaryFixMap["TOMUK"]) < FLIGHT_LEVEL_CHANGE_DISTANCE_NM && kapinfo.IsWestBoundFlying())
		{
			// RVSM(ft)
			if (kapinfo.FinalAltitude == 21700 || kapinfo.FinalAltitude == 23600 || kapinfo.FinalAltitude == 25600 || kapinfo.FinalAltitude == 27600 || kapinfo.FinalAltitude == 30100 || kapinfo.FinalAltitude == 32100 || kapinfo.FinalAltitude == 34100 || kapinfo.FinalAltitude == 36100 || kapinfo.FinalAltitude == 38100 || kapinfo.FinalAltitude == 40100)
			{
				// this is correct.
			}
			else
			{
				if (kapinfo.DestinationAirport == "ZYTL")
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL217/6600m");
					return;
				}
				if (kapinfo.FinalAltitude == 22000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL217/6600m");
					return;
				}
				if (kapinfo.FinalAltitude == 24000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL236/7200m");
					return;
				}
				if (kapinfo.FinalAltitude == 26000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL256/7800m");
					return;
				}
				if (kapinfo.FinalAltitude == 28000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL276/8400m");
					return;
				}
				if (kapinfo.FinalAltitude == 30000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL301/9200m");
					return;
				}
				if (kapinfo.FinalAltitude == 32000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL321/9800m");
					return;
				}
				if (kapinfo.FinalAltitude == 34000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL341/10400m");
					return;
				}
				if (kapinfo.FinalAltitude == 36000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL361/11000m");
					return;
				}
				if (kapinfo.FinalAltitude == 38000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL381/11600m");
					return;
				}
				if (kapinfo.FinalAltitude == 40000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL401/12200m");
					return;
				}
			}
		}

		// near VASRO
		if (kapinfo.CalculateDistanceInNm(gFirBoundaryFixMap["VASRO"]) < FLIGHT_LEVEL_CHANGE_DISTANCE_NM && kapinfo.IsNorthBoundFlying())
		{
			// RVSM(ft)
			if (kapinfo.FinalAltitude == 21700 || kapinfo.FinalAltitude == 23600 || kapinfo.FinalAltitude == 25600 || kapinfo.FinalAltitude == 27600 || kapinfo.FinalAltitude == 30100 || kapinfo.FinalAltitude == 32100 || kapinfo.FinalAltitude == 34100 || kapinfo.FinalAltitude == 36100 || kapinfo.FinalAltitude == 38100 || kapinfo.FinalAltitude == 40100)
			{
				// this is correct.
			}
			else
			{
				if (kapinfo.FinalAltitude == 22000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL217/6600m");
					return;
				}
				if (kapinfo.FinalAltitude == 24000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL236/7200m");
					return;
				}
				if (kapinfo.FinalAltitude == 26000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL256/7800m");
					return;
				}
				if (kapinfo.FinalAltitude == 28000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL276/8400m");
					return;
				}
				if (kapinfo.FinalAltitude == 30000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL301/9200m");
					return;
				}
				if (kapinfo.FinalAltitude == 32000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL321/9800m");
					return;
				}
				if (kapinfo.FinalAltitude == 34000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL341/10400m");
					return;
				}
				if (kapinfo.FinalAltitude == 36000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL361/11000m");
					return;
				}
				if (kapinfo.FinalAltitude == 38000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL381/11600m");
					return;
				}
				if (kapinfo.FinalAltitude == 40000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL401/12200m");
					return;
				}
			}
		}

		// near LAMEN
		if (kapinfo.CalculateDistanceInNm(gFirBoundaryFixMap["LAMEN"]) < FLIGHT_LEVEL_CHANGE_DISTANCE_NM && kapinfo.IsWestBoundFlying())
		{
			if (kapinfo.DestinationAirport == "ZSPD" ||
				kapinfo.DestinationAirport == "ZSSS" ||
				kapinfo.DestinationAirport == "ZSNB" ||
				kapinfo.DestinationAirport == "ZSWX" ||
				kapinfo.DestinationAirport == "ZSNJ" ||
				kapinfo.DestinationAirport == "ZSCG" ||
				kapinfo.DestinationAirport == "ZSNT" ||
				kapinfo.DestinationAirport == "ZSHC")
			{
				if (kapinfo.FinalAltitude != 22000 && kapinfo.FinalAltitude != 24000 && kapinfo.FinalAltitude != 26000 &&
					kapinfo.TempAltitude != 22000 && kapinfo.TempAltitude != 24000 && kapinfo.TempAltitude != 26000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL220/240/260");
					return;
				}
			}
			else
			{
				if (kapinfo.FinalAltitude != 24000 && kapinfo.FinalAltitude != 26000 && kapinfo.FinalAltitude != 28000 && kapinfo.FinalAltitude != 30000 &&
					kapinfo.FinalAltitude != 32000 && kapinfo.FinalAltitude != 34000 && kapinfo.FinalAltitude != 36000 && kapinfo.FinalAltitude != 38000 && kapinfo.FinalAltitude != 40000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL240 or higher");
					return;
				}
			}
		}

		// near ADNUR
		if (kapinfo.CalculateDistanceInNm(gFirBoundaryFixMap["ADNUR"]) < FLIGHT_LEVEL_CHANGE_DISTANCE_NM && kapinfo.IsNorthBoundFlying())
		{
			if (kapinfo.DestinationAirport == "UHWW")
			{
				if (kapinfo.FinalAltitude != 25000 && kapinfo.FinalAltitude != 23000 && kapinfo.FinalAltitude != 21000 && kapinfo.FinalAltitude != 19000 &&
					kapinfo.FinalAltitude != 17000 && kapinfo.FinalAltitude != 15000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL250 or lower");
					return;
				}
			}
		}

		// near RIVAT
		if (kapinfo.CalculateDistanceInNm(gFirBoundaryFixMap["RIVAT"]) < FLIGHT_LEVEL_CHANGE_DISTANCE_NM && kapinfo.IsNorthBoundFlying())
		{
			if (kapinfo.DestinationAirport == "UHWW")
			{
				if (kapinfo.FinalAltitude != 25000 && kapinfo.FinalAltitude != 23000 && kapinfo.FinalAltitude != 21000 && kapinfo.FinalAltitude != 19000 &&
					kapinfo.FinalAltitude != 17000 && kapinfo.FinalAltitude != 15000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL250 or lower");
					return;
				}
			}
		}

		// near INVOK
		if (kapinfo.CalculateDistanceInNm(gFirBoundaryFixMap["INVOK"]) < FLIGHT_LEVEL_CHANGE_DISTANCE_NM && kapinfo.IsSouthBoundFlying())
		{
			if (kapinfo.DestinationAirport == "RJFF")
			{
				if (kapinfo.FinalAltitude != 25000 && kapinfo.TempAltitude != 25000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL250");
					return;
				}
			}
		}

		// near APELA
		if (kapinfo.CalculateDistanceInNm(gFirBoundaryFixMap["APELA"]) < FLIGHT_LEVEL_CHANGE_DISTANCE_NM && kapinfo.IsSouthBoundFlying())
		{
			if (kapinfo.DestinationAirport == "RJFF")
			{
				if (kapinfo.FinalAltitude != 25000 && kapinfo.TempAltitude != 25000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL250");
					return;
				}
			}
		}

		// near BESNA
		if (kapinfo.CalculateDistanceInNm(gFirBoundaryFixMap["BESNA"]) < FLIGHT_LEVEL_CHANGE_DISTANCE_NM && kapinfo.IsSouthBoundFlying())
		{
			if (kapinfo.DestinationAirport == "RJFF")
			{
				if (kapinfo.FinalAltitude != 25000 && kapinfo.TempAltitude != 25000)
				{
					SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "FL250");
					return;
				}
			}
		}

		// start of hand-off checks ------------------------------

		// near MUGUS
		if (kapinfo.CalculateDistanceInNm(gFirBoundaryFixMap["MUGUS"]) < HANDOFF_DISTANCE_NM && kapinfo.IsSouthBoundFlying())
		{
			SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "NEED_HAND_OFF");
			return;
		}

		// near ATOTI
		if (kapinfo.CalculateDistanceInNm(gFirBoundaryFixMap["ATOTI"]) < HANDOFF_DISTANCE_NM && kapinfo.IsSouthBoundFlying())
		{
			SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "NEED_HAND_OFF");
			return;
		}

		// near AGAVO
		if (kapinfo.CalculateDistanceInNm(gFirBoundaryFixMap["AGAVO"]) < HANDOFF_DISTANCE_NM && kapinfo.IsWestBoundFlying())
		{
			SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "NEED_HAND_OFF");
			return;
		}

		// near LAMEN
		if (kapinfo.CalculateDistanceInNm(gFirBoundaryFixMap["LAMEN"]) < HANDOFF_DISTANCE_NM && kapinfo.IsWestBoundFlying())
		{
			SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "NEED_HAND_OFF");
			return;
		}

		// near P2
		if (kapinfo.CalculateDistanceInNm(gFirBoundaryFixMap["P2"]) < HANDOFF_DISTANCE_NM && kapinfo.IsNorthBoundFlying())
		{
			SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "NEED_HAND_OFF");
			return;
		}

		// near MESOV
		if (kapinfo.CalculateDistanceInNm(gFirBoundaryFixMap["MESOV"]) < HANDOFF_DISTANCE_NM && kapinfo.IsNorthBoundFlying())
		{
			SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "NEED_HAND_OFF");
			return;
		}

		// near KANSU
		if (kapinfo.CalculateDistanceInNm(gFirBoundaryFixMap["KANSU"]) < HANDOFF_DISTANCE_NM && kapinfo.IsNorthBoundFlying())
		{
			SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "NEED_HAND_OFF");
			return;
		}

		// near ANDOL
		if (kapinfo.CalculateDistanceInNm(gFirBoundaryFixMap["ANDOL"]) < HANDOFF_DISTANCE_NM && kapinfo.IsEastBoundFlying())
		{
			SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "NEED_HAND_OFF");
			return;
		}

		// near IGRAS
		if (kapinfo.CalculateDistanceInNm(gFirBoundaryFixMap["IGRAS"]) < HANDOFF_DISTANCE_NM && kapinfo.IsSouthBoundFlying())
		{
			SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "NEED_HAND_OFF");
			return;
		}

		// near LANAT
		if (kapinfo.CalculateDistanceInNm(gFirBoundaryFixMap["LANAT"]) < HANDOFF_DISTANCE_NM && kapinfo.IsEastBoundFlying())
		{
			SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "NEED_HAND_OFF");
			return;
		}

		// near SAPRA
		if (kapinfo.CalculateDistanceInNm(gFirBoundaryFixMap["SAPRA"]) < HANDOFF_DISTANCE_NM && kapinfo.IsEastBoundFlying())
		{
			SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "NEED_HAND_OFF");
			return;
		}

		// near KALEK
		if (kapinfo.CalculateDistanceInNm(gFirBoundaryFixMap["KALEK"]) < HANDOFF_DISTANCE_NM && kapinfo.IsEastBoundFlying())
		{
			SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "NEED_HAND_OFF");
			return;
		}

		// near INVOK
		if (kapinfo.CalculateDistanceInNm(gFirBoundaryFixMap["INVOK"]) < HANDOFF_DISTANCE_NM && kapinfo.IsEastBoundFlying())
		{
			SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "NEED_HAND_OFF");
			return;
		}

		// near APELA
		if (kapinfo.CalculateDistanceInNm(gFirBoundaryFixMap["APELA"]) < HANDOFF_DISTANCE_NM && kapinfo.IsEastBoundFlying())
		{
			SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "NEED_HAND_OFF");
			return;
		}

		// near BESNA
		if (kapinfo.CalculateDistanceInNm(gFirBoundaryFixMap["BESNA"]) < HANDOFF_DISTANCE_NM && kapinfo.IsEastBoundFlying())
		{
			SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "NEED_HAND_OFF");
			return;
		}

		// near SAMDO
		if (kapinfo.CalculateDistanceInNm(gFirBoundaryFixMap["SAMDO"]) < HANDOFF_DISTANCE_NM && kapinfo.IsEastBoundFlying())
		{
			SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "NEED_HAND_OFF");
			return;
		}

		// near RUGMA
		if (kapinfo.CalculateDistanceInNm(gFirBoundaryFixMap["RUGMA"]) < HANDOFF_DISTANCE_NM && kapinfo.IsSouthBoundFlying())
		{
			SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "NEED_HAND_OFF");
			return;
		}

		// near ONIKU
		if (kapinfo.CalculateDistanceInNm(gFirBoundaryFixMap["ONIKU"]) < HANDOFF_DISTANCE_NM && kapinfo.IsEastBoundFlying())
		{
			SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "NEED_HAND_OFF");
			return;
		}

		// near BEDAR
		if (kapinfo.CalculateDistanceInNm(gFirBoundaryFixMap["BEDAR"]) < HANDOFF_DISTANCE_NM && kapinfo.IsEastBoundFlying())
		{
			SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "NEED_HAND_OFF");
			return;
		}
	}

	// end of hand-off checks ------------------------------

	// pre check (high priority) ----------------------------------------------------
	if (kapinfo.CurrentSquawk == "7500")
	{
		SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_RED, "%s", "HIJACK");
		return;
	}
	if (kapinfo.CurrentSquawk == "7600")
	{
		SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_RED, "%s", "RADIO_FAIL");
		return;
	}
	if (kapinfo.CurrentSquawk == "7700")
	{
		SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_RED, "%s", "EMERGENCY");
		return;
	}

	// ignore 50nm away from RKRR, if not in RKRR FIR
	if (!kapinfo.IsInRKRR() && kapinfo.GetDistanceFromRKRRBoundaryInNm() > 50.0)
	{
		return;
	}

	// flight type specific checks -------------------------------------------------
	if (flightType == CLEARANCE)
	{
		if (kapinfo.IsMoving())
		{
			SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "SET_SQ");
			return;
		}
	}

	if (flightType == PUSHBACK)
	{
		if (!kapinfo.IsSquawkCodeMatched())
		{
			string sq = string("SQ:") + kapinfo.PlanSquawk;
			SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", sq.c_str());
			return;
		}
	}

	if (flightType >= TAXI_TO_RUNWAY)
	{
		if (!kapinfo.IsSquawkCodeMatched())
		{
			string sq = string("SQ:") + kapinfo.PlanSquawk;
			SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", sq.c_str());
			return;
		}

		if (!kapinfo.isSquawkModeC)
		{
			if (flightType < TAXI_TO_GATE)
			{
				SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "SQ_C");
				return;
			}
		}
	}

	if (flightType == READY_FOR_DEP)
	{
		SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "READY_DEP");
		return;
	}

	if (flightType == DEPARTURE_ROLLING)
	{
	}

	if (flightType == CLIMBING)
	{
		// check scratch pad is empty
		if (!kapinfo.ScratchPadString.empty())
		{
			SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "CLR_SCRATCH");
			return;
		}
	}

	if (flightType == ARRIVAL)
	{
		if (kapinfo.Altitude < 13000 && !(kapinfo.IsClearedApproach() || kapinfo.IsClearedVisualApproach()))
		{
			SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "CLRD_APPR");
			return;
		}
	}

	if (flightType >= APPROACHING)
	{
		if (kapinfo.Altitude < 4000 && FlightPlan.GetTrackingControllerIsMe())
		{
			SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "CLRD_LAND");
			return;
		}
	}

	if (flightType == LANDING_ROLLING)
	{
		SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "SAY_TAXI");
		return;
	}

	if (flightType >= CRUISING)
	{
	}

	if (flightType == TAXI_TO_GATE)
	{
	}

	if (flightType == PARKED_AT_GATE)
	{
	}

	// -- advisories ----------------------------------------------------------------
	if (kapinfo.PlanSquawk == "2000" || kapinfo.PlanSquawk == "7000" || kapinfo.PlanSquawk == "0000" || kapinfo.PlanSquawk == "")
	{
		SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "CHANGE_SQ");
		return;
	}
	if (kapinfo.isVFR && !kapinfo.PlanSquawk.starts_with("12"))
	{
		SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "SET_VFR_SQ");
		return;
	}
	if (!kapinfo.isVFR && kapinfo.PlanSquawk.starts_with("12"))
	{
		SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "SET_IFR_SQ");
		return;
	}

	if (kapinfo.IsWestBoundPlan() && kapinfo.IsFinalOddLevel())
	{
		SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "NEED_EVEN_ALT");
		return;
	}

	if (kapinfo.IsEastBoundPlan() && kapinfo.IsFinalEvenLevel())
	{
		SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "NEED_ODD_ALT");
		return;
	}

	if (!kapinfo.isVFR && kapinfo.IsDestinationRKRR() && kapinfo.DestinationRunway.empty())
	{
		SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "NO_RWY");
		return;
	}

	if (flightType >= CRUISING)
	{
		double properAltitude = kapinfo.GetProperAltitudeForDestination();

		if (properAltitude > 0.1)
		{
			if (kapinfo.NeedExpeditedDescent())
			{
				SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "DES:%.0f", properAltitude / 100.0);
				return;
			}

			if (kapinfo.NeedDescent())
			{
				SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_DEFAULT, 0, "DES:%.0f", properAltitude / 100.0);
			}
		}
	}

	if (kapinfo.isHearingMyFrequency && !kapinfo.IsInRKRR() && !kapinfo.IsDestinationRKRR())
	{
		SetTag(sItemString, pColorCode, pRGB, TAG_COLOR_RGB_DEFINED, RGB_YELLOW, "%s", "HEAR_MY_FREQ");
		return;
	}
}