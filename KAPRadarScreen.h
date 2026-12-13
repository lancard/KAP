#pragma once

#include <memory>
#include "KAPChecker.h"

class CKAPAtcList;
class CKAPOccupiedRunways;

class CKAPRadarScreen : public EuroScopePlugIn::CRadarScreen
{
public:
	explicit CKAPRadarScreen(CKAPChecker *plugin);
	~CKAPRadarScreen();

	void OnAsrContentToBeClosed() override;
	void OnRefresh(HDC hDC, int Phase) override;
	void OnMoveScreenObject(int objectType, const char *objectId, POINT point, RECT area, bool released) override;
	void OnDoubleClickScreenObject(int objectType, const char *objectId, POINT point, RECT area, int button) override;

	void SetFontPixelSize(int pixelSize);

private:
	CKAPChecker *m_plugin;
	std::unique_ptr<CKAPAtcList> m_atcList;
	std::unique_ptr<CKAPOccupiedRunways> m_occupiedRunways;
};
