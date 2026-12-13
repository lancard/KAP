#include "KAPOccupiedRunways.h"
#include "KAPGlobals.h"
#include "KAPRadarScreen.h"

CKAPOccupiedRunways::CKAPOccupiedRunways(CKAPRadarScreen *screen, CKAPChecker *plugin)
	: m_screen(screen), m_plugin(plugin)
{
}

void CKAPOccupiedRunways::Draw(HDC hDC)
{

	std::unordered_map<std::string, std::string> approachRunways;
	m_plugin->GetApproachRunwayMapCopy(approachRunways);

	HPEN pen = CreatePen(PS_DOT, 1, RGB(255, 255, 0));
	HPEN oldPen = static_cast<HPEN>(SelectObject(hDC, pen));

	for (const auto &[callsign, runway] : approachRunways)
	{
		if (runway.empty() || !gRunwayMap.contains(runway) ||
			!gRunwayMap.contains(runway + "-OPPOSITE"))
		{
			continue;
		}

		POINT point1 = m_screen->ConvertCoordFromPositionToPixel(gRunwayMap[runway]);
		POINT point2 = m_screen->ConvertCoordFromPositionToPixel(gRunwayMap[runway + "-OPPOSITE"]);

		MoveToEx(hDC, point1.x, point1.y, nullptr);
		LineTo(hDC, point2.x, point2.y);
	}

	SelectObject(hDC, oldPen);
	DeleteObject(pen);
}
