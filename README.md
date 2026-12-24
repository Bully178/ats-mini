# ATS Mini (modified version)

> **This is an unofficial fork** of [esp32-si4732/ats-mini](https://github.com/esp32-si4732/ats-mini), based on v2.51. Please report problems with this version here, not to the original authors.

### What is different

* Redesigned web interface for computers and phones, in English and German
* Optional password for the receiver's own access point
* Optional automatic EU summer time for UTC+1
* Fast tuning stays on the step grid
* Squelch no longer chatters around the threshold
* An interrupted EiBi download keeps the previous schedule
* The Wi-Fi web page no longer interferes with settings being saved

### Download

Get the files from [the Releases page of this fork](https://github.com/Bully178/ats-mini/releases) and follow the [flashing instructions](https://esp32-si4732.github.io/ats-mini/flash.html). Pick the variant that matches your receiver: a wrong one can damage it.

### Please note

* Developed as a hobby project with the help of an AI assistant (Claude). Feedback and code reviews are welcome.
* Tested on a single ATS Mini V4 (OSPI). The QSPI and LILYGO T-Embed variants are untested.
* The squelch, EiBi download and summer time changes have so far only been checked on a computer, not on a receiver.
* **Back up your receiver first**, see [Recovery](https://esp32-si4732.github.io/ats-mini/recovery.html). Use it at your own risk.
* `Settings -> Update FW` and the **Update** page install the official firmware and replace this version.
* `About` shows `mod1` after the version number.

![](docs/source/_static/web-interface.png)

---

The original README follows.


![](docs/source/_static/esp32-si4732-ui-theme.jpg)

This firmware is for use on the SI4732 (ESP32-S3) Mini/Pocket Receiver

Based on the following sources:

* Volos Projects:    https://github.com/VolosR/TEmbedFMRadio
* PU2CLR, Ricardo:   https://github.com/pu2clr/SI4735
* Ralph Xavier:      https://github.com/ralphxavier/SI4735
* Goshante:          https://github.com/goshante/ats20_ats_ex
* G8PTN, Dave:       https://github.com/G8PTN/ATS_MINI

## Releases

Check out the [Releases](https://github.com/esp32-si4732/ats-mini/releases) page.

## Documentation

The hardware, software and flashing documentation is available at <https://esp32-si4732.github.io/ats-mini/>

## Discuss

* [GitHub Discussions](https://github.com/esp32-si4732/ats-mini/discussions) - the best place for feature requests, observations, sharing, etc.
* [TalkRadio Telegram Chat](https://t.me/talkradio/174172) - informal space to chat in Russian and English.
