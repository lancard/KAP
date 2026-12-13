#include "CKRWScreen.h"

using namespace Gdiplus;

CKRWScreen::CKRWScreen(CKRWPlugin *plugin)
{
	this->krwPlugin = plugin;

	left_top_pos.m_Latitude = 40.1145721996;
	left_top_pos.m_Longitude = 121.382279932;

	right_bottom_pos.m_Latitude = 30.8307337014;
	right_bottom_pos.m_Longitude = 133.069903877;
}

CKRWScreen::~CKRWScreen()
{
}


void CKRWScreen::OnAsrContentToBeClosed(void)
{
	delete this;
}

void CKRWScreen::OnRefresh(HDC hDC, int Phase)
{
	if (Phase == REFRESH_PHASE_AFTER_TAGS) {
		if (krwPlugin->hImage == NULL)
			return;

		POINT screen_left_top = ConvertCoordFromPositionToPixel(left_top_pos);
		POINT screen_right_bottom = ConvertCoordFromPositionToPixel(right_bottom_pos);

		HDC hMemDC = CreateCompatibleDC(hDC);
		HBITMAP hOldBitmap = (HBITMAP)SelectObject(hMemDC, krwPlugin->hImage);

		BLENDFUNCTION bf;

		bf.AlphaFormat = AC_SRC_ALPHA; // 비트맵 종류로 일반 비트맵의 경우 0, 32비트 비트맵의 경우 AC_SRC_ALPHA
		bf.BlendFlags = 0; // 무조건 0이어야 한다
		bf.BlendOp = AC_SRC_OVER; // 무조건 AC_SRC_OVER이어야 하고 원본과 대상 이미지를 합친다는 의미
		bf.SourceConstantAlpha = 30; // 투명도(투명 0 - 불투명 255)

		AlphaBlend(hDC, screen_left_top.x, screen_left_top.y, screen_right_bottom.x - screen_left_top.x, screen_right_bottom.y - screen_left_top.y, hMemDC, 0, 0, 640, 640, bf);

		SelectObject(hMemDC, hOldBitmap);
		DeleteDC(hMemDC);
	}
}
