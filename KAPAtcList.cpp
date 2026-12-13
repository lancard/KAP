#include "KAPAtcList.h"
#include "KAPGlobals.h"
#include "KAPRadarScreen.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

constexpr int ObjectAtcPanel = 17777;

struct ControllerEntry
{
	std::string callsign;
	std::string text;
	int rank;
	int typeRank;
	bool isObserver;
};

int GetCallsignRank(const std::string &callsign)
{
	if (callsign.rfind("RK", 0) == 0)
		return 0;
	if (callsign.rfind("ZK", 0) == 0)
		return 1;
	return 2;
}

std::string GetCallsignSuffix(const std::string &callsign)
{
	size_t position = callsign.find_last_of('_');
	return position == std::string::npos ? "" : callsign.substr(position + 1);
}

int GetTypeRank(const std::string &suffix)
{
	if (suffix == "CTR")
		return 0;
	if (suffix == "APP" || suffix == "DEP")
		return 1;
	if (suffix == "TWR")
		return 2;
	if (suffix == "GND")
		return 3;
	if (suffix == "DEL")
		return 4;
	if (suffix == "ATIS")
		return 5;
	return 6;
}

std::vector<ControllerEntry> CollectControllers(CKAPChecker *plugin)
{
	std::vector<ControllerEntry> list;
	std::unordered_map<std::string, std::vector<int>> frequencyMap;
	{
		std::lock_guard<std::mutex> lock(gCallsignFrequencyMapMutex);
		frequencyMap = gCallsignFrequencyMap;
	}

	for (EuroScopePlugIn::CController controller = plugin->ControllerSelectFirst();
		 controller.IsValid();
		 controller = plugin->ControllerSelectNext(controller))
	{
		std::string callsign = controller.GetCallsign();
		std::string id = controller.GetPositionId();
		std::string suffix = GetCallsignSuffix(callsign);
		int primaryKHz = static_cast<int>(
			std::lround(controller.GetPrimaryFrequency() * 1000.0));

		std::string monitoring;
		auto frequency = frequencyMap.find(callsign);
		if (frequency != frequencyMap.end())
		{
			for (int kHz : frequency->second)
			{
				if (kHz == primaryKHz)
					continue;
				if (!monitoring.empty())
					monitoring += ",";
				monitoring += FormatKHzAsString(kHz);
			}
		}

		char buffer[256];
		if (monitoring.empty())
		{
			snprintf(buffer, sizeof(buffer), "%3s %.3f %s - %s",
					 id.c_str(), controller.GetPrimaryFrequency(),
					 callsign.c_str(), controller.GetFullName());
		}
		else
		{
			snprintf(buffer, sizeof(buffer), "%3s %.3f %s (M: %s) - %s",
					 id.c_str(), controller.GetPrimaryFrequency(),
					 callsign.c_str(), monitoring.c_str(), controller.GetFullName());
		}

		list.push_back({callsign,
						buffer,
						GetCallsignRank(callsign),
						GetTypeRank(suffix),
						suffix == "OBS"});
	}

	std::sort(
		list.begin(),
		list.end(),
		[](const ControllerEntry &left, const ControllerEntry &right)
		{
			if (left.isObserver != right.isObserver)
				return !left.isObserver;
			if (left.rank != right.rank)
				return left.rank < right.rank;
			if (left.typeRank != right.typeRank)
				return left.typeRank < right.typeRank;
			return left.callsign < right.callsign;
		});

	return list;
}

CKAPAtcList::CKAPAtcList(CKAPRadarScreen *screen, CKAPChecker *plugin)
	: m_screen(screen), m_plugin(plugin)
{
	const char *fontSize = plugin->GetDataFromSettings("ATCListFontSize");
	SetFontPixelSize(fontSize ? std::atoi(fontSize) : 11);
}

CKAPAtcList::~CKAPAtcList()
{
	if (m_font)
		DeleteObject(m_font);
}

void CKAPAtcList::SetFontPixelSize(int pixelSize)
{
	if (m_font)
		DeleteObject(m_font);

	m_font = CreateFontA(
		-pixelSize, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
		DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY, FIXED_PITCH | FF_MODERN, "Consolas");

	std::string value = std::to_string(pixelSize);
	m_plugin->SaveDataToSettings(
		"ATCListFontSize", "ATC List Font Size", value.c_str());
}

void CKAPAtcList::OnMoveScreenObject(int objectType, const RECT &area)
{
	if (objectType != ObjectAtcPanel)
		return;

	m_panelPos = {area.left, area.top};
	m_panelMoved = true;
	m_screen->RequestRefresh();
}

void CKAPAtcList::OnDoubleClickScreenObject(int objectType, const POINT &point, int button)
{
	if (objectType != ObjectAtcPanel || m_lineHeight <= 0 || point.y < m_listTop)
		return;

	int index = (point.y - m_listTop) / m_lineHeight;
	if (index < 0 || index >= static_cast<int>(m_lineCallsigns.size()))
		return;

	const std::string &callsign = m_lineCallsigns[index];
	if (button == EuroScopePlugIn::BUTTON_RIGHT)
	{
		m_plugin->RequestControllerInfo(callsign);
		return;
	}

	m_plugin->DisplayUserMessage(
		callsign.c_str(), "SYSTEM", "(Type here)",
		true, true, true, false, false);
}

void CKAPAtcList::Draw(HDC hDC)
{

	std::vector<ControllerEntry> controllers = CollectControllers(m_plugin);

	int oldBackgroundMode = SetBkMode(hDC, TRANSPARENT);
	COLORREF oldColor = GetTextColor(hDC);
	HFONT oldFont = static_cast<HFONT>(SelectObject(hDC, m_font));

	TEXTMETRIC textMetric;
	GetTextMetrics(hDC, &textMetric);
	const int lineHeight = textMetric.tmHeight;
	const char *emptyText = "no ATC";
	const bool isEmpty = controllers.empty();

	int panelWidth = 0;
	if (isEmpty)
	{
		SIZE size;
		GetTextExtentPoint32A(
			hDC, emptyText, static_cast<int>(strlen(emptyText)), &size);
		panelWidth = size.cx;
	}
	else
	{
		for (const ControllerEntry &entry : controllers)
		{
			SIZE size;
			GetTextExtentPoint32A(
				hDC, entry.text.c_str(), static_cast<int>(entry.text.size()), &size);
			panelWidth = (std::max)(panelWidth, static_cast<int>(size.cx));
		}
	}

	int panelHeight = (isEmpty ? 1 : static_cast<int>(controllers.size())) * lineHeight;
	RECT panel;
	if (!m_panelMoved)
	{
		RECT radar = m_screen->GetRadarArea();
		panel = {
			radar.right - panelWidth,
			radar.top,
			radar.right,
			radar.top + panelHeight};
	}
	else
	{
		panel = {
			m_panelPos.x,
			m_panelPos.y,
			m_panelPos.x + panelWidth,
			m_panelPos.y + panelHeight};
	}

	m_lineHeight = lineHeight;
	m_listTop = panel.top;
	m_lineCallsigns.clear();
	for (const ControllerEntry &entry : controllers)
		m_lineCallsigns.push_back(entry.callsign);

	HBRUSH background = CreateSolidBrush(RGB(40, 40, 40));
	FillRect(hDC, &panel, background);
	DeleteObject(background);
	m_screen->AddScreenObject(
		ObjectAtcPanel, "ATC_PANEL", panel, true, "Drag me");

	if (isEmpty)
	{
		SetTextColor(hDC, RGB(220, 220, 220));
		RECT line = {panel.left, panel.top, panel.right, panel.top + lineHeight};
		DrawTextA(
			hDC, emptyText, -1, &line,
			DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
	}
	else
	{
		int y = panel.top;
		for (const ControllerEntry &entry : controllers)
		{
			COLORREF color =
				entry.isObserver ? RGB(140, 140, 140) : entry.typeRank == 5 ? RGB(130, 150, 170)
													: entry.rank == 0		? RGB(255, 215, 0)
													: entry.rank == 1		? RGB(160, 255, 160)
																			: RGB(220, 220, 220);

			SetTextColor(hDC, color);
			RECT line = {panel.left, y, panel.right, y + lineHeight};
			DrawTextA(
				hDC, entry.text.c_str(), -1, &line,
				DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
			y += lineHeight;
		}
	}

	SelectObject(hDC, oldFont);
	SetTextColor(hDC, oldColor);
	SetBkMode(hDC, oldBackgroundMode);
}
