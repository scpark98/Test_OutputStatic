#pragma once

/*
* scpark 20231129
* 로그 등을 출력하는 용도로 기존 CRichEditCtrlEx를 사용했으나
* 맨 마지막을 SetSel하고 이를 ReplaceSel을 하여 출력하는 방식이다보니
* 로그가 계속 추가되는 상태에서는 스크롤 및 텍스트 선택 등이 힘들다.
* 이 COutputStatic은 텍스트를 직접 그려주고 스크롤도 제어 가능하게 위해 제작.
* 단, 한 라인은 하나의 색상으로만 표시되고
* CEdit과 같이 철자 단위의 선택은 불가능하지만
* 라인 단위로는 클립보드에 복사할 수 있다.
*/

#include <vector>
#include <deque>

//라인 단위의 텍스트를 저장하는 클래스
//align까지 저장할 경우 DWORD의 24비트는 컬러, 8비트는 align, bold, italic 등을 저장할 순 있으나
//우선 이 기능은 보류.
//
class CTextData
{
public:
	CTextData(CString _text, COLORREF _cr = -1)
	{
		text = _text;
		cr = _cr;
	}

	CString		text;
	COLORREF	cr;
};

// COutputStatic
//class CScrollHelper;    // Forward class declaration.

class COutputStatic : public CStatic
{
	DECLARE_DYNAMIC(COutputStatic)

public:
	COutputStatic();
	virtual ~COutputStatic();

	//CScrollHelper* m_scrollHelper;

	//기본 글자색으로 한 줄 추가
	int			add(LPCTSTR lpszFormat, ...);

	//지정 글자색으로 한 줄 추가
	int			add(COLORREF cr, LPCTSTR lpszFormat, ...);

	//마지막 라인의 데이터에 텍스트 append
	int			append(LPCTSTR lpszFormat, ...);

	int			get_total_lines() { return m_data.size(); }

	void		clear_all();

	void		show_time_string(bool show = true) { m_show_time = show; }

	//align
	//DT_LEFT, DT_CENTER, DT_RIGHT
	int			get_align() { return m_align; }
	void		set_align(int align);

	//라인 간격
	void		line_spacing(double line_space);

	//color
	//별도의 색상이 지정되지 않았을 경우 사용될 기본 글자색 설정
	void		text_color(COLORREF text_color);
	void		back_color(COLORREF back_color);

	//font 관련
	virtual		COutputStatic& font_name(TCHAR* sfontname);
	virtual		COutputStatic& font_size(int nSize);
	virtual		COutputStatic& font_bold(bool bBold = true);

protected:
	std::vector<CTextData> m_data;

	COLORREF	m_cr_text = RGB(128, 128, 128);// ::GetSysColor(COLOR_BTNTEXT);
	COLORREF	m_cr_back = ::GetSysColor(COLOR_WINDOW);
	bool		m_show_log;
	bool		m_show_time;

	int			m_align = DT_LEFT;


	LOGFONT		m_lf;
	CFont		m_font;
	int			m_nDefaultHeight;
	void		UpdateSurface();
	void		reconstruct_font();

	//스크롤 기능 관련
	bool		m_auto_scroll = true;
	bool		m_is_thumb_tracking = false;
	int			m_scroll_pos = 0;
	int			m_scroll_total;
	int			m_line_height;
	double		m_line_spacing = 1.5;
	int			m_per_line;
	int			m_max_line;

	void		set_scroll_pos(int pos);
	void		recalculate_scroll_size();
	bool		scroll_up(bool up);

	CRect		m_rect_auto_scroll;					//이 영역에 버튼이 표시되고 이를 누르면 m_auto_scroll을 true로 만든다.
	bool		m_be_in_rect_auto_scroll = false;	//해당 영역에 마우스가 들어왔는지

	CScrollBar *m_vscroll;


	//선택 관련
	std::deque<int>	 m_selected;
	int			m_last_selected = -1;	//마지막 선택한 항목(범위 선택시 필요)

	//팝업 메뉴
	enum CONTEXT_MENU
	{
		menu_show_log = WM_USER + 1234,
		menu_show_timeinfo,
		menu_auto_scroll,
		menu_clear_all,
		menu_copy_to_clipboard,
		menu_save_all,					//전체 로그 파일로 저장
		menu_save_selected,				//선택 로그만 파일로 저장
	};

	bool			m_use_popup_menu = true;
	void			use_popup_menu(bool use) { m_use_popup_menu = use; }
	void			OnPopupMenu(UINT nID);


protected:
	DECLARE_MESSAGE_MAP()
	virtual void PreSubclassWindow();
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnMouseHWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnContextMenu(CWnd* /*pWnd*/, CPoint /*point*/);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
};


