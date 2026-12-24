#ifndef PAGE_UPDATE_H
#define PAGE_UPDATE_H

#include <Arduino.h>

static const char pageUpdateTitle[] PROGMEM = "Update";

static const char pageUpdate[] PROGMEM = R"HTML({{{navigation}}}
<H1>{{title}}</H1>
<TABLE COLUMNS="1">
  <TR><TD CLASS="CENTER">{{message}}</TD></TR>
  <TR><TD CLASS="CENTER">
    <FORM METHOD="POST" ACTION="/update">
      <BUTTON TYPE="SUBMIT" NAME="action" VALUE="{{action}}" {{disabled}}>{{button}}</BUTTON>
    </FORM>
    <SMALL>[[Installiert die offizielle Firmware und ersetzt diese angepasste Version.|Installs the official firmware and replaces this modified version.]]</SMALL>
  </TD></TR>
  <TR><TD CLASS="CENTER">
    <DETAILS><SUMMARY>[[Von Hand hochladen|Manual upload]]</SUMMARY>
      <FORM METHOD="POST" ACTION="/update/upload" ENCTYPE="multipart/form-data" ONSUBMIT="this.elements.size.value=this.elements.firmware.files[0].size;this.querySelector('button').disabled=true;">
        <!-- Size must precede the file for the first upload callback. -->
        <INPUT TYPE="HIDDEN" NAME="size">
        <P><INPUT TYPE="FILE" NAME="firmware" ARIA-LABEL="[[Firmware-Datei|Firmware file]]" ACCEPT=".bin" REQUIRED {{disabled}}></P>
        <SMALL>[[Nimm die Datei <CODE>-ota.bin</CODE> oder <CODE>ats-mini.ino.bin</CODE>, die zu deinem Radio passt.|Use the <CODE>-ota.bin</CODE> or <CODE>ats-mini.ino.bin</CODE> for your receiver variant.]]</SMALL>
        <DIV STYLE="margin: 1em 0;">
          <BUTTON TYPE="SUBMIT" {{disabled}}>[[Hochladen|Upload]]</BUTTON>
        </DIV>
      </FORM>
    </DETAILS>
  </TD></TR>
</TABLE>
{{{refresh}}}
)HTML";

static const char pageUpdateBusy[] PROGMEM = R"HTML(<SCRIPT>setTimeout(()=>location.replace('/update'),1000);</SCRIPT>)HTML";

static const char pageUpdateComplete[] PROGMEM = R"HTML(<SCRIPT>setTimeout(()=>location.replace('/'),20000);</SCRIPT>)HTML";

#endif // PAGE_UPDATE_H
