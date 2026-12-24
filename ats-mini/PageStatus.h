#ifndef PAGE_STATUS_H
#define PAGE_STATUS_H

#include <Arduino.h>

static const char pageStatusTitle[] PROGMEM = "ATS-Mini";

static const char pageStatus[] PROGMEM = R"HTML(<STYLE>
  .HERO { margin-top: 20px; padding: 22px 20px; border-radius: 18px; background: linear-gradient(#1b1130, #532158 60%, #c2503a); color: #fff; }
  .HERO SPAN { display: inline-block; margin-right: 6px; padding: 2px 10px; border: 1px solid #ffffff80; border-radius: 99px; font-size: 0.85em; }
  .FREQ { margin: 8px 0 0; font-size: clamp(2.8em, 15vw, 4.8em); font-weight: 700; line-height: 1.1; font-variant-numeric: tabular-nums; }
  .FREQ SMALL { margin: 0; color: #fff; font-size: 0.35em; }
  .STATION { min-height: 1.5em; font-size: 1.4em; font-weight: 600; color: #ffd98a; }
  .TEXT { min-height: 1.5em; }
  .CARDS { display: grid; grid-template-columns: repeat(auto-fit, minmax(150px, 1fr)); gap: 12px; margin: 12px 0; }
  .CARDS DIV { padding: 14px 16px; background: var(--card); border: 1px solid var(--line); border-radius: 14px; color: var(--soft); }
  .CARDS B { display: block; color: var(--text); font-size: 1.5em; }
  .CARDS I { display: block; height: 8px; margin-top: 8px; border-radius: 9px; background: linear-gradient(var(--bar) 0 0) no-repeat var(--line); }
  #live TABLE { width: 100%; }
  #live TR { display: table-row; }
  #live TD, #live TD.LABEL { display: table-cell; padding: 8px 4px; font-size: 1em; }
  @media (max-width: 560px) { .CARDS DIV:last-child { grid-column: 1 / -1; } }
</STYLE>
{{{navigation}}}
<DIV CLASS="WRAP"><DIV ID="live">
  <DIV CLASS="HERO">
    <SPAN>{{band}}</SPAN><SPAN>{{mode}}</SPAN>
    <P CLASS="FREQ">{{frequency}} <SMALL>{{unit}}</SMALL></P>
    <DIV CLASS="STATION">{{station}}</DIV>
    <DIV CLASS="TEXT">{{radiotext}}</DIV>
  </DIV>
  <DIV CLASS="CARDS">
    <DIV>Signal<B>{{rssi}} dBµV</B><I STYLE="background-size: calc(min({{rssi}}, 80) * 1.25%)"></I></DIV>
    <DIV>[[Rauschabstand|Signal to noise]]<B>{{snr}} dB</B><I STYLE="background-size: calc(min({{snr}}, 40) * 2.5%)"></I></DIV>
    <DIV>[[Akku|Battery]]<B>{{battery_text}} V</B><I STYLE="background-size: calc(clamp(0, ({{battery}} - 3.3) / 0.8, 1) * 100%)"></I></DIV>
  </DIV>
  <TABLE COLUMNS="2">
    <TR><TD CLASS="LABEL">[[Uhrzeit|Time]]</TD><TD>{{time}}</TD></TR>
    <TR><TD CLASS="LABEL">[[WLAN|Wi-Fi]]</TD><TD>{{ssid}}, <A HREF="http://{{ip}}">{{ip}}</A></TD></TR>
    <TR><TD CLASS="LABEL">[[MAC-Adresse|MAC address]]</TD><TD>{{mac}}</TD></TR>
    <TR><TD CLASS="LABEL">Firmware</TD><TD>{{version}}</TD></TR>
  </TABLE>
</DIV>
<P CLASS="CENTER"><A CLASS="BUTTON" HREF="/screenshot.bmp">[[Bildschirmfoto speichern|Save screenshot]]</A></P></DIV>
<SCRIPT>
// Refresh the readings while the page is visible; one request at a time.
async function refresh() {
  try {
    if(!document.hidden) {
      const response = await fetch('/', {cache: 'no-store', signal: AbortSignal.timeout(5000)});
      const page = new DOMParser().parseFromString(await response.text(), 'text/html');
      const live = page.getElementById('live');
      if(response.ok && live) document.getElementById('live').replaceWith(live);
    }
  } catch(error) {}
  setTimeout(refresh, 5000);
}
setTimeout(refresh, 5000);
</SCRIPT>
)HTML";

#endif // PAGE_STATUS_H
