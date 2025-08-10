// OutputStatic.cpp: 구현 파일
//

#include "pch.h"
#include "Test_OutputStatic.h"
#include "OutputStatic.h"

#include "../../Common/Functions.h"
#include "../../Common/MemoryDC.h"

// COutputStatic

IMPLEMENT_DYNAMIC(COutputStatic, CStatic)

COutputStatic::COutputStatic()
{
	memset(&m_lf, 0, sizeof(LOGFONT));

	//m_scrollHelper = new CScrollHelper;
	//m_scrollHelper->AttachWnd(this);
}

COutputStatic::~COutputStatic()
{
	delete m_vscroll;
	//delete m_scrollHelper;
}


BEGIN_MESSAGE_MAP(COutputStatic, CStatic)
	ON_WM_ERASEBKGND()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_HSCROLL()
	ON_WM_VSCROLL()
	ON_WM_MOUSEHWHEEL()
	ON_WM_MOUSEWHEEL()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_CHAR()
	ON_WM_KEYDOWN()
	ON_COMMAND_RANGE(menu_show_log, menu_copy_to_clipboard, OnPopupMenu)
	ON_WM_CONTEXTMENU()
	ON_WM_MOUSEMOVE()
	ON_WM_RBUTTONUP()
END_MESSAGE_MAP()



// COutputStatic 메시지 처리기

	//기본 글자색으로 한 줄 추가
int	COutputStatic::add(LPCTSTR lpszFormat, ...)
{
	//CString으로 변환
	CString new_text;
	va_list args;
	va_start(args, lpszFormat);
	new_text.FormatV(lpszFormat, args);

	return add(m_cr_text, new_text);
}

int	COutputStatic::add(COLORREF cr, LPCTSTR lpszFormat, ...)
{
	if (m_hWnd == NULL)
		return -1;

	if (cr == -1)
		cr = m_cr_text;

	//CString으로 변환
	CString new_text;
	va_list args;
	va_start(args, lpszFormat);
	new_text.FormatV(lpszFormat, args);

	//만약 텍스트의 맨 앞에 \n이 붙어 있으면 이전 로그 라인과 라인을 구분하기 위함인데
	//그냥 기록하면 시간정보를 출력한 후 라인이 변경된다.
	//text의 맨 앞에 \n이 있다면 먼저 처리해준다.
	int i;
	int linefeed_count = 0;
	bool skip_time_info = false;

	for (i = 0; i < new_text.GetLength(); i++)
	{
		if (new_text[i] == '\n')
			linefeed_count++;
		else
			break;
	}

	//new_text의 앞부분에 있는 '\n'을 제외한 나머지 문자열
	new_text = new_text.Mid(linefeed_count);

	if (linefeed_count == 0 && new_text.IsEmpty())
	{
		m_data.push_back(CTextData(_T(""), cr));
	}
	else
	{
		for (i = 0; i < linefeed_count; i++)
		{
			m_data.push_back(CTextData(_T(""), cr));
		}
	}

	//m_show_time = true일때 첫 컬럼인 경우에만 시간값을 출력한다.
	if (m_show_time)
	{
	}

	CString time_str;

	if (m_show_time && !skip_time_info)
	{
		SYSTEMTIME	t;

		::GetLocalTime(&t);
		time_str.Format(_T("%d-%02d-%02d %02d:%02d:%02d(%03d) "), t.wYear, t.wMonth, t.wDay, t.wHour, t.wMinute, t.wSecond, t.wMilliseconds);
	}

	m_data.push_back(CTextData(time_str + _T(" ") + new_text, cr));
	//m_scrollHelper->SetDisplaySize(1000, 2000);// 1701, m_data.size()* m_line_height);
	//if (m_auto_scroll)
	//{
	//	if (!scroll_up(false))
	//		Invalidate();
	//}

	//m_vscroll->SetScrollRange(0, (m_data.size() - 1) * m_line_height);
	//m_vscroll->SetScrollPos((m_data.size() - 1) * m_line_height);


	CRect rc;
	GetClientRect(rc);

	SCROLLINFO si;

	ZeroMemory(&si, sizeof(SCROLLINFO));
	si.cbSize = sizeof(SCROLLINFO);
	si.nMin = 0;
	si.nMax = m_data.size() * m_line_height - rc.Height();
	si.fMask = SIF_RANGE | SIF_PAGE;
	si.nPage = m_line_height * 10;
	//si.nPos = 0;
	//si.nTrackPos = 0;

	//자동 스크롤이 true이면 맨 끝으로 스크롤시킨다.
	if (m_auto_scroll && !m_is_thumb_tracking)
	{
		if (si.nMax - m_scroll_pos > 0)
			//m_scroll_pos -= m_line_height;
			m_scroll_pos = m_data.size() * -m_line_height + rc.Height();

		si.nPos = -1 * m_scroll_pos;// (m_data.size() - 0)* m_line_height - rc.Height();
		si.nTrackPos = -1 * m_scroll_pos;// m_data.size() * m_line_height - rc.Height();
		si.fMask |= SIF_POS | SIF_TRACKPOS;
	}

	m_vscroll->SetScrollInfo(&si);

	Invalidate();

	return 0;
}


void COutputStatic::PreSubclassWindow()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.

	//왜 화살표가 표시되지 않을까. 정적으로, 동적으로 생성해도 화살표가 표시되지 않고있음.
	m_vscroll = new CScrollBar();
	m_vscroll->Create(WS_CHILD | WS_VISIBLE | SB_VERT, CRect(0, 0, 10, 100), this, 12345);
	m_vscroll->ModifyStyle(0, SB_VERT | SB_LINEUP | SB_PAGEUP, SB_VERT | SB_LINEUP | SB_PAGEUP);

	//ShowScrollBar(SB_VERT);
	//ShowScrollBar(SB_HORZ);
	m_vscroll->EnableScrollBarCtrl(SB_VERT);
	m_vscroll->ShowWindow(SW_SHOW);



	CFont* font = GetFont();
	if (font == NULL)
		font = GetParent()->GetFont();

	if (font != NULL)
		font->GetObject(sizeof(m_lf), &m_lf);
	else
		GetObject(GetStockObject(SYSTEM_FONT), sizeof(m_lf), &m_lf);

	reconstruct_font();

	CStatic::PreSubclassWindow();
}


BOOL COutputStatic::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	if (pMsg->message == WM_KEYDOWN)
	{
		switch (pMsg->wParam)
		{
		case VK_END :
			if (0x8000 == (GetKeyState(VK_CONTROL) & 0x8000))
			{
				m_auto_scroll = false;
			}
			break;
		}
	}
	else if (pMsg->message == WM_MOUSEWHEEL)
	{
		//TRACE( "wheel on richedit ptm: %d\n", pMsg->wParam );
		if ((int)(pMsg->wParam) > 0)
			scroll_up(true);// LineScroll(-m_nScrollSize);
		else
			scroll_up(false);// LineScroll(m_nScrollSize);
		return true;
	}

	return CStatic::PreTranslateMessage(pMsg);
}

void COutputStatic::reconstruct_font()
{
	m_font.DeleteObject();
	BOOL bCreated = m_font.CreateFontIndirect(&m_lf);

	line_spacing(m_line_spacing);

	Invalidate();

	ASSERT(bCreated);
}

COutputStatic& COutputStatic::font_name(TCHAR* sfontname)
{
	_tcscpy_s(m_lf.lfFaceName, _countof(m_lf.lfFaceName), sfontname);
	reconstruct_font();

	return *this;
}

COutputStatic& COutputStatic::font_size(int nSize)
{
	HDC hDC = GetDC()->GetSafeHdc();
	m_lf.lfHeight = -MulDiv(nSize, GetDeviceCaps(hDC, LOGPIXELSY), 72);
	::ReleaseDC(m_hWnd, hDC);
	reconstruct_font();

	return *this;
}

COutputStatic& COutputStatic::font_bold(bool bBold)
{
	m_lf.lfWeight = (bBold ? FW_BOLD : FW_NORMAL);
	reconstruct_font();

	return *this;
}

void COutputStatic::set_align(int align)
{
	m_align = align;
}

//라인 간격
void COutputStatic::line_spacing(double line_space)
{
	m_line_height = -(double)m_lf.lfHeight * line_space;
}

//별도의 색상이 지정되지 않았을 경우 사용될 기본 글자색 설정
void COutputStatic::text_color(COLORREF text_color)
{
	m_cr_text = text_color;
	Invalidate();
}

void COutputStatic::back_color(COLORREF back_color)
{
	m_cr_back = back_color;
	Invalidate();
}

BOOL COutputStatic::OnEraseBkgnd(CDC* pDC)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	return FALSE;
	return CStatic::OnEraseBkgnd(pDC);
}


void COutputStatic::OnPaint()
{
	CPaintDC dc1(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CStatic::OnPaint()을(를) 호출하지 마십시오.

	CRect rc;

	GetClientRect(rc);

	CMemoryDC dc(&dc1, &rc);

	//CRect rect(m_szMargin.cx, m_szMargin.cy + m_scroll_pos, m_szMargin.cx + m_szTile.cx, m_szMargin.cy + m_szTile.cy + m_scroll_pos);
	CRect rect(0, m_scroll_pos, rc.right, m_scroll_pos + m_line_height);

	GetClientRect(rc);

	dc.SetBkMode(TRANSPARENT);
	dc.FillSolidRect(rc, m_cr_back);

	CFont* pOldFont;
	pOldFont = (CFont*)dc.SelectObject(&m_font);

	for (int i = 0; i < m_data.size(); i++)
	{
		if (rect.bottom > rc.top &&
			rect.top < rc.bottom)
		{
			//TRACE(_T("%d draw\n"), i);
			CTextData data = m_data[i];

			if (find_index(m_selected, i) >= 0)
				dc.FillSolidRect(rect, RGB(192, 192, 255));

			dc.SetTextColor(data.cr);
			dc.DrawText(data.text, rect, DT_LEFT | DT_TOP);
		}
		else
		{
			//TRACE(_T("%d skip\n"), i);
		}

		rect.OffsetRect(0, m_line_height);
	}

	//자동 스크롤이 아닌 경우 우측 하단에 아래 화살표를 클릭하면
	//맨 마지막 라인으로 자동 스크롤되도록 하는 가상 버튼을 그려준다.
	if (!m_auto_scroll)// && m_be_in_rect_auto_scroll)
	{
		//dc.FillSolidRect(m_rect_auto_scroll, RGB(232, 232, 232));
		//dc.DrawText(_T("S"), m_rect_auto_scroll, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
		LOGBRUSH lb;

		lb.lbStyle = BS_SOLID;
		lb.lbColor = (m_be_in_rect_auto_scroll ? RGB(255, 0, 0) : RGB(255, 212, 212));

		CPen pen(PS_GEOMETRIC | PS_ENDCAP_ROUND | PS_JOIN_MITER | PS_SOLID, 2, &lb);
		CPen* pOldPen = (CPen*)dc.SelectObject(&pen);
		CRect r = m_rect_auto_scroll;
		CPoint cp = r.CenterPoint();

		//세로선
		dc.MoveTo(cp.x, cp.y - 5);
		dc.LineTo(cp.x, cp.y + 10);

		//세로선 하단에서 좌상 대각선
		dc.MoveTo(cp.x, cp.y + 10);
		dc.LineTo(cp.x - 6, cp.y + 10 - 6);

		//세로선 하단에서 우상 대각선
		dc.MoveTo(cp.x, cp.y + 10);
		dc.LineTo(cp.x + 6, cp.y + 10 - 6);

		//하단 수평선
		dc.MoveTo(cp.x - 8, cp.y + 13);
		dc.LineTo(cp.x + 8, cp.y + 13);

		dc.SelectObject(pOldPen);
		pen.DeleteObject();
	}

	dc.SelectObject(pOldFont);
}

void COutputStatic::OnSize(UINT nType, int cx, int cy)
{
	CStatic::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (!m_hWnd)
		return;

	//m_scrollHelper->OnSize(nType, cx, cy);
	CRect rc;
	GetClientRect(rc);

	int vscroll_cx = 16;	//GetSystemMetrics(SM_CXVSCROLL)
	m_vscroll->MoveWindow(rc.right - vscroll_cx, rc.top, rc.right, rc.bottom);

	//auto_scroll로 전환하는 기능의 32x32 크기의 가상 버튼을 그려준다.
	m_rect_auto_scroll.SetRect(	rc.right - vscroll_cx - 4 - 32, rc.bottom - 4 - 32,
								rc.right - vscroll_cx - 4, rc.bottom - 4);

	Invalidate();
}

void COutputStatic::set_scroll_pos(int pos)
{

}

void COutputStatic::recalculate_scroll_size()
{

}

bool COutputStatic::scroll_up(bool up)
{
	//0번째 라인부터 표시되고 있다면 더 이상 위로 스크롤 안됨
	if (up && m_scroll_pos >= 0)
	{
		m_scroll_pos = 0;
		return false;
	}

	CRect rc;
	GetClientRect(rc);

	TRACE(_T("count = %d, m_scroll_pos = %d, rc.h = %d, total_scroll = %d\n"),
		m_data.size(), m_scroll_pos, rc.Height(), (m_data.size() - 0) * m_line_height);

	//n-1번째 라인이 rc내부에 표시되고 있다면 더 이상 아래로 스크롤 안됨
	if (!up && ((m_data.size()) * m_line_height) + m_scroll_pos <= rc.Height())
		return false;

	m_scroll_pos = m_scroll_pos + (up ? m_line_height : -m_line_height);


	//rc의 높이가 모든 데이터를 다 표시한다면 스크롤하지 않는다.
	if (rc.Height() >= m_data.size() * m_line_height)
		m_scroll_pos = 0;

	m_vscroll->SetScrollPos(-m_scroll_pos);
	//TRACE(_T("m_scroll_pos = %d\n"), m_scroll_pos);

	//scroll up을 했다면 자동 스크롤을 중지시킨다.
	if (up)
		m_auto_scroll = false;

	Invalidate();

	return true;
}


void COutputStatic::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	//m_scrollHelper->OnHScroll(nSBCode, nPos, pScrollBar);
	CStatic::OnHScroll(nSBCode, nPos, pScrollBar);
}


void COutputStatic::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if (pScrollBar == m_vscroll)
	{
		TRACE(_T("sbcode = %d, pos = %d\n"), nSBCode, nPos);

		m_is_thumb_tracking = false;

		switch (nSBCode)
		{
		case SB_LINEUP :
			m_scroll_pos -= m_line_height;
			break;
		case SB_LINEDOWN :
			m_scroll_pos += m_line_height;
			break;
		case SB_THUMBTRACK:
			m_is_thumb_tracking = true;
			break;
		default:
			return;
		}
		/*
		SCROLLINFO si;

		ZeroMemory(&si, sizeof(SCROLLINFO));
		si.cbSize = sizeof(SCROLLINFO);
		si.nMin = 0;
		si.nMax = m_data.size() * m_line_height;
		si.fMask = SIF_ALL;// SIF_RANGE | SIF_PAGE;
		si.nPage = m_line_height;
		si.nPos = nPos;
		si.nTrackPos = nPos;
		m_vscroll->SetScrollInfo(&si);
		*/
		m_vscroll->SetScrollPos(nPos);
		m_scroll_pos = -1 * nPos;
		Invalidate();
	}
	//m_scrollHelper->OnVScroll(nSBCode, nPos, pScrollBar);
	CStatic::OnVScroll(nSBCode, nPos, pScrollBar);
}


void COutputStatic::OnMouseHWheel(UINT nFlags, short zDelta, CPoint pt)
{
	// 이 기능을 사용하려면 Windows Vista 이상이 있어야 합니다.
	// _WIN32_WINNT 기호는 0x0600보다 크거나 같아야 합니다.
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CStatic::OnMouseHWheel(nFlags, zDelta, pt);
}


BOOL COutputStatic::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	//BOOL wasScrolled = m_scrollHelper->OnMouseWheel(nFlags, zDelta, pt);
	//return wasScrolled;
	return CStatic::OnMouseWheel(nFlags, zDelta, pt);
}


void COutputStatic::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if (!m_auto_scroll && m_be_in_rect_auto_scroll)
	{
		m_auto_scroll = true;
	}
	else
	{
		int selected = (point.y - m_scroll_pos) / m_line_height;

		if (selected >= 0 && selected < m_data.size())
		{
			m_auto_scroll = false;

			//선택 기능은 shift에 의한 범위 선택만 지원하고
			//ctrl에 의한 개별 선택/해제 기능까지는 굳이 지원하지 않는다.
			if (IsShiftPressed() && m_last_selected >= 0)
			{
				for (int i = MIN(m_last_selected, selected); i <= MAX(m_last_selected, selected); i++)
				{
					if (find_index(m_selected, i) < 0)
						m_selected.push_back(i);
				}

				m_last_selected = selected;
			}
			else
			{
				m_selected.clear();
				m_selected.push_back(selected);
					m_last_selected = selected;
			}
		}
	}

	Invalidate();

	CStatic::OnLButtonDown(nFlags, point);
}


void COutputStatic::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CStatic::OnLButtonUp(nFlags, point);
}


void COutputStatic::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CStatic::OnChar(nChar, nRepCnt, nFlags);
}


void COutputStatic::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CStatic::OnKeyDown(nChar, nRepCnt, nFlags);
}


void COutputStatic::OnContextMenu(CWnd* pWnd, CPoint point)
{
	if (!m_use_popup_menu)
		return;

	CMenu menu;
	CMenu* pMenu;

	menu.CreatePopupMenu();

	menu.AppendMenu(MF_STRING, menu_show_log, _T("로그 표시"));
	menu.CheckMenuItem(menu_show_log, m_show_log ? MF_CHECKED : MF_UNCHECKED);

	menu.AppendMenu(MF_STRING, menu_show_timeinfo, _T("시간 표시"));
	menu.CheckMenuItem(menu_show_timeinfo, m_show_time ? MF_CHECKED : MF_UNCHECKED);

	menu.AppendMenu(MF_SEPARATOR);

	menu.AppendMenu(MF_STRING, menu_auto_scroll, _T("자동 스크롤"));
	menu.CheckMenuItem(menu_auto_scroll, m_auto_scroll ? MF_CHECKED : MF_UNCHECKED);

	menu.AppendMenu(MF_SEPARATOR);

	menu.AppendMenu(MF_STRING, menu_clear_all, _T("모두 지우기(&L)"));

	menu.AppendMenu(MF_SEPARATOR);

	menu.AppendMenu(MF_STRING, menu_copy_to_clipboard, _T("복사(&C)"));


	menu.TrackPopupMenu(TPM_LEFTALIGN, point.x, point.y, this);
	menu.DestroyMenu();
}

void COutputStatic::OnPopupMenu(UINT nMenuID)
{
	switch (nMenuID)
	{
	case menu_show_log :
		m_show_log = !m_show_log;
		break;
	case menu_show_timeinfo:
		m_show_time = !m_show_time;
		break;
	case menu_auto_scroll :
		m_auto_scroll = !m_auto_scroll;
		break;
	case menu_clear_all :
		m_data.clear();
		m_selected.clear();
		m_scroll_pos = 0;
		
		SCROLLINFO si;

		ZeroMemory(&si, sizeof(SCROLLINFO));
		si.cbSize = sizeof(SCROLLINFO);
		si.nMin = 0;
		si.nMax = 0;
		si.fMask = SIF_RANGE | SIF_PAGE;
		si.nPage = m_line_height * 10;
		m_vscroll->SetScrollInfo(&si);

		Invalidate();
		break;
	case menu_copy_to_clipboard :
		break;
	}
}


void COutputStatic::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if (!m_auto_scroll && !m_be_in_rect_auto_scroll && m_rect_auto_scroll.PtInRect(point))
	{
		m_be_in_rect_auto_scroll = true;
		Invalidate();
	}
	else if (m_be_in_rect_auto_scroll && !m_rect_auto_scroll.PtInRect(point))
	{
		m_be_in_rect_auto_scroll = false;
		Invalidate();
	}


	CStatic::OnMouseMove(nFlags, point);
}


void COutputStatic::OnRButtonUp(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	//선택된 항목이 1개 또는 없다면 오른쪽 버튼 클릭한 항목을 선택항목으로 표시한 후 팝업메뉴를 띠우자.
	if (m_selected.size() < 2)
	{
		m_selected.clear();

		int selected = (point.y - m_scroll_pos) / m_line_height;

		if (selected >= 0 && selected < m_data.size())
		{
			m_auto_scroll = false;
			m_selected.push_back(selected);
		}
	}

	CStatic::OnRButtonUp(nFlags, point);
}
