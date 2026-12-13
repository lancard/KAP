#pragma once

#include "CKRWPlugin.h"

class CKRWScreen : public CRadarScreen
{
private:
	CKRWPlugin *krwPlugin;

	CPosition left_top_pos;
	CPosition right_bottom_pos;
public:
	CKRWScreen(CKRWPlugin *plugin);
	virtual ~CKRWScreen();

	virtual void OnAsrContentToBeClosed(void);
	virtual void OnRefresh(HDC hDC, int Phase);
};

