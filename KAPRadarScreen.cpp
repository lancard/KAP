#include "KAPRadarScreen.h"
#include "KAPAtcList.h"
#include "KAPOccupiedRunways.h"
#include "KAPWeatherRadar.h"
#include <cstdlib>

CKAPRadarScreen::CKAPRadarScreen(CKAPChecker *plugin)
	: m_plugin(plugin),
	  m_atcList(std::make_unique<CKAPAtcList>(this, plugin)),
	  m_occupiedRunways(std::make_unique<CKAPOccupiedRunways>(this, plugin)),
	  m_weatherRadar(std::make_unique<CKAPWeatherRadar>(this))
{
	const char *fontSize = plugin->GetDataFromSettings("ATCListFontSize");
	SetFontPixelSize(fontSize ? std::atoi(fontSize) : 11);
	plugin->RegisterRadarScreen(this);
}

CKAPRadarScreen::~CKAPRadarScreen() = default;

void CKAPRadarScreen::OnAsrContentToBeClosed()
{
	m_plugin->UnregisterRadarScreen(this);
	delete this;
}

void CKAPRadarScreen::OnRefresh(HDC hDC, int Phase)
{
	if (Phase == EuroScopePlugIn::REFRESH_PHASE_BEFORE_TAGS)
		m_weatherRadar->Draw(hDC);

	if (Phase != EuroScopePlugIn::REFRESH_PHASE_AFTER_TAGS)
		return;

	m_atcList->Draw(hDC);
	m_occupiedRunways->Draw(hDC);
}

void CKAPRadarScreen::OnMoveScreenObject(
	int objectType,
	const char *objectId,
	POINT point,
	RECT area,
	bool released)
{
	m_atcList->OnMoveScreenObject(objectType, area);
}

void CKAPRadarScreen::OnDoubleClickScreenObject(
	int objectType,
	const char *objectId,
	POINT point,
	RECT area,
	int button)
{
	m_atcList->OnDoubleClickScreenObject(objectType, point, button);
}

void CKAPRadarScreen::SetFontPixelSize(int pixelSize)
{
	m_atcList->SetFontPixelSize(pixelSize);
}

bool CKAPRadarScreen::SetWeatherImageData(const std::string &imageData)
{
	return m_weatherRadar->SetImageData(imageData);
}
