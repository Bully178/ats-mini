#ifndef PAGE_COMMON_H
#define PAGE_COMMON_H

#include "PageTemplate.h"

static const char pageStart[] PROGMEM = R"HTML(<!DOCTYPE HTML>
<HTML LANG="[[de|en]]">
<HEAD>
  <META CHARSET="UTF-8">
  <META NAME="viewport" CONTENT="width=device-width, initial-scale=1.0">
  <TITLE>{{title}}</TITLE>
  <STYLE>
    :ROOT { color-scheme: light dark; --bg: #f4f1f7; --card: #fff; --text: #221a2e; --soft: #6d6379; --line: #e2dcea; --accent: #b8431f; --button: #b8431f; --on: #fff; --bar: #e8622f; }
    @media (prefers-color-scheme: dark) { :ROOT { --bg: #150f20; --card: #221932; --text: #f3eef9; --soft: #aea2bf; --line: #3a2d50; --accent: #ffb454; --button: #ff9f43; --on: #221406; --bar: #ff9f43; } }
    * { box-sizing: border-box; }
    BODY { margin: 0; background: var(--bg); color: var(--text); font: 16px/1.45 system-ui, sans-serif; }
    A { color: var(--accent); }
    H1, .WRAP, TABLE, FOOTER { max-width: 760px; margin-left: auto; margin-right: auto; }
    H1 { font-size: 1.6em; margin-top: 1em; margin-bottom: 0.6em; padding: 0 16px; }
    NAV { position: sticky; top: 0; z-index: 2; background: var(--card); border-bottom: 1px solid var(--line); }
    NAV DIV { display: flex; gap: 4px; max-width: 760px; margin: auto; padding: 8px; overflow-x: auto; }
    NAV A { padding: 8px 12px; border-radius: 8px; color: var(--soft); text-decoration: none; white-space: nowrap; }
    NAV A[aria-current] { background: var(--button); color: var(--on); font-weight: 600; }
    NAV FORM { margin-left: auto; }
    NAV BUTTON { min-height: 0; padding: 7px 12px; background: none; color: var(--accent); border: 1px solid var(--line); }
    TABLE { width: calc(100% - 24px); margin-bottom: 20px; padding: 4px 16px; background: var(--card); border: 1px solid var(--line); border-radius: 14px; border-spacing: 0; }
    TH, TD { padding: 9px 4px; text-align: left; vertical-align: top; }
    TH.HEADING { padding-top: 20px; color: var(--accent); font-size: 1.05em; border-bottom: 1px solid var(--line); }
    TH.HEADING:has(INPUT) { position: sticky; bottom: 0; padding: 12px 0; background: var(--card); border: 0; }
    TD.LABEL { width: 36%; padding-top: 17px; color: var(--soft); }
    SMALL { display: inline-block; margin-top: 4px; color: var(--soft); font-size: 0.85em; }
    INPUT, SELECT, BUTTON { font: inherit; color: inherit; }
    INPUT[type=text], INPUT[type=password], INPUT[type=number], SELECT { width: 100%; min-height: 42px; padding: 8px 10px; background: var(--bg); border: 1px solid var(--line); border-radius: 8px; }
    INPUT[type=checkbox] { width: 22px; height: 22px; margin: 8px 0 0; accent-color: var(--button); }
    INPUT[type=file] { max-width: 100%; padding: 8px 0; }
    INPUT[type=submit], BUTTON, .BUTTON { min-height: 44px; padding: 10px 22px; background: var(--button); color: var(--on); border: 0; border-radius: 10px; font-weight: 600; text-decoration: none; cursor: pointer; }
    INPUT[type=submit] { width: 100%; }
    :DISABLED { opacity: 0.5; cursor: default; }
    :FOCUS-VISIBLE { outline: 3px solid var(--accent); outline-offset: 2px; }
    .CENTER { text-align: center; }
    .WRAP { padding: 0 12px; }
    .HEAP { padding: 0 16px 24px; color: var(--soft); font-size: 0.75em; text-align: center; }
    TD.LABEL + TD:not(:has(*)) { padding-top: 17px; }
    @media (max-width: 560px) {
      NAV DIV { flex-wrap: wrap; gap: 2px; padding: 6px; }
      NAV A, NAV BUTTON { padding: 6px 9px; font-size: 0.95em; }
      TABLE:not(.MEMORY) TR, TABLE:not(.MEMORY) TD, TABLE:not(.MEMORY) TH { display: block; width: auto; }
      TD.LABEL { padding: 10px 0 0; font-size: 0.9em; }
      TD.LABEL + TD { padding-top: 4px; }
    }
  </STYLE>
</HEAD>
<BODY>
)HTML";

static const char pageEnd[] PROGMEM = R"HTML(
<FOOTER CLASS="HEAP">
  [[Speicher: {{heap_used}} KiB belegt, {{heap_free}} KiB frei|Memory: {{heap_used}} KiB used, {{heap_free}} KiB free]] &middot;
  PSRAM: [[{{psram_used}} KiB belegt, {{psram_free}} KiB frei|{{psram_used}} KiB used, {{psram_free}} KiB free]]
</FOOTER>
</BODY>
</HTML>
)HTML";

static const struct { const char *name; const char *path; } webPages[] =
{
  {"Status", "/"},
  {"[[Speicher|Memory]]", "/memory"},
  {"[[Einstellungen|Config]]", "/config"},
  {"[[WLAN|Wi-Fi]]", "/wifi"},
  {"Update", "/update"},
  {"Patches", "/patches"},
};

// Match a path against our own pages, so that a form cannot redirect elsewhere.
static const char *webNavigationPath(const char *path)
{
  for(const auto &page : webPages)
    if(!strcmp(path, page.path)) return page.path;
  return "/";
}

static void webNavigation(String &out, const char *activePage)
{
  out += "<NAV><DIV>";
  for(const auto &page : webPages)
    pageAppend(out, R"HTML(<A HREF="{{path}}" {{current}}>{{label}}</A>)HTML", {
      {"path", page.path}, {"label", pageText(page.name)},
      {"current", strcmp(activePage, page.path)? "" : "aria-current=page"}
    });
  // The language is stored in the receiver. Each button names the other language.
  pageAppend(out, R"HTML(<FORM METHOD="POST" ACTION="/language"><INPUT TYPE="HIDDEN" NAME="page" VALUE="{{page}}"><BUTTON NAME="language" VALUE="[[en|de]]" LANG="[[en|de]]">[[English|Deutsch]]</BUTTON></FORM></DIV></NAV>)HTML", {{"page", activePage}});
}

static const char pageNotice[] PROGMEM = R"HTML({{{navigation}}}
<H1>{{title}}</H1>
<TABLE COLUMNS="1"><TR><TD>{{message}}</TD></TR></TABLE>
<P CLASS="CENTER"><A CLASS="BUTTON" HREF="{{back}}" ONCLICK="history.back(); return false">[[Zurück|Back]]</A></P>
)HTML";

#endif // PAGE_COMMON_H
