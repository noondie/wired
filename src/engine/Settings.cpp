// Copyright (C) 2004-2007 by Wired Team
// Under the GNU General Public License Version 2, June 1991

#include "version.h"
#include "Settings.h"
#include <wx/filename.h>
#include <wx/msgdlg.h>
#include <wx/stdpaths.h>
#include <iostream>

#include "AudioEngine.h"

#include <config.h>

// we can't move this global var until plugins doesn't use it anymore
// TODO : write missing API functions to handle this
Settings		*WiredSettings = NULL;

Settings::Settings()
{
  wxFileName f;

  SetDefault();

  ConfDir = wxString(wxT(SYSCONF_DIR)) + "/";
  PlugConfFile = ConfDir + PLUG_CONF_FILE;

  f.Assign(PlugConfFile);
  if (!f.FileExists())
    {
      // if not found let hope it belongs the current directory
      ConfDir = "./";
      PlugConfFile = ConfDir + PLUG_CONF_FILE;
    }
#ifdef _WIN32
  DataDir = wxStandardPaths::Get().GetDataDir() + wxFileName::GetPathSeparator() + wxT(DATA_DIR) + "\\wired\\";
#else
  DataDir = wxString(wxT(DATA_DIR)) + "/wired/";
#endif
  f.Assign(DataDir);

  if (!f.DirExists())
    {
      // if not found let hope it belongs the current directory
      DataDir = "./";
      f.Assign(DataDir);
    }

  f.AssignDir(f.GetHomeDir() + wxString("/") + wxString(WIRED_DIRECTORY));

  HomeDir = wxString(f.GetFullPath());

  if (f.Mkdir(0755, wxPATH_MKDIR_FULL))
    {
      f.SetName(WIRED_CONF);

      if (!f.FileExists())
	FirstLaunch = true;

      conf = new wxFileConfig(WIRED_NAME, "P31",
			  wxString(WIRED_DIRECTORY) + wxString(WIRED_CONF),
			  wxString(WIRED_DIRECTORY) + wxString(WIRED_CONF),
			  wxCONFIG_USE_LOCAL_FILE);
      Load();
    }
  else
    {
      cout << "[SETTINGS] Could not open config file, access was denied to " <<
	f.GetFullPath().mb_str() << endl;
      throw; // FIXME add a decent object to throw
    }
}

Settings::~Settings()
{
  if (conf)
    delete conf;
}

void Settings::SetDefault()
{
  QuickWaveRender = false;
  dbWaveRender = false;
  OutputSystemId = 0;
  InputSystemId = 0;
  OutputDeviceId = 0;
  InputDeviceId = 0;
  OutputLatency = -1;
  InputLatency = -1;
  SampleRate = DEFAULT_SAMPLE_RATE_INT;
  SamplesPerBuffer = DEFAULT_SAMPLES_PER_BUFFER;
  SampleFormat = DEFAULT_SAMPLE_FORMAT;
  maxUndoRedoDepth = DEFAULT_MAXUNDOREDODEPTH;
  WorkingDir = "";

  // private vars
  FirstLaunch = false;
  ConfDeprecated = false;
}

void Settings::ReadChannels(wxString Group, vector<int>& list)
{
  wxString			s;
  int				l;
  int				val;

  conf->SetPath(Group);
  for (l = 0; ; l++)
    {
      s.Printf("%d", l);
      if (!conf->Read(s, &val, -1))
	return;
      list.push_back(val);
    }
}

void Settings::SaveChannels(wxString Group, vector<int>& list)
{
  vector<int>::iterator	i;
  wxString			s;
  int				l;

  if (list.size() == 0)
    return;

  conf->DeleteGroup(Group);
  conf->SetPath(Group);
  for (l = 0, i = list.begin(); i != list.end(); i++, l++)
    {
      s.Printf("%d", l);
      conf->Write(s, (*i));
    }
}

void Settings::Load()
{
  // general part
  wxString	version;

  conf->SetPath("/General");
  conf->Read("confVersion", &version, "0");
  if (version != WIRED_CONF_VERSION)
    {
      cout << "[SETTINGS] Your configuration file is deprecated or empty:" << version.mb_str() << endl;
      ConfDeprecated = true;
      return;
    }

  conf->Read("QuickWaveRender", &QuickWaveRender, false);
  conf->Read("dbWaveRender", &dbWaveRender, false);
  conf->Read("maxUndoRedoDepth", &maxUndoRedoDepth, DEFAULT_MAXUNDOREDODEPTH);
  conf->Read("WorkingDirectory", &WorkingDir, "");

  // audio part, system and device
  conf->SetPath("/AudioSoundCard");
  conf->Read("OutputSystemStr", &OutputSystemStr, "");
  conf->Read("InputSystemStr", &InputSystemStr, "");

  conf->Read("OutputDeviceStr", &OutputDeviceStr, "");
  conf->Read("InputDeviceStr", &InputDeviceStr, "");

  // audio part, options
  conf->SetPath("/AudioOptions");
  conf->Read("SampleRate", &SampleRate, (int)DEFAULT_SAMPLE_RATE);
  conf->Read("SampleFormat", &SampleFormat, 0);
  conf->Read("SamplesPerBuffer", &SamplesPerBuffer, DEFAULT_SAMPLES_PER_BUFFER);

  ReadChannels("/OutputChannels", OutputChannels);
  ReadChannels("/InputChannels", InputChannels);
  ReadChannels("/MidiDevices", MidiIn);

  // avoid bad config file
  AssertConfig();
}

void Settings::AssertConfig()
{
#define ASSERT_NEGATIVE(x, y) if (x < 0) { x = y; }

  // suppress fatal values, and replace into defaults.
  ASSERT_NEGATIVE(SampleRate, (int)DEFAULT_SAMPLE_RATE)
  ASSERT_NEGATIVE(SampleFormat, 0)
  ASSERT_NEGATIVE(SamplesPerBuffer, DEFAULT_SAMPLES_PER_BUFFER)

  // others values should be added here, if occurs
}

void Settings::Save()
{
  // erase all deprecated entries
  DeleteDeprecatedEntries();

  // general part
  conf->SetPath("/General");
  conf->Write("confVersion", WIRED_CONF_VERSION);
  conf->Write("QuickWaveRender", QuickWaveRender);
  conf->Write("dbWaveRender", dbWaveRender);
  conf->Write("maxUndoRedoDepth", maxUndoRedoDepth);
  conf->Write("WorkingDirectory", WorkingDir);

  // audio part, system and device
  conf->SetPath("/AudioSoundCard");
  conf->Write("OutputSystemStr", OutputSystemStr);
  conf->Write("InputSystemStr", InputSystemStr);
  conf->Write("OutputDeviceStr", OutputDeviceStr);
  conf->Write("InputDeviceStr", InputDeviceStr);

  // audio part, options
  conf->SetPath("/AudioOptions");
  conf->Write("SampleRate", SampleRate);
  conf->Write("SampleFormat", SampleFormat);
  conf->Write("SamplesPerBuffer", SamplesPerBuffer);

  SaveChannels("/OutputChannels", OutputChannels);
  SaveChannels("/InputChannels", InputChannels);
  SaveChannels("/MidiDevices", MidiIn);

  // be sure to save it
  conf->Flush();
  ConfDeprecated = false;
}

void Settings::DeleteDeprecatedEntries()
{
  conf->DeleteEntry("QuickWaveRender");
  conf->DeleteEntry("dbWaveRender");
  conf->DeleteEntry("maxUndoRedoDepth");
  conf->DeleteEntry("WorkingDirectory");
  conf->DeleteEntry("OutputSystem");
  conf->DeleteEntry("InputSystem");
  conf->DeleteEntry("OutputDevice");
  conf->DeleteEntry("InputDevice");
  conf->DeleteEntry("SampleRate");
  conf->DeleteEntry("SampleFormat");
  conf->DeleteEntry("SamplesPerBuffer");
}

vector<wxFileName>	Settings::GetRecentDirs()
{
  vector<wxFileName>	pathList;
  int					i;
  wxString				recent, tmpstr;
  wxFileName			path;
  wxString				Group = "/Recent";
  int					max_recent;
  long					l;

  if(conf)
  {
	conf->SetPath(Group);
	if (conf->Read("max_recent", &tmpstr))
	  tmpstr.ToLong(&l);
	else
	  l = MAX_RECENT;
	max_recent = (int)l;
	for (i = 0; i < max_recent; i++)
	{
	  recent.Clear();
	  recent << "Recent" << i;
	  if (conf->Read(recent, &tmpstr))
	  {
	    path.Assign(tmpstr);
	    if (path.DirExists())
		    pathList.push_back(path);
	  }
	}
  }
  else
	cout << "[SETTINGS] GetRecentDirs() : Can't access conf" << endl;
  return (pathList);
}

void	Settings::RemoveRecentDir(int idx)
{
  vector<wxFileName>	pathList;
  int					i;
  long					l;
  wxString				recent, tmpstr;
  wxFileName			path;
  wxString				Group = "/Recent";
  int					max_recent;

  if(conf)
  {
	conf->SetPath(Group);
	conf->Read("max_recent", &tmpstr, "");
	if (tmpstr != "")
	  tmpstr.ToLong(&l);
	else
	  l = MAX_RECENT;
	max_recent = (int)l;
	for (i = 0; i < max_recent; i++)
	{
	  recent.Clear();
	  recent << "Recent" << i;
	  conf->Read(recent, &tmpstr, "");
	  path.Assign(tmpstr);
	  if (path.DirExists() && i != idx)
		pathList.push_back(path);
	}
	conf->DeleteGroup(Group);
	if (pathList.size() > 0)
	  for (i = 0; i < pathList.size() && i < max_recent; i++)
	  {
		recent.Clear();
		recent << "Recent" << i;
		conf->Write(recent, pathList[i].GetFullPath());
	  }
  }
  else
	cout << "[SETTINGS] RemoveRecentDir() : Can't access conf" << endl;
}

bool Settings::AddDirToRecent(wxString pathstr)
{
  vector<wxFileName>	pathList;
  wxString				tmpstr, recent;
  wxFileName			newpath, path;
  int					i;
  wxString				Group = "/Recent";
  int					max_recent;
  long					l;

  if(conf)
  {
	conf->SetPath(Group);
	conf->Read("max_recent", &tmpstr, "");
	if (tmpstr != "")
	  tmpstr.ToLong(&l);
	else
	  l = MAX_RECENT;
	max_recent = (int)l;
	newpath.Assign(pathstr);
	newpath.MakeAbsolute();
	cout << "[SETTINGS] Adding '" << newpath.GetFullPath().mb_str() << "' to the recent list" << endl;
	pathList.push_back(newpath);
	for (i = 0; i < max_recent; i++)
	{
	  recent.Clear();
	  recent << "Recent" << i;
	  conf->Read(recent, &tmpstr, "");
	  path.Assign(tmpstr);
	  // DirExists or IsOk ?
	  if (path.DirExists())
		if (newpath != path)
		  pathList.push_back(path);
	}
	conf->DeleteGroup(Group);
	conf->SetPath(Group);
	for (i = 0; i < pathList.size() && i < max_recent; i++)
	{
	  recent.Clear();
	  recent << "Recent" << i;
	  conf->Write(recent, pathList[i].GetFullPath());
	}
  }
  else
	cout << "[SETTINGS] AddDirToRecent() : Can't access conf" << endl;
}
