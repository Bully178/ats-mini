#ifndef PAGE_WIFI_H
#define PAGE_WIFI_H

#include <Arduino.h>

static const char pageWiFiTitle[] PROGMEM = "[[WLAN|Wi-Fi]]";

static const char pageWiFi[] PROGMEM = R"HTML({{{navigation}}}
<H1>{{title}}</H1>
<FORM ACTION="/wifi" METHOD="POST">
  <TABLE COLUMNS="2">
    <TR><TH COLSPAN="2" CLASS="HEADING">[[Verbindung|Connection]]</TH></TR>
    <TR><TD CLASS="LABEL">[[Betriebsart|Wi-Fi Mode]]</TD><TD><SELECT NAME="wifimode">{{{wifi_options}}}</SELECT><BR><SMALL>[[AP Only: eigenes WLAN. Connect: verbindet sich mit deinem Netz. Sync Only: holt nur die Uhrzeit. Bei Off und Sync Only ist diese Seite nicht erreichbar.|Changing mode may disconnect this page. Off and Sync Only disable the web interface.]]</SMALL></TD></TR>
    <TR><TD CLASS="LABEL">[[Versteckte Netze suchen|Scan Hidden SSIDs]]</TD><TD><INPUT TYPE="CHECKBOX" NAME="wifiscanhidden" VALUE="on" {{scan_hidden}}></TD></TR>
    <TR><TH COLSPAN="2" CLASS="HEADING">[[Eigenes WLAN des Radios|Receiver Access Point]]</TH></TR>
    <TR><TD CLASS="LABEL">[[Passwort|Password]]</TD><TD><INPUT TYPE="PASSWORD" ID="appassword" NAME="appassword" VALUE="{{appassword}}" MINLENGTH="{{ap_min}}" MAXLENGTH="{{ap_max}}" PATTERN="[!-~]*" AUTOCOMPLETE="new-password">
      <LABEL><INPUT TYPE="CHECKBOX" ONCHANGE="document.getElementById('appassword').type = this.checked ? 'text' : 'password'"> [[anzeigen|show]]</LABEL><BR>
      <SMALL>[[{{ap_min}} bis {{ap_max}} Zeichen ohne Leerzeichen und Umlaute. Leer bedeutet offenes WLAN. Das Radio zeigt das Passwort beim Start von AP Only kurz an.|{{ap_min}} to {{ap_max}} characters without spaces. Leave empty for an open network. The receiver shows the password when AP Only starts.]]</SMALL></TD></TR>
    <TR><TH COLSPAN="2" CLASS="HEADING">[[Dein Netz 1|Wi-Fi Network 1]]</TH></TR>
    <TR><TD CLASS="LABEL">[[Name (SSID)|SSID]]</TD><TD><INPUT TYPE="TEXT" NAME="wifissid1" VALUE="{{ssid1}}"></TD></TR>
    <TR><TD CLASS="LABEL">[[Passwort|Password]]</TD><TD><INPUT TYPE="PASSWORD" NAME="wifipass1" VALUE="{{pass1}}"></TD></TR>
    <TR><TH COLSPAN="2" CLASS="HEADING">[[Dein Netz 2|Wi-Fi Network 2]]</TH></TR>
    <TR><TD CLASS="LABEL">[[Name (SSID)|SSID]]</TD><TD><INPUT TYPE="TEXT" NAME="wifissid2" VALUE="{{ssid2}}"></TD></TR>
    <TR><TD CLASS="LABEL">[[Passwort|Password]]</TD><TD><INPUT TYPE="PASSWORD" NAME="wifipass2" VALUE="{{pass2}}"></TD></TR>
    <TR><TH COLSPAN="2" CLASS="HEADING">[[Dein Netz 3|Wi-Fi Network 3]]</TH></TR>
    <TR><TD CLASS="LABEL">[[Name (SSID)|SSID]]</TD><TD><INPUT TYPE="TEXT" NAME="wifissid3" VALUE="{{ssid3}}"></TD></TR>
    <TR><TD CLASS="LABEL">[[Passwort|Password]]</TD><TD><INPUT TYPE="PASSWORD" NAME="wifipass3" VALUE="{{pass3}}"></TD></TR>
    <TR><TH COLSPAN="2" CLASS="HEADING">[[Anmeldung für diese Seite|This Web UI Login Credentials]]</TH></TR>
    <TR><TD CLASS="LABEL">[[Benutzername|Username]]</TD><TD><INPUT TYPE="TEXT" NAME="username" VALUE="{{username}}"></TD></TR>
    <TR><TD CLASS="LABEL">[[Passwort|Password]]</TD><TD><INPUT TYPE="PASSWORD" NAME="password" VALUE="{{password}}"><BR><SMALL>[[Beide Felder ausfüllen, um die Einstellungen zu schützen. Gilt auch für FM-DX über TCP.|Also used for FM-DX TCP authentication.]]</SMALL></TD></TR>
    <TR><TH COLSPAN="2" CLASS="HEADING"><INPUT TYPE="SUBMIT" VALUE="[[Speichern|Save]]"></TH></TR>
  </TABLE>
</FORM>
)HTML";

#endif // PAGE_WIFI_H
