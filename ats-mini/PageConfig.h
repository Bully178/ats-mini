#ifndef PAGE_CONFIG_H
#define PAGE_CONFIG_H

#include <Arduino.h>

static const char pageConfigTitle[] PROGMEM = "[[Einstellungen|Config]]";

static const char pageConfig[] PROGMEM = R"HTML({{{navigation}}}
<H1>{{title}}</H1>
<FORM ACTION="/setconfig" METHOD="POST" ENCTYPE="multipart/form-data" ONSUBMIT="browserDateTime(true)">
  <TABLE COLUMNS="2">
    <TR><TH COLSPAN="2" CLASS="HEADING">[[Datum und Uhrzeit|Date/Time]]</TH></TR>
    <TR><TD CLASS="LABEL">[[Zeit vom PC übernehmen|Use Browser Date/Time]]</TD><TD><INPUT TYPE="CHECKBOX" ID="browserdatetime" ONCHANGE="browserDateTime()"></TD></TR>
    <TR><TD CLASS="LABEL">[[Datum und Zeit (UTC)|UTC Date/Time]]</TD><TD><INPUT TYPE="TEXT" ID="datetime" NAME="datetime" PLACEHOLDER="[[JJJJ-MM-TT|YYYY-mm-dd]] HH:MM:SS"></TD></TR>
    <TR><TD CLASS="LABEL">[[Zeitzone|Time Zone]]</TD><TD><SELECT ID="utcoffset" NAME="utcoffset">{{{utc_options}}}</SELECT></TD></TR>
    <TR><TD CLASS="LABEL">[[Automatische Sommerzeit|Automatic Summer Time]]</TD><TD><INPUT TYPE="CHECKBOX" ID="autodst" NAME="autodst" VALUE="on" ONCHANGE="browserDateTime()" {{auto_dst}}><BR><SMALL>[[Gilt nur für UTC+1. Die Zeitzone das ganze Jahr auf UTC+1 lassen.|EU rules; only applies to UTC+1 (CET). Select UTC+1 all year.]]</SMALL></TD></TR>
    <TR><TH COLSPAN="2" CLASS="HEADING">[[Anzeige|UI]]</TH></TR>
    <TR><TD CLASS="LABEL">[[Aufteilung|UI Layout]]</TD><TD><SELECT NAME="uilayout">{{{layout_options}}}</SELECT></TD></TR>
    <TR><TD CLASS="LABEL">[[Farbschema|Theme]]</TD><TD><SELECT NAME="theme">{{{theme_options}}}</SELECT></TD></TR>
    <TR><TD CLASS="LABEL">[[Drehrichtung im Menü umkehren|Reverse Scrolling]]</TD><TD><INPUT TYPE="CHECKBOX" NAME="scroll" VALUE="on" {{scroll}}></TD></TR>
    <TR><TD CLASS="LABEL">[[Schnelles Drehen beschleunigt|Encoder Acceleration]]</TD><TD><INPUT TYPE="CHECKBOX" NAME="encoderacceleration" VALUE="on" {{encoder_acceleration}}></TD></TR>
    <TR><TD CLASS="LABEL">[[Großes Menü|Zoomed Menu]]</TD><TD><INPUT TYPE="CHECKBOX" NAME="zoom" VALUE="on" {{zoom}}></TD></TR>
    <TR><TH COLSPAN="2" CLASS="HEADING">Radio</TH></TR>
    <TR><TD CLASS="LABEL">[[RDS (Sendername, Text, Uhr)|RDS]]</TD><TD><SELECT NAME="rds">{{{rds_options}}}</SELECT></TD></TR>
    <TR><TD CLASS="LABEL">[[UKW-Region|FM Region]]</TD><TD><SELECT NAME="fmregion">{{{region_options}}}</SELECT></TD></TR>
    <TR><TD CLASS="LABEL">[[UKW-Stereo|FM Stereo]]</TD><TD><SELECT NAME="fmstereo">{{{stereo_options}}}</SELECT></TD></TR>
    <TR><TH COLSPAN="2" CLASS="HEADING">[[Strom und Helligkeit|Power]]</TH></TR>
    <TR><TD CLASS="LABEL">[[Helligkeit|Brightness]]</TD><TD><INPUT TYPE="NUMBER" NAME="brightness" MIN="10" MAX="255" STEP="5" VALUE="{{brightness}}" REQUIRED></TD></TR>
    <TR><TD CLASS="LABEL">[[Display aus nach|Sleep Timer]]</TD><TD><INPUT TYPE="NUMBER" NAME="sleeptimer" MIN="0" MAX="255" STEP="5" VALUE="{{sleep_timer}}" REQUIRED><BR><SMALL>[[Sekunden; 0 = nie|Seconds; 0 disables sleep]]</SMALL></TD></TR>
    <TR><TD CLASS="LABEL">[[Schlafmodus|Sleep Mode]]</TD><TD><SELECT NAME="sleepmode">{{{sleep_options}}}</SELECT></TD></TR>
    <TR><TD CLASS="LABEL">[[Ausschalten nach|Off Timer]]</TD><TD><INPUT TYPE="NUMBER" NAME="offtimer" MIN="0" MAX="240" STEP="5" VALUE="{{off_timer}}" REQUIRED><BR><SMALL>[[Minuten; 0 = nie. Eine Änderung startet die Zeit neu.|Minutes; 0 disables shutdown. Changing the duration restarts the timer.]]</SMALL></TD></TR>
    <TR><TD CLASS="LABEL">[[WLAN-Sendeleistung|Wi-Fi TX Power]]</TD><TD><SELECT NAME="wifipower">{{{wifi_power_options}}}</SELECT></TD></TR>
    <TR><TD CLASS="LABEL">[[Bluetooth-Sendeleistung|Bluetooth LE TX Power]]</TD><TD><SELECT NAME="blepower">{{{ble_power_options}}}</SELECT></TD></TR>
    <TR><TD CLASS="LABEL">[[Verstärker-Klasse|Speaker Amp Class]]</TD><TD><SELECT NAME="ampclass" {{amp_disabled}}><OPTION VALUE="0">AB</OPTION><OPTION VALUE="1" {{amp_d}}>D</OPTION></SELECT></TD></TR>
    <TR><TD CLASS="LABEL"><LABEL FOR="batteryvoltage">[[Gemessene Akkuspannung|Measured Battery Voltage]]</LABEL></TD><TD>
      <INPUT TYPE="NUMBER" ID="batteryvoltage" NAME="batteryvoltage" MIN="0" MAX="4.20" STEP="0.001">
      <BR><SMALL>[[Normalerweise leer lassen. Das Radio misst {{battery_voltage}} V. Zum Abgleich USB abziehen und den Wert vom Multimeter eintragen (3.00 bis 4.20 V). 0 stellt den Standard wieder her.|Receiver reads {{battery_voltage}} V. Unplug USB and enter a multimeter reading (3.00–4.20 V) to calibrate. Enter 0 to restore the default.]]</SMALL>
    </TD></TR>
    <TR><TH COLSPAN="2" CLASS="HEADING">[[Verbindungen|Connectivity]]</TH></TR>
    <TR><TD CLASS="LABEL"><LABEL FOR="receivername">[[Name des Radios|Receiver Name]]</LABEL></TD><TD>
      <INPUT TYPE="text" ID="receivername" NAME="receivername" VALUE="{{receiver_name}}" PLACEHOLDER="{{default_name}}" MAXLENGTH="{{name_max}}" PATTERN="[A-Za-z0-9]([A-Za-z0-9 \-]*[A-Za-z0-9])?">
      <BR><SMALL>[[Für WLAN und Bluetooth. Bis zu {{name_max}} Buchstaben, Ziffern, Leerzeichen oder Bindestriche. Leer bedeutet {{default_name}}. Gilt nach dem Neustart. {{name_notice}}|Wi-Fi AP, mDNS and Bluetooth. Use up to {{name_max}} letters (A–Z, a–z), digits, spaces or hyphens. Start and end with a letter or digit. Spaces become hyphens in mDNS. Clear for {{default_name}}. Applies after restart. {{name_notice}}]]</SMALL>
    </TD></TR>
    <TR><TD CLASS="LABEL">[[USB-Fernsteuerung|USB Mode]]</TD><TD><SELECT NAME="usbmode">{{{usb_options}}}</SELECT></TD></TR>
    <TR><TD CLASS="LABEL">[[TCP-Fernsteuerung|TCP Mode]]</TD><TD><SELECT NAME="tcpmode">{{{tcp_options}}}</SELECT><BR><SMALL>[[Port 60000, braucht WLAN|Listens on port 60000; requires Wi-Fi]]</SMALL></TD></TR>
    <TR><TD CLASS="LABEL">[[Bluetooth|Bluetooth Mode]]</TD><TD><SELECT NAME="blemode">{{{ble_options}}}</SELECT></TD></TR>
    <TR><TH COLSPAN="2" CLASS="HEADING">Hardware</TH></TR>
    <TR><TD CLASS="LABEL">Audio Clamp</TD><TD><INPUT TYPE="CHECKBOX" NAME="audioclamp" VALUE="on" {{audio_clamp}}><BR><SMALL>[[Nur ändern, wenn es beim Umschalten knackt|Enable if the receiver has an audio clamp circuit]]</SMALL></TD></TR>
    <TR><TD CLASS="LABEL">[[Automatischer Antennenabgleich|Automatic Antenna Capacitor]]</TD><TD><INPUT TYPE="CHECKBOX" NAME="autoantcap" VALUE="on" {{auto_ant_cap}}><BR><SMALL>[[Für Mittelwelle und 160 m. Nur bei Radios ohne hochohmigen Antenneneingang.|For MW1, MW2, MW3 and 160 m bands. Only works on receivers without a Hi-Z input circuit.]]</SMALL></TD></TR>
    <TR><TD CLASS="LABEL">[[Drehknopf mit halben Schritten|Half-step Encoder]]</TD><TD><INPUT TYPE="CHECKBOX" NAME="encoderhalfstep" VALUE="on" {{half_step}}></TD></TR>
    <TR><TH COLSPAN="2" CLASS="HEADING">[[Startbild|Splash Screen]]</TH></TR>
    <TR><TD CLASS="LABEL">[[Aktuelles Bild|Current Image]]</TD><TD>{{{splash}}}</TD></TR>
    <TR>
      <TD CLASS="LABEL">[[Neues Bild (PNG)|Upload PNG]]</TD>
      <TD><INPUT TYPE="FILE" NAME="splash" ACCEPT=".png"><BR><SMALL>[[Genau {{resolution}} Punkte, höchstens 512 KB|Required resolution: {{resolution}} pixels; maximum size: 512 KB]]</SMALL></TD>
    </TR>
    <TR><TD CLASS="LABEL">[[Bild löschen|Delete Image]]</TD><TD><INPUT TYPE="CHECKBOX" NAME="deletesplash" VALUE="on"></TD></TR>
    <TR><TH COLSPAN="2" CLASS="HEADING"><INPUT TYPE="SUBMIT" VALUE="[[Speichern|Save]]"></TH></TR>
  </TABLE>
</FORM>
<SCRIPT>
function browserDateTime(submit) {
  const enabled = document.getElementById('browserdatetime').checked;
  const dateTime = document.getElementById('datetime');
  const utcOffset = document.getElementById('utcoffset');
  if(enabled) {
    const now = new Date();
    dateTime.value = now.toISOString().slice(0,19).replace('T', ' ');
    let minutes = -now.getTimezoneOffset();
    // With automatic summer time the receiver needs the standard (winter) offset.
    const winter = -new Date(now.getFullYear(), 0, 1).getTimezoneOffset();
    if(document.getElementById('autodst').checked && winter === 60) minutes = winter;
    for(const option of utcOffset.options)
      if(Number(option.dataset.minutes) === minutes) utcOffset.value = option.value;
  }
  dateTime.disabled = utcOffset.disabled = enabled && !submit;
}
</SCRIPT>
)HTML";

static const char pageSplash[] PROGMEM = R"HTML(<IMG SRC="/splash.png?{{version}}" ALT="[[Aktuelles Startbild|Current splash screen]]" STYLE="max-width:100%;height:auto;">)HTML";

static const char pageConfigThemeOption[] PROGMEM = R"HTML(<OPTION VALUE="{{value}}" {{selected}}>{{label}}</OPTION>)HTML";

static const char pageConfigUtcOption[] PROGMEM = R"HTML(<OPTION VALUE="{{value}}" DATA-MINUTES="{{minutes}}" {{selected}}>{{label}}</OPTION>)HTML";

#endif // PAGE_CONFIG_H
