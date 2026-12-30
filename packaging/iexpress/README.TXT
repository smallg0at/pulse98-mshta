Pulse 98 - Win98 English Edition - Test Floppy
===============================================

Files
-----
HELLO.HTA   Minimal HTA control test. Expected: a window titled "Hi"
            that says "Hello 98".
PULSE98.HTA English compatibility build: pure ASCII, ES3 JScript,
            basic tables/CSS, no WMI queries, no SVG, no CSS3.
MEMINFO.EXE Native memory probe used by PULSE98.HTA (4.6 KB).
README.TXT  This file.

This revision (4)
------------------
- Added live memory display. Overview opens with "Memory usage (live)"
  and the blue title banner shows RAM % used at all times (2 s refresh).
- MEMINFO.EXE reports physical RAM, memory load, page file / swap and,
  when psapi.dll is available, the mshta.exe working set and private
  bytes. On stock Win98 SE without PSAPI the mshta process line shows
  N/A; system RAM readings still work.
- No TaskInfo, WMI or installer is needed. Keep MEMINFO.EXE beside
  PULSE98.HTA; if you copy only the .hta elsewhere, memory shows N/A.

Earlier changes (3)
--------------------
- New Window works on IE 5.0 / JScript 5.0: when decodeURI() is
  missing, paths are decoded with unescape().
- COM Probes has 7 entries including legacy Microsoft.XMLHTTP.
- Status bar columns keep Engine on one line.

Earlier changes (2)
--------------------
- Window size follows the screen work area and fits 640x480 without
  horizontal scrolling. Each tab scrolls inside its own page area.
- Host and user names use WScript.Network / registry fallbacks.
- Toolbar buttons stay on one row at 640px.
- Non-ASCII drive labels fall back to "Local disk".

How to test in copy.sh/v86 Windows 98
--------------------------------------
1. Eject the old floppy image, then Insert floppy image with this .img.
2. Open My Computer -> 3 1/2 Floppy (A:). Press F5 if needed.
3. Double-click HELLO.HTA first. If that fails, mshta.exe itself
   is the problem - not the bigger app.
4. Double-click PULSE98.HTA. Overview shows Memory usage (live) at the
   top, and the blue banner shows RAM % used on every tab.
5. Try Refresh, tabs, New Window, Notepad and Clipboard.
   Close with the window title bar X.

Notes
-----
- MEMINFO.EXE is a 4.6 KB native Win32 helper built without a C runtime;
  source is in win98-helper/meminfo.c in the project.
- On a clean Windows 98 SE install WMI and PSAPI may be absent; that
  is expected. System RAM uses GlobalMemoryStatus and still works.
- No network access, installer or background service is required.
- The original modern build is not on this disk.
