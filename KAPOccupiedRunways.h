#pragma once

#include "KAPChecker.h"

class CKAPRadarScreen;

class CKAPOccupiedRunways
{
public:
	CKAPOccupiedRunways(CKAPRadarScreen *screen, CKAPChecker *plugin);
	void Draw(HDC hDC);

private:
	CKAPRadarScreen *m_screen;
	CKAPChecker *m_plugin;
};
