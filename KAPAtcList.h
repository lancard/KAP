#pragma once

#include <string>
#include <vector>
#include "KAPChecker.h"

class CKAPRadarScreen;

class CKAPAtcList
{
public:
	CKAPAtcList(CKAPRadarScreen *screen, CKAPChecker *plugin);
	~CKAPAtcList();

	void Draw(HDC hDC);
	void OnMoveScreenObject(int objectType, const RECT &area);
	void OnDoubleClickScreenObject(int objectType, const POINT &point, int button);
	void SetFontPixelSize(int pixelSize);

private:
	CKAPRadarScreen *m_screen;
	CKAPChecker *m_plugin;
	HFONT m_font = nullptr;
	bool m_panelMoved = false;
	POINT m_panelPos = {0, 0};
	std::vector<std::string> m_lineCallsigns;
	int m_lineHeight = 0;
	int m_listTop = 0;
};
