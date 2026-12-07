// Copyright (C) 2004-2007 by Wired Team
// Under the GNU General Public License Version 2, June 1991

// Copyright (C) 2004-2006 by Wired Team
// Under the GNU General Public License

#ifndef __HELPPANEL_H__
#define __HELPPANEL_H__

#if !defined(__WXOSX__)
#include <wx/wx.h>

class				HelpCtrl;

class				HelpPanel : public wxPanel
{
 public:
  HelpPanel(wxWindow *parent, const wxPoint &pos, const wxSize &size);
  ~HelpPanel();
  void				SetText(wxString &s);

   HelpCtrl			*Help;
 protected:
  void				OnSize(wxSizeEvent &event);

  DECLARE_EVENT_TABLE()
};

extern HelpPanel		*HelpWin;
#else
// Stub HelpCtrl class for macOS
class HelpCtrl
{
 public:
  void Load_Text(const wxString &text) {}
};

// Stub for macOS (wxHTML not available)
class HelpPanel
{
 public:
  HelpPanel(wxWindow *parent, const wxPoint &pos, const wxSize &size) {}
  ~HelpPanel() {}
  void SetText(wxString &s) {}
  bool IsShown() const { return false; }
  void Show(bool show = true) {}
  
  HelpCtrl *Help;  // Stub Help member
};

// Stub for HelpWin on macOS
static HelpPanel* HelpWin = NULL;
#endif

#endif
